#include "session.h"

Session& Session::instance()
{
    static Session instance;
    return instance;
}

void Session::login(int userId, const QString& username, const QString& fullName, UserRole role)
{
    m_userId = userId;
    m_username = username;
    m_fullName = fullName;
    m_role = role;
    m_loggedIn = true;
}

void Session::logout()
{
    m_loggedIn = false;
    m_userId = -1;
    m_username.clear();
    m_fullName.clear();
}

QString Session::getRoleName() const
{
    switch (m_role) {
    case RoleProjectManager: return "Проект-менеджер";
    case RoleDeveloper:      return "Разработчик";
    case RoleTester:         return "Тестировщик";
    default:                 return "Неизвестно";
    }
}

bool Session::canEditTask(int taskAssigneeId) const
{
    switch (m_role) {
    case RoleProjectManager:
        return true;  // Менеджер может редактировать любые задачи
    case RoleDeveloper:
    case RoleTester:
        return m_userId == taskAssigneeId;  // Только свои задачи
    default:
        return false;
    }
}

bool Session::canAssignTask() const
{
    return m_role == RoleProjectManager;
}

bool Session::canChangeAnyTaskStatus() const
{
    return m_role == RoleProjectManager;
}

bool Session::canDeleteTask() const
{
    return m_role == RoleProjectManager;
}

bool Session::canSeeAllTasks() const
{
    return m_role == RoleProjectManager;
}
