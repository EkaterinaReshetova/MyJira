#include "splashscreen.h"
#include <QPixmap>
#include <QPainter>
#include <QApplication>

SplashScreen::SplashScreen() : QSplashScreen()
{
    QPixmap pixmap(700, 450);
    pixmap.fill(QColor(255, 255, 255));

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(QColor(52, 73, 94), 2));
    painter.drawRect(5, 5, pixmap.width() - 10, pixmap.height() - 10);

    painter.setFont(QFont("Arial", 24, QFont::Bold));
    painter.setPen(QColor(52, 73, 94));
    painter.drawText(QRect(0, 40, pixmap.width(), 50), Qt::AlignCenter, "MyJira");

    painter.setFont(QFont("Arial", 12));
    painter.setPen(QColor(127, 140, 141));
    painter.drawText(QRect(0, 85, pixmap.width(), 30), Qt::AlignCenter, "Система управления проектами и задачами");

    painter.setPen(QPen(QColor(189, 195, 199), 1));
    painter.drawLine(50, 125, pixmap.width() - 50, 125);

    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.setPen(QColor(44, 62, 80));
    painter.drawText(QRect(30, 145, pixmap.width() - 60, 25), Qt::AlignLeft, "Что делает программа:");

    painter.setFont(QFont("Arial", 10));
    painter.setPen(QColor(52, 73, 94));
    painter.drawText(QRect(50, 175, pixmap.width() - 100, 80),
                     Qt::AlignLeft | Qt::TextWordWrap,
                     "• Управление задачами\n"
                     "• Разграничение прав доступа для разных ролей пользователей\n");

    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.setPen(QColor(192, 57, 43));
    //painter.drawText(QRect(30, 275, pixmap.width() - 60, 25), Qt::AlignLeft, "Важная информация:");

    painter.setFont(QFont("Arial", 10));
    painter.setPen(QColor(231, 76, 60));
    //painter.drawText(QRect(50, 300, pixmap.width() - 100, 55),
                     //Qt::AlignLeft | Qt::TextWordWrap,
                     //"• База данных myjira.db создаётся автоматически при первом запуске\n"
                     //"• Для работы необходима папка с правами на запись\n"
                     //"• Тестовые пользователи: pm/pm123, dev/dev123, tester/tester123");

    painter.setFont(QFont("Arial", 9));
    painter.setPen(QColor(149, 165, 166));
    painter.drawText(QRect(30, pixmap.height() - 70, pixmap.width() - 60, 20),
                     Qt::AlignLeft,
                     "Версия: 1.0");
    painter.drawText(QRect(30, pixmap.height() - 50, pixmap.width() - 60, 20),
                     Qt::AlignLeft,
                     "Учебный проект");
    painter.drawText(QRect(30, pixmap.height() - 30, pixmap.width() - 60, 20),
                     Qt::AlignLeft,
                     "© 2026");

    painter.end();

    setPixmap(pixmap);
    show();
    QApplication::processEvents();
}

void SplashScreen::updateProgress(const QString& message)
{
    // Метод оставлен для совместимости, но ничего не делает
    Q_UNUSED(message);
}
