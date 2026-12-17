QT       += core gui network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
TARGET = chatclient
TEMPLATE = app
CONFIG += c++11

SOURCES += main.cpp \
           ClientWindow.cpp \

HEADERS += ClientWindow.h \

FORMS += ClientWindow.ui