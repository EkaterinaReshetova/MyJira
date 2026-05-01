#include "dbmanager.h"
#include <QSqlError>
#include <QThread>

DBManager& DBManager::instance()
{
    static DBManager instance;
    return instance;
}

bool DBManager::initDatabase()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("myjira.db");

    if (!m_db.open()) {
        qDebug() << "Ошибка открытия БД:" << m_db.lastError().text();
        return false;
    }

    qDebug() << "База данных myjira.db успешно открыта";

    if (!createTables()) {
        qDebug() << "Ошибка создания таблиц";
        return false;
    }

    QSqlQuery check("SELECT COUNT(*) FROM users");
    if (check.next() && check.value(0).toInt() == 0) {
        insertTestData();
    }

    return true;
}

void DBManager::closeDatabase()
{
    if (m_db.isOpen()) {
        m_db.close();
        qDebug() << "База данных закрыта";
    }
}

bool DBManager::executeQuery(const QString& query)
{
    QSqlQuery sqlQuery;
    if (!sqlQuery.exec(query)) {
        qDebug() << "Ошибка выполнения запроса:" << query;
        qDebug() << "Ошибка:" << sqlQuery.lastError().text();
        return false;
    }
    return true;
}

QSqlQuery DBManager::executeQueryWithResult(const QString& query)
{
    QSqlQuery sqlQuery;
    sqlQuery.exec(query);
    return sqlQuery;
}

bool DBManager::tableExists(const QString& tableName)
{
    QSqlQuery query;
    query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='" + tableName + "'");
    return query.next();
}

bool DBManager::createTables()
{
    QString usersTable =
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT UNIQUE NOT NULL,"
        "password TEXT NOT NULL,"
        "full_name TEXT NOT NULL,"
        "role INTEGER DEFAULT 2"
        ")";

    if (!executeQuery(usersTable)) {
        qDebug() << "Не удалось создать таблицу users";
        return false;
    }

    QString tasksTable =
        "CREATE TABLE IF NOT EXISTS tasks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "title TEXT NOT NULL,"
        "description TEXT,"
        "status INTEGER DEFAULT 0,"
        "priority INTEGER DEFAULT 2,"
        "assignee_id INTEGER,"
        "created_by INTEGER,"
        "created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
        ")";

    if (!executeQuery(tasksTable)) {
        qDebug() << "Не удалось создать таблицу tasks";
        return false;
    }

    qDebug() << "Таблицы успешно созданы";
    return true;
}

void DBManager::insertTestData()
{
    qDebug() << "Вставка тестовых данных...";

    executeQuery("DELETE FROM tasks");
    executeQuery("DELETE FROM users");

    executeQuery(
        "INSERT INTO users (username, password, full_name, role) VALUES "
        "('pm', 'pm123', 'Анна Менеджер', 0),"
        "('dev', 'dev123', 'Иван Разработчик', 1),"
        "('tester', 'tester123', 'Мария Тестировщик', 2)"
        );

    executeQuery(
        "INSERT INTO tasks (title, description, status, priority, assignee_id, created_by) VALUES "
        "('Разработать форму входа', 'Создать диалог аутентификации с проверкой прав', 0, 3, 2, 1),"
        "('Настроить права доступа', 'Реализовать ролевую модель (PM, Dev, Tester)', 0, 3, 2, 1),"
        "('Написать тесты авторизации', 'Проверить все сценарии входа в систему', 0, 2, 3, 1),"
        "('Протестировать канбан-доску', 'Проверить drag-and-drop и обновление статусов', 1, 2, 3, 1),"
        "('Исправить ошибку сохранения', 'Баг при редактировании задачи с пустым названием', 1, 3, 2, 1),"
        "('Оптимизировать запросы к БД', 'Улучшить производительность загрузки задач', 0, 2, 2, 1)"
        );

    qDebug() << "Тестовые данные добавлены";
}

bool DBManager::addTask(const QString& title, const QString& description,
                        int status, int priority, int assigneeId)
{
    QSqlQuery query;
    query.prepare("INSERT INTO tasks (title, description, status, priority, assignee_id) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(title);
    query.addBindValue(description);
    query.addBindValue(status);
    query.addBindValue(priority);
    query.addBindValue(assigneeId);

    bool success = query.exec();
    if (!success) {
        qDebug() << "Ошибка добавления задачи:" << query.lastError().text();
    }
    return success;
}

bool DBManager::updateTaskStatus(int taskId, int newStatus)
{
    QSqlQuery query;
    query.prepare("UPDATE tasks SET status = ? WHERE id = ?");
    query.addBindValue(newStatus);
    query.addBindValue(taskId);
    return query.exec();
}

bool DBManager::updateTask(int taskId, const QString& title, const QString& description,
                           int status, int priority, int assigneeId)
{
    QSqlQuery query;
    query.prepare("UPDATE tasks SET title = ?, description = ?, status = ?, priority = ?, assignee_id = ? "
                  "WHERE id = ?");
    query.addBindValue(title);
    query.addBindValue(description);
    query.addBindValue(status);
    query.addBindValue(priority);
    query.addBindValue(assigneeId);
    query.addBindValue(taskId);
    return query.exec();
}

bool DBManager::deleteTask(int taskId)
{
    QSqlQuery query;
    query.prepare("DELETE FROM tasks WHERE id = ?");
    query.addBindValue(taskId);
    return query.exec();
}

QSqlQuery DBManager::getAllTasks()
{
    return executeQueryWithResult(
        "SELECT t.*, u.full_name as assignee_name "
        "FROM tasks t "
        "LEFT JOIN users u ON t.assignee_id = u.id "
        "ORDER BY t.priority DESC, t.created_at DESC"
        );
}

QSqlQuery DBManager::getTasksByUser(int userId, int userRole)
{
    QString query;

    if (userRole == 0) {
        query = "SELECT t.*, u.full_name as assignee_name "
                "FROM tasks t "
                "LEFT JOIN users u ON t.assignee_id = u.id "
                "ORDER BY t.priority DESC, t.created_at DESC";
    } else {
        query = QString(
                    "SELECT t.*, u.full_name as assignee_name "
                    "FROM tasks t "
                    "LEFT JOIN users u ON t.assignee_id = u.id "
                    "WHERE t.assignee_id = %1 "
                    "ORDER BY t.priority DESC, t.created_at DESC"
                    ).arg(userId);
    }

    return executeQueryWithResult(query);
}

bool DBManager::authenticateUser(const QString& username, const QString& password,
                                 int& userId, int& role)
{
    QSqlQuery query;
    query.prepare("SELECT id, role FROM users WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(password);

    if (query.exec() && query.next()) {
        userId = query.value(0).toInt();
        role = query.value(1).toInt();
        qDebug() << "Пользователь" << username << "успешно аутентифицирован";
        return true;
    }

    qDebug() << "Ошибка аутентификации для" << username;
    return false;
}

QSqlQuery DBManager::getAllUsers()
{
    return executeQueryWithResult("SELECT id, username, full_name, role FROM users ORDER BY full_name");
}

QString DBManager::getUserName(int userId)
{
    QSqlQuery query;
    query.prepare("SELECT full_name FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    return "Не назначен";
}

int DBManager::getUserRole(int userId)
{
    QSqlQuery query;
    query.prepare("SELECT role FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    return -1;
}
