#include "kanbanview.h"
#include "task.h"
#include "dbmanager.h"
#include "session.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QMessageBox>

KanbanColumn::KanbanColumn(const QString& title, int statusCode, QWidget* parent)
    : QWidget(parent), m_statusCode(statusCode)
{
    setAcceptDrops(true);
    setMinimumWidth(300);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setSpacing(8);
    layout->setContentsMargins(8, 8, 8, 8);

    QWidget* headerWidget = new QWidget(this);
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(5, 5, 5, 5);

    m_titleLabel = new QLabel(title, this);
    m_titleLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #2c3e50;");

    m_countLabel = new QLabel("0", this);
    m_countLabel->setStyleSheet(
        "background-color: #ecf0f1; "
        "padding: 2px 8px; "
        "border-radius: 10px; "
        "font-size: 11px;"
        );

    headerLayout->addWidget(m_titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(m_countLabel);

    m_listWidget = new QListWidget(this);
    m_listWidget->setDragEnabled(true);
    m_listWidget->setAcceptDrops(true);
    m_listWidget->setDropIndicatorShown(true);
    m_listWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    m_listWidget->setStyleSheet(
        "QListWidget {"
        "   background-color: #f8f9fa;"
        "   border: 1px solid #dee2e6;"
        "   border-radius: 6px;"
        "   outline: none;"
        "   min-height: 400px;"
        "}"
        "QListWidget::item {"
        "   background-color: white;"
        "   margin: 4px;"
        "   padding: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid #e9ecef;"
        "}"
        "QListWidget::item:hover {"
        "   background-color: #e8f4fd;"
        "   border-color: #3498db;"
        "}"
        "QListWidget::item:selected {"
        "   background-color: #3498db;"
        "   color: white;"
        "}"
        );

    layout->addWidget(headerWidget);
    layout->addWidget(m_listWidget);

    connect(m_listWidget, &QListWidget::itemDoubleClicked, [this](QListWidgetItem* item) {
        if (item) {
            int taskId = item->data(Qt::UserRole).toInt();
            emit taskDoubleClicked(taskId);
        }
    });
}

void KanbanColumn::addTask(Task* task)
{
    // Проверяем, нет ли уже такой задачи в колонке
    if (m_taskItems.contains(task->id())) {
        return;
    }

    QListWidgetItem* item = new QListWidgetItem();

    QString priorityText;
    switch (task->priority()) {
    case Task::High:   priorityText = "[Высокий] "; break;
    case Task::Medium: priorityText = "[Средний] "; break;
    case Task::Low:    priorityText = "[Низкий] "; break;
    default: priorityText = "";
    }

    QString assigneeName = DBManager::instance().getUserName(task->assigneeId());

    QString displayText = QString("%1%2\n%3\n %4")
                              .arg(priorityText)
                              .arg(task->title())
                              .arg(task->description().left(50) + (task->description().length() > 50 ? "..." : ""))
                              .arg(assigneeName);

    item->setText(displayText);
    item->setData(Qt::UserRole, task->id());
    item->setToolTip(QString(
                         "ID: %1\n"
                         "Приоритет: %2\n"
                         "Исполнитель: %3\n"
                         "Создана: %4"
                         ).arg(task->id())
                         .arg(Task::priorityToString(task->priority()))
                         .arg(assigneeName)
                         .arg(task->createdAt().toString("dd.MM.yyyy HH:mm")));

    if (task->priority() == Task::High) {
        item->setBackground(QColor(255, 240, 240));
    }

    m_listWidget->addItem(item);
    m_taskItems[task->id()] = item;

    m_countLabel->setText(QString::number(m_listWidget->count()));
}

void KanbanColumn::removeTask(int taskId)
{
    if (m_taskItems.contains(taskId)) {
        delete m_taskItems[taskId];
        m_taskItems.remove(taskId);
        m_countLabel->setText(QString::number(m_listWidget->count()));
    }
}

void KanbanColumn::clear()
{
    m_listWidget->clear();
    m_taskItems.clear();
    m_countLabel->setText("0");
}

int KanbanColumn::taskCount() const
{
    return m_listWidget->count();
}

void KanbanColumn::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasFormat("application/x-task-id")) {
        event->acceptProposedAction();
    }
}

void KanbanColumn::dropEvent(QDropEvent* event)
{
    if (!event->mimeData()->hasFormat("application/x-task-id"))
        return;

    int taskId = event->mimeData()->data("application/x-task-id").toInt();
    emit taskMoved(taskId, m_statusCode);
    event->acceptProposedAction();
}

