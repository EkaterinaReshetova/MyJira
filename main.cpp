#include <QApplication>
#include <QTimer>
#include "splashscreen.h"
#include "authdialog.h"
#include "mainwindow.h"
#include "dbmanager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("MyJira");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("MyJira");

    // Заставка
    SplashScreen splash;
    splash.show();

    // Инициализация базы данных
    if (!DBManager::instance().initDatabase()) {
        return -1;
    }

    // Диалог входа
    AuthDialog authDialog;
    if (authDialog.exec() != QDialog::Accepted) {
        return 0;
    }

    splash.finish(&authDialog);

    // Главное окно
    MainWindow window;
    window.show();

    return app.exec();
}
