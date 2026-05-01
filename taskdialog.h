#ifndef TASKDIALOG_H
#define TASKDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

class TaskDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TaskDialog(QWidget* parent = nullptr, int taskId = -1);
    int getTaskId() const { return m_taskId; }

private slots:
    void save();

private:
    void setupUI();
    void loadTask();
    bool validateInput();
    void showError(const QString& message);
    void loadUsersCombo();

    int m_taskId;

    QLineEdit* m_titleEdit;
    QTextEdit* m_descEdit;
    QComboBox* m_statusCombo;
    QComboBox* m_priorityCombo;
    QComboBox* m_assigneeCombo;
    QPushButton* m_saveBtn;
    QPushButton* m_cancelBtn;
    QLabel* m_errorLabel;
};

#endif
