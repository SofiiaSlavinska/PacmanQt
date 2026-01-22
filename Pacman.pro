QT       += core gui widgets

TARGET = Pacman
TEMPLATE = app

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
        main.cpp \
        Game.cpp \
        PacmanPlayer.cpp \
        Ghost.cpp

HEADERS += \
        Game.h \
        Constants.h \
        PacmanPlayer.h \
        Ghost.h \
        GameObject.h
