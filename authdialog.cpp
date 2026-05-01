#include "authdialog.h"
#include "dbmanager.h"
#include "session.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>
#include <QMessageBox>

AuthDialog::AuthDialog(QWidget* parent)
    : QDialog(parent)
{
    setupUI();
    setWindowTitle("Вход в MyJira");
    setModal(true);
    setFixedSize(400, 280);
}

void AuthDialog::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(25);
    mainLayout->setContentsMargins(30, 25, 30, 25);

    // Заголовок
    QLabel* titleLabel = new QLabel("MyJira", this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #2c3e50;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    QLabel* subtitleLabel = new QLabel("Система управления проектами", this);
    subtitleLabel->setStyleSheet("color: #7f8c8d; font-size: 12px;");
    subtitleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(subtitleLabel);

    // Разделитель
    QFrame* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background-color: #bdc3c7; max-height: 1px;");
    mainLayout->addWidget(line);

    // Форма входа
    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(25);
    formLayout->setVerticalSpacing(25);
    formLayout->setLabelAlignment(Qt::AlignRight);

    m_usernameEdit = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("Введите имя пользователя");
    m_usernameEdit->setMinimumHeight(35);
    formLayout->addRow("Пользователь:", m_usernameEdit);

    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("Введите пароль");
    m_passwordEdit->setMinimumHeight(35);
    formLayout->addRow("Пароль:", m_passwordEdit);

    mainLayout->addLayout(formLayout);

    // Ошибка
    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: #e74c3c; font-size: 11px;");
    m_errorLabel->setVisible(false);
    mainLayout->addWidget(m_errorLabel);

    // Растягивающийся spacer между полями и кнопками
    mainLayout->addStretch();

    // Кнопки
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    m_loginBtn = new QPushButton("Войти", this);
    m_loginBtn->setMinimumWidth(120);
    m_loginBtn->setMinimumHeight(35);
    m_loginBtn->setDefault(true);
    m_loginBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #27ae60;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 5px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: #2ecc71;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #229954;"
        "}"
        );

    m_cancelBtn = new QPushButton("Отмена", this);
    m_cancelBtn->setMinimumWidth(120);
    m_cancelBtn->setMinimumHeight(35);
    m_cancelBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #95a5a6;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 5px;"
        "   font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #7f8c8d;"
        "}"
        );

    buttonLayout->addWidget(m_loginBtn);
    buttonLayout->addWidget(m_cancelBtn);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    // Подключение сигналов
    connect(m_loginBtn, &QPushButton::clicked, this, &AuthDialog::attemptLogin);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    connect(m_usernameEdit, &QLineEdit::returnPressed, this, &AuthDialog::attemptLogin);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &AuthDialog::attemptLogin);
}

void AuthDialog::attemptLogin()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        showError("Введите имя пользователя и пароль");
        return;
    }

    int userId = -1;
    int role = -1;

    if (DBManager::instance().authenticateUser(username, password, userId, role)) {
        Session::UserRole userRole;

        switch (role) {
        case 0: userRole = Session::RoleProjectManager; break;
        case 1: userRole = Session::RoleDeveloper; break;
        default: userRole = Session::RoleTester; break;
        }

        QString fullName = DBManager::instance().getUserName(userId);
        Session::instance().login(userId, username, fullName, userRole);

        accept();
    } else {
        showError("Неверное имя пользователя или пароль");
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
    }
}

void AuthDialog::showError(const QString& message)
{
    m_errorLabel->setText("Ошибка: " + message);
    m_errorLabel->setVisible(true);
}
