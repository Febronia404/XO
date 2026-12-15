QT += widgets
CONFIG += c++14
TEMPLATE = app
TARGET = XO_TicTacToe

SOURCES += \
    main.cpp \
    Board.cpp \
    Player.cpp \
    HumanPlayer.cpp \
    ComputerPlayer.cpp \
    RandomStrategy.cpp \
    MediumStrategy.cpp \
    MinimaxStrategy.cpp \
    Game.cpp \
    XOGame.cpp

HEADERS += \
    Board.h \
    Player.h \
    HumanPlayer.h \
    ComputerPlayer.h \
    Strategy.h \
    RandomStrategy.h \
    MediumStrategy.h \
    MinimaxStrategy.h \
    Game.h \
    XOGame.h
