QT -= gui widgets
CONFIG += console c++14
CONFIG -= app_bundle
TEMPLATE = app
TARGET = XO_Tests

SOURCES += \
    tests.cpp \
    Board.cpp \
    Player.cpp \
    HumanPlayer.cpp \
    ComputerPlayer.cpp \
    RandomStrategy.cpp \
    MediumStrategy.cpp \
    MinimaxStrategy.cpp \
    Game.cpp

HEADERS += \
    Board.h \
    Player.h \
    HumanPlayer.h \
    ComputerPlayer.h \
    Strategy.h \
    RandomStrategy.h \
    MediumStrategy.h \
    MinimaxStrategy.h \
    Game.h
