#include "task.h"

Task::Task()
    : m_id(-1)
    , m_status(Open)
    , m_priority(Medium)
    , m_assigneeId(-1)
{
    m_createdAt = QDateTime::currentDateTime();
}

Task::Task(int id, const QString& title, const QString& description,
           int status, int priority, int assigneeId)
    : m_id(id)
    , m_title(title)
    , m_description(description)
    , m_status(status)
    , m_priority(priority)
    , m_assigneeId(assigneeId)
{
    m_createdAt = QDateTime::currentDateTime();
}

QString Task::statusToString(int status)
{
    switch (status) {
    case Open:       return "Открыто";
    case InProgress: return "В работе";
    case Done:       return "Готово";
    default:         return "Неизвестно";
    }
}

QString Task::priorityToString(int priority)
{
    switch (priority) {
    case High:   return "Высокий";
    case Medium: return "Средний";
    case Low:    return "Низкий";
    default:     return "Средний";
    }
}
