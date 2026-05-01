#include "taskdialog.h"
#include "dbmanager.h"
#include "session.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include "task.h"

TaskDialog::TaskDialog(QWidget* parent, int taskId)
    : QDialog(parent), m_taskId(taskId)
{
    setupUI();

    if (taskId == -1) {
        setWindowTitle("Создание новой задачи - MyJira");
    } else {
        setWindowTitle("Редактирование задачи - MyJira");
        loadTask();
    }
}

void TaskDialog::setupUI()
{
    setModal(true);
    setMinimumSize(500, 480);
    setMaximumSize(600, 550);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);

    QLabel* titleLabel = new QLabel(m_taskId == -1 ? "Новая задача" : "Редактирование задачи", this);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    QFrame* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background-color: #bdc3c7;");
    mainLayout->addWidget(line);

    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(12);

    m_titleEdit = new QLineEdit(this);
    m_titleEdit->setPlaceholderText("Введите название задачи");
    m_titleEdit->setMinimumHeight(30);
    formLayout->addRow("Название:", m_titleEdit);

    m_descEdit = new QTextEdit(this);
    m_descEdit->setPlaceholderText("Подробное описание задачи...");
    m_descEdit->setMaximumHeight(120);
    formLayout->addRow("Описание:", m_descEdit);

    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItem("Открыто", Task::Open);
    m_statusCombo->addItem("В работе", Task::InProgress);
    m_statusCombo->addItem("Готово", Task::Done);
    formLayout->addRow("Статус:", m_statusCombo);

    m_priorityCombo = new QComboBox(this);
    m_priorityCombo->addItem("Низкий", Task::Low);
    m_priorityCombo->addItem("Средний", Task::Medium);
    m_priorityCombo->addItem("Высокий", Task::High);
    formLayout->addRow("Приоритет:", m_priorityCombo);

    Session& session = Session::instance();
    if (session.canAssignTask()) {
        m_assigneeCombo = new QComboBox(this);
        loadUsersCombo();
        formLayout->addRow("Исполнитель:", m_assigneeCombo);
    } else {
        m_assigneeCombo = nullptr;
    }

    mainLayout->addLayout(formLayout);

    QLabel* hintLabel = new QLabel(
        "Примечание:\n"
        "• Название задачи обязательно для заполнения\n",
        this);
    hintLabel->setStyleSheet("color: #7f8c8d; font-size: 11px; background-color: #f8f9fa; padding: 8px; border-radius: 4px;");
    hintLabel->setWordWrap(true);
    mainLayout->addWidget(hintLabel);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: #e74c3c; font-size: 11px;");
    m_errorLabel->setVisible(false);
    mainLayout->addWidget(m_errorLabel);

    mainLayout->addStretch();

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    m_saveBtn = new QPushButton("Сохранить", this);
    m_saveBtn->setMinimumWidth(100);
    m_saveBtn->setStyleSheet("background-color: #27ae60;");

    m_cancelBtn = new QPushButton("Отмена", this);
    m_cancelBtn->setMinimumWidth(100);

    buttonLayout->addWidget(m_saveBtn);
    buttonLayout->addWidget(m_cancelBtn);
    mainLayout->addLayout(buttonLayout);

    connect(m_saveBtn, &QPushButton::clicked, this, &TaskDialog::save);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void TaskDialog::loadUsersCombo()
{
    if (!m_assigneeCombo) return;

    m_assigneeCombo->clear();
    QSqlQuery users = DBManager::instance().getAllUsers();

    while (users.next()) {
        int userId = users.value("id").toInt();
        QString fullName = users.value("full_name").toString();
        int role = users.value("role").toInt();

        QString roleName;
        switch (role) {
        case 0: roleName = " (PM)"; break;
        case 1: roleName = " (Dev)"; break;
        case 2: roleName = " (Tester)"; break;
        default: roleName = "";
        }

        m_assigneeCombo->addItem(fullName + roleName, userId);
    }
}

void TaskDialog::loadTask()
{
    QSqlQuery query = DBManager::instance().executeQueryWithResult(
        QString("SELECT * FROM tasks WHERE id = %1").arg(m_taskId)
        );

    if (query.next()) {
        m_titleEdit->setText(query.value("title").toString());
        m_descEdit->setText(query.value("description").toString());
        m_statusCombo->setCurrentIndex(m_statusCombo->findData(query.value("status").toInt()));
        m_priorityCombo->setCurrentIndex(m_priorityCombo->findData(query.value("priority").toInt()));

        if (m_assigneeCombo) {
            int assigneeId = query.value("assignee_id").toInt();
            int index = m_assigneeCombo->findData(assigneeId);
            if (index >= 0) {
                m_assigneeCombo->setCurrentIndex(index);
            }
        }
    }
}

bool TaskDialog::validateInput()
{
    if (m_titleEdit->text().trimmed().isEmpty()) {
        showError("Название задачи не может быть пустым");
        m_titleEdit->setFocus();
        return false;
    }
    return true;
}

void TaskDialog::showError(const QString& message)
{
    m_errorLabel->setText("Ошибка: " + message);
    m_errorLabel->setVisible(true);
}

void TaskDialog::save()
{
    if (!validateInput()) return;

    QString title = m_titleEdit->text().trimmed();
    QString description = m_descEdit->toPlainText().trimmed();
    int status = m_statusCombo->currentData().toInt();
    int priority = m_priorityCombo->currentData().toInt();

    int assigneeId;
    if (m_assigneeCombo) {
        assigneeId = m_assigneeCombo->currentData().toInt();
    } else {
        assigneeId = Session::instance().getUserId();
    }

    bool success = false;

    if (m_taskId == -1) {
        success = DBManager::instance().addTask(title, description, status, priority, assigneeId);
    } else {
        success = DBManager::instance().updateTask(m_taskId, title, description, status, priority, assigneeId);
    }

    if (success) {
        accept();
    } else {
        showError("Не удалось сохранить задачу. Проверьте подключение к базе данных.");
    }
}
