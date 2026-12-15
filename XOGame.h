#ifndef XOGAME_H
#define XOGAME_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include "Game.h"

class XOGame : public QMainWindow
{
    Q_OBJECT

private:
    Game game;
    QPushButton* cells[9];
    QComboBox* modeBox;
    QComboBox* difficultyBox;
    QComboBox* symbolBox;
    QComboBox* firstBox;
    QLineEdit* nameOneEdit;
    QLineEdit* nameTwoEdit;
    QLabel* statusLabel;
    QLabel* scoreLabel;
    int xScore;
    int oScore;
    int draws;

    void buildInterface();
    void startRound();
    void handleCellClick(int index);
    void computerTurn();
    void refreshBoard();
    void refreshStatus();
    void refreshScores();
    void finishRound();

private slots:
    void settingsChanged();

public:
    explicit XOGame(QWidget* parent = nullptr);
};

#endif
