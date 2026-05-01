#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QCloseEvent>

class KanbanView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void addTask();
    void editTask();
    void deleteTask();
    void refresh();
    void about();
    void onTaskEditRequested(int taskId);
    void updateStatusBar();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void loadStatistics();
    void updateUIByRole();

    KanbanView* m_kanbanView;
    QLabel* m_taskCountLabel;
    QLabel* m_userInfoLabel;
};

#endif
