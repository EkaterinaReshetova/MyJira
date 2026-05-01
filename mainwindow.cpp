#include "mainwindow.h"
#include "kanbanview.h"
#include "taskdialog.h"
#include "dbmanager.h"
#include "task.h"
#include "session.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QToolBar>
#include <QPushButton>
#include <QMessageBox>
#include <QApplication>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    updateUIByRole();
    loadStatistics();

    statusBar()->showMessage(
        QString("Добро пожаловать в MyJira, %1 (%2)! Для создания задачи нажмите кнопку 'Добавить'")
            .arg(Session::instance().getFullName())
            .arg(Session::instance().getRoleName()),
        5000
        );
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    setWindowTitle("MyJira - Система управления проектами");
    setMinimumSize(1200, 700);

    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(0, 0, 0, 0);

    QWidget* infoBar = new QWidget(this);
    infoBar->setStyleSheet("background-color: #ecf0f1; padding: 8px;");
    QHBoxLayout* infoLayout = new QHBoxLayout(infoBar);

    QLabel* infoLabel = new QLabel(
        "Для редактирования дважды кликните по задаче ",
        this);
    infoLabel->setStyleSheet("color: #2c3e50; font-size: 11px;");
    infoLayout->addWidget(infoLabel);
    infoLayout->addStretch();

    layout->addWidget(infoBar);

    m_kanbanView = new KanbanView(this);
    layout->addWidget(m_kanbanView);

    setCentralWidget(centralWidget);

    connect(m_kanbanView, &KanbanView::taskEditRequested, this, &MainWindow::onTaskEditRequested);
    connect(m_kanbanView, &KanbanView::taskStatusChanged, this, &MainWindow::updateStatusBar);

    m_kanbanView->loadTasks();
}

void MainWindow::setupMenuBar()
{
    QMenu* fileMenu = menuBar()->addMenu("Файл");

    QAction* exitAction = fileMenu->addAction("Выход");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    QMenu* taskMenu = menuBar()->addMenu("Задача");

    QAction* addAction = taskMenu->addAction("Добавить задачу");
    addAction->setShortcut(QKeySequence::New);
    connect(addAction, &QAction::triggered, this, &MainWindow::addTask);

    QAction* editAction = taskMenu->addAction("Редактировать задачу");
    editAction->setShortcut(QKeySequence::Open);
    connect(editAction, &QAction::triggered, this, &MainWindow::editTask);

    QAction* deleteAction = taskMenu->addAction("Удалить задачу");
    deleteAction->setShortcut(QKeySequence::Delete);
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deleteTask);

    taskMenu->addSeparator();

    QAction* refreshAction = taskMenu->addAction("Обновить");
    refreshAction->setShortcut(QKeySequence::Refresh);
    connect(refreshAction, &QAction::triggered, this, &MainWindow::refresh);

    QMenu* helpMenu = menuBar()->addMenu("Справка");

    QAction* aboutAction = helpMenu->addAction("О программе");
    connect(aboutAction, &QAction::triggered, this, &MainWindow::about);
}

void MainWindow::setupToolBar()
{
    QToolBar* toolBar = addToolBar("Инструменты");
    toolBar->setMovable(false);

    QAction* addAction = toolBar->addAction("Добавить задачу");
    addAction->setShortcut(QKeySequence::New);
    connect(addAction, &QAction::triggered, this, &MainWindow::addTask);

    QAction* editAction = toolBar->addAction("Редактировать");
    editAction->setShortcut(QKeySequence::Open);
    connect(editAction, &QAction::triggered, this, &MainWindow::editTask);

    QAction* deleteAction = toolBar->addAction("Удалить");
    deleteAction->setShortcut(QKeySequence::Delete);
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deleteTask);

    toolBar->addSeparator();

    QAction* refreshAction = toolBar->addAction("Обновить");
    refreshAction->setShortcut(QKeySequence::Refresh);
    connect(refreshAction, &QAction::triggered, this, &MainWindow::refresh);
}

void MainWindow::setupStatusBar()
{
    m_userInfoLabel = new QLabel(this);
    m_taskCountLabel = new QLabel(this);

    statusBar()->addWidget(m_userInfoLabel);
    statusBar()->addPermanentWidget(m_taskCountLabel);

    Session& session = Session::instance();
    m_userInfoLabel->setText(QString("Пользователь: %1 | Роль: %2")
                                 .arg(session.getFullName())
                                 .arg(session.getRoleName()));
}

void MainWindow::updateUIByRole()
{
    Session& session = Session::instance();

    if (!session.canDeleteTask()) {
        // Кнопка удаления будет проверять права при нажатии
    }
}

void MainWindow::loadStatistics()
{
    QSqlQuery query = DBManager::instance().getAllTasks();
    int total = 0;
    int open = 0, progress = 0, done = 0;

    while (query.next()) {
        total++;
        int status = query.value("status").toInt();
        if (status == Task::Open) open++;
        else if (status == Task::InProgress) progress++;
        else if (status == Task::Done) done++;
    }

    m_taskCountLabel->setText(QString("Всего задач: %1 | Открыто: %2 | В работе: %3 | Готово: %4")
                                  .arg(total).arg(open).arg(progress).arg(done));
}

void MainWindow::addTask()
{
    TaskDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        refresh();
        statusBar()->showMessage("Задача успешно создана", 3000);
    }
}

void MainWindow::editTask()
{
    QMessageBox::information(
        this,
        "Редактирование задачи",
        "Чтобы отредактировать задачу, дважды кликните по ней на канбан-доске.\n\n"
        "Примечание: Вы можете редактировать только свои задачи.\n"
        "Проект-менеджер может редактировать любые задачи."
        );
}

void MainWindow::deleteTask()
{
    Session& session = Session::instance();

    if (!session.canDeleteTask()) {
        QMessageBox::warning(
            this,
            "Доступ запрещён",
            "Только проектный менеджер может удалять задачи."
            );
        return;
    }

    QMessageBox::information(
        this,
        "Удаление задачи",
        "Для удаления задачи используйте контекстное меню "
        );
}

void MainWindow::refresh()
{
    m_kanbanView->refresh();
    loadStatistics();
    statusBar()->showMessage("Данные обновлены", 2000);
}

void MainWindow::about()
{
    QMessageBox::about(
        this,
        "О программе MyJira",
        "MyJira\n"
        "Версия 1.0\n\n"
        "Система управления проектами и задачами.\n\n"
        "Возможности:\n"
        "• Три роли: Проект-менеджер, Разработчик, Тестировщик\n"
        "• Разграничение прав доступа к задачам\n"
        "• Канбан-доска с Drag-and-Drop\n"
        "• Создание, редактирование задач\n"
        );
}

void MainWindow::onTaskEditRequested(int taskId)
{
    TaskDialog dialog(this, taskId);
    if (dialog.exec() == QDialog::Accepted) {
        refresh();
        statusBar()->showMessage("Задача обновлена", 3000);
    }
}

void MainWindow::updateStatusBar()
{
    loadStatistics();
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Выход",
        "Вы уверены, что хотите выйти из MyJira?",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        DBManager::instance().closeDatabase();
        event->accept();
    } else {
        event->ignore();
    }
}
