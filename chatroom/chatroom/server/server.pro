QT       += core gui network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
TARGET = chatserver
TEMPLATE = app
CONFIG += c++11

SOURCES += main.cpp \
           ServerWindow.cpp \
           ChatServer.cpp \

HEADERS += ServerWindow.h \
           ChatServer.h \

FORMS += ServerWindow.ui