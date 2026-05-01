#ifndef AUTHDIALOG_H
#define AUTHDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

class AuthDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AuthDialog(QWidget* parent = nullptr);

private slots:
    void attemptLogin();

private:
    void setupUI();
    void showError(const QString& message);

    QLineEdit* m_usernameEdit;
    QLineEdit* m_passwordEdit;
    QPushButton* m_loginBtn;
    QPushButton* m_cancelBtn;
    QLabel* m_errorLabel;
};

#endif // AUTHDIALOG_H
