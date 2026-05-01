#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDateTime>

class Task
{
public:
    enum Status { Open = 0, InProgress = 1, Done = 2 };
    enum Priority { Low = 1, Medium = 2, High = 3 };

    Task();
    Task(int id, const QString& title, const QString& description,
         int status, int priority, int assigneeId);

    int id() const { return m_id; }
    QString title() const { return m_title; }
    QString description() const { return m_description; }
    int status() const { return m_status; }
    int priority() const { return m_priority; }
    int assigneeId() const { return m_assigneeId; }
    QDateTime createdAt() const { return m_createdAt; }

    void setId(int id) { m_id = id; }
    void setTitle(const QString& title) { m_title = title; }
    void setDescription(const QString& desc) { m_description = desc; }
    void setStatus(int status) { m_status = status; }
    void setPriority(int priority) { m_priority = priority; }
    void setAssigneeId(int id) { m_assigneeId = id; }

    static QString statusToString(int status);
    static QString priorityToString(int priority);

private:
    int m_id;
    QString m_title;
    QString m_description;
    int m_status;
    int m_priority;
    int m_assigneeId;
    QDateTime m_createdAt;
};

#endif
