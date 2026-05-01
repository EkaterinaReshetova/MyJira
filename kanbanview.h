#ifndef KANBANVIEW_H
#define KANBANVIEW_H

#include <QWidget>
#include <QListWidget>
#include <QLabel>
#include <QMap>

class Task;

class KanbanColumn : public QWidget
{
    Q_OBJECT

public:
    explicit KanbanColumn(const QString& title, int statusCode, QWidget* parent = nullptr);

    void addTask(Task* task);
    void removeTask(int taskId);
    void clear();
    int taskCount() const;
    int statusCode() const { return m_statusCode; }
    QListWidget* listWidget() const { return m_listWidget; }

signals:
    void taskMoved(int taskId, int toStatus);
    void taskDoubleClicked(int taskId);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    QLabel* m_titleLabel;
    QLabel* m_countLabel;
    QListWidget* m_listWidget;
    int m_statusCode;
    QMap<int, QListWidgetItem*> m_taskItems;
};

class KanbanView : public QWidget
{
    Q_OBJECT

public:
    explicit KanbanView(QWidget* parent = nullptr);

    void loadTasks();
    void refresh();
    void addTaskToList(Task* task);

signals:
    void taskStatusChanged(int taskId, int oldStatus, int newStatus);
    void taskEditRequested(int taskId);

private slots:
    void onTaskMoved(int taskId, int toStatus);
    void onTaskDoubleClicked(int taskId);

private:
    void setupColumns();
    void clearColumns();
    bool canUserMoveTask(int taskId);

    QMap<int, KanbanColumn*> m_columns;
    QMap<int, Task*> m_tasks;
};

#endif
