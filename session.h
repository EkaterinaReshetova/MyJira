#ifndef SESSION_H
#define SESSION_H

#include <QString>

class Session
{
public:
    enum UserRole {
        RoleProjectManager = 0,
        RoleDeveloper = 1,
        RoleTester = 2
    };

    static Session& instance();

    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    void login(int userId, const QString& username, const QString& fullName, UserRole role);
    void logout();
    bool isLoggedIn() const { return m_loggedIn; }

    int getUserId() const { return m_userId; }
    QString getUsername() const { return m_username; }
    QString getFullName() const { return m_fullName; }
    UserRole getRole() const { return m_role; }
    QString getRoleName() const;

    bool canEditTask(int taskAssigneeId) const;
    bool canAssignTask() const;
    bool canChangeAnyTaskStatus() const;
    bool canDeleteTask() const;
    bool canSeeAllTasks() const;

private:
    Session() = default;

    bool m_loggedIn = false;
    int m_userId = -1;
    QString m_username;
    QString m_fullName;
    UserRole m_role = RoleTester;
};

#endif