KanbanView::KanbanView(QWidget* parent)
    : QWidget(parent)
{
    setupColumns();
}

void KanbanView::setupColumns()
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(15);
    layout->setContentsMargins(10, 10, 10, 10);

    m_columns[Task::Open] = new KanbanColumn("Открыто", Task::Open, this);
    m_columns[Task::InProgress] = new KanbanColumn("В работе", Task::InProgress, this);
    m_columns[Task::Done] = new KanbanColumn("Готово", Task::Done, this);

    layout->addWidget(m_columns[Task::Open]);
    layout->addWidget(m_columns[Task::InProgress]);
    layout->addWidget(m_columns[Task::Done]);

    for (auto column : m_columns) {
        connect(column, &KanbanColumn::taskMoved, this, &KanbanView::onTaskMoved);
        connect(column, &KanbanColumn::taskDoubleClicked, this, &KanbanView::onTaskDoubleClicked);
    }
}

void KanbanView::clearColumns()
{
    for (auto column : m_columns) {
        column->clear();
    }
    m_tasks.clear();
}

bool KanbanView::canUserMoveTask(int taskId)
{
    if (!m_tasks.contains(taskId)) return false;

    Task* task = m_tasks[taskId];
    Session& session = Session::instance();

    // Проект-менеджер может перемещать любые задачи
    if (session.getRole() == Session::RoleProjectManager) {
        return true;
    }

    // Разработчик и тестировщик могут перемещать только свои задачи
    return session.getUserId() == task->assigneeId();
}

void KanbanView::loadTasks()
{
    clearColumns();

    Session& session = Session::instance();
    int userId = session.getUserId();
    int userRole = session.getRole();

    QSqlQuery query = DBManager::instance().getTasksByUser(userId, userRole);

    while (query.next()) {
        Task* task = new Task();
        task->setId(query.value("id").toInt());
        task->setTitle(query.value("title").toString());
        task->setDescription(query.value("description").toString());
        task->setStatus(query.value("status").toInt());
        task->setPriority(query.value("priority").toInt());
        task->setAssigneeId(query.value("assignee_id").toInt());

        m_tasks[task->id()] = task;

        if (m_columns.contains(task->status())) {
            m_columns[task->status()]->addTask(task);
        }
    }
}

void KanbanView::refresh()
{
    loadTasks();
}

void KanbanView::addTaskToList(Task* task)
{
    m_tasks[task->id()] = task;
    if (m_columns.contains(task->status())) {
        m_columns[task->status()]->addTask(task);
    }
}

void KanbanView::onTaskMoved(int taskId, int toStatus)
{
    if (!m_tasks.contains(taskId))
        return;

    // Проверка прав
    if (!canUserMoveTask(taskId)) {
        QMessageBox::information(
            this,
            "Доступ запрещён",
            "Вы можете изменять статус только своих задач.\n"
            "Проект-менеджер может изменять статус любых задач."
            );
        return;
    }

    Task* task = m_tasks[taskId];
    int oldStatus = task->status();

    if (oldStatus == toStatus)
        return;

    // Обновление в БД
    if (DBManager::instance().updateTaskStatus(taskId, toStatus)) {
        // Обновляем статус задачи в памяти
        task->setStatus(toStatus);

        // Удаляем из старой колонки
        if (m_columns.contains(oldStatus)) {
            m_columns[oldStatus]->removeTask(taskId);
        }

        // Добавляем в новую колонку
        if (m_columns.contains(toStatus)) {
            m_columns[toStatus]->addTask(task);
        }

        emit taskStatusChanged(taskId, oldStatus, toStatus);
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось изменить статус задачи");
    }
}

void KanbanView::onTaskDoubleClicked(int taskId)
{
    if (m_tasks.contains(taskId)) {
        Task* task = m_tasks[taskId];
        Session& session = Session::instance();

        // Проверка прав на редактирование
        // Проект-менеджер может редактировать любые задачи
        // Остальные - только свои
        if (session.getRole() == Session::RoleProjectManager) {
            emit taskEditRequested(taskId);
        } else if (session.getUserId() == task->assigneeId()) {
            emit taskEditRequested(taskId);
        } else {
            QMessageBox::information(
                this,
                "Доступ запрещён",
                "Вы можете редактировать только свои задачи.\n"
                "Проект-менеджер может редактировать любые задачи."
                );
        }
    }
}
