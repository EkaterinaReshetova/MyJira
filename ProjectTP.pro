QT += core gui sql widgets

CONFIG += c++17

# Исходные файлы
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    splashscreen.cpp \
    authdialog.cpp \
    session.cpp \
    dbmanager.cpp \
    task.cpp \
    taskdialog.cpp \
    kanbanview.cpp

# Заголовочные файлы
HEADERS += \
    mainwindow.h \
    splashscreen.h \
    authdialog.h \
    session.h \
    dbmanager.h \
    task.h \
    taskdialog.h \
    kanbanview.h

FORMS += \
    mainwindow.ui

# Правила развертывания
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
