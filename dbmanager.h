#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QDebug>

class DBManager
{
public:
    static DBManager& instance();

    DBManager(const DBManager&) = delete;
    DBManager& operator=(const DBManager&) = delete;

    bool initDatabase();
    void closeDatabase();

    bool executeQuery(const QString& query);
    QSqlQuery executeQueryWithResult(const QString& query);

    bool addTask(const QString& title, const QString& description,
                 int status, int priority, int assigneeId);
    bool updateTaskStatus(int taskId, int newStatus);
    bool updateTask(int taskId, const QString& title, const QString& description,
                    int status, int priority, int assigneeId);
    bool deleteTask(int taskId);
    QSqlQuery getAllTasks();
    QSqlQuery getTasksByUser(int userId, int userRole);

    bool authenticateUser(const QString& username, const QString& password,
                          int& userId, int& role);
    QSqlQuery getAllUsers();
    QString getUserName(int userId);
    int getUserRole(int userId);

private:
    DBManager() = default;
    ~DBManager() { closeDatabase(); }

    bool createTables();
    void insertTestData();
    bool tableExists(const QString& tableName);

    QSqlDatabase m_db;
};

#endif
