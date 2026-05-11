QT += core gui widgets charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = DataViewer
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    datahandler.cpp \
    plotwidget.cpp

HEADERS += \
    mainwindow.h \
    datahandler.h \
    plotwidget.h

FORMS += \
    mainwindow.ui

DISTFILES += \
    config.ini
