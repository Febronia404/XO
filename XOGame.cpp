#include "XOGame.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QFont>
#include <QFrame>

XOGame::XOGame(QWidget* parent)
    : QMainWindow(parent), xScore(0), oScore(0), draws(0)
{
    buildInterface();
    refreshScores();
}

void XOGame::buildInterface()
{
    setWindowTitle("XO - Tic Tac Toe");
    setMinimumSize(560, 700);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(24, 20, 24, 20);

    QLabel* title = new QLabel("Tic Tac Toe");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 30px; font-weight: bold; color: #8b4a78;");

    QLabel* subtitle = new QLabel("A little game, a lot of fun!");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet("font-size: 13px; color: #9b7792;");

    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    QGroupBox* settings = new QGroupBox("Game Settings");
    QGridLayout* settingsLayout = new QGridLayout(settings);

    modeBox = new QComboBox;
    modeBox->addItems({"Player vs Player", "Player vs Computer"});

    difficultyBox = new QComboBox;
    difficultyBox->addItems({"Easy", "Medium", "Hard"});

    symbolBox = new QComboBox;
    symbolBox->addItems({"Play as X", "Play as O"});

    firstBox = new QComboBox;
    firstBox->addItems({"X starts", "O starts"});

    nameOneEdit = new QLineEdit("Player 1");
    nameTwoEdit = new QLineEdit("Player 2");

    settingsLayout->addWidget(new QLabel("Mode:"), 0, 0);
    settingsLayout->addWidget(modeBox, 0, 1);
    settingsLayout->addWidget(new QLabel("Difficulty:"), 0, 2);
    settingsLayout->addWidget(difficultyBox, 0, 3);
    settingsLayout->addWidget(new QLabel("Your symbol:"), 1, 0);
    settingsLayout->addWidget(symbolBox, 1, 1);
    settingsLayout->addWidget(new QLabel("First turn:"), 1, 2);
    settingsLayout->addWidget(firstBox, 1, 3);
    settingsLayout->addWidget(new QLabel("Player 1 name:"), 2, 0);
    settingsLayout->addWidget(nameOneEdit, 2, 1);
    settingsLayout->addWidget(new QLabel("Player 2 name:"), 2, 2);
    settingsLayout->addWidget(nameTwoEdit, 2, 3);

    mainLayout->addWidget(settings);

    statusLabel = new QLabel;
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setMinimumHeight(34);
    statusLabel->setStyleSheet("font-size: 17px; font-weight: bold; color: #764568;");
    mainLayout->addWidget(statusLabel);

    QFrame* boardFrame = new QFrame;
    boardFrame->setStyleSheet("QFrame { background: #f7eaf4; border-radius: 18px; }");
    QGridLayout* boardLayout = new QGridLayout(boardFrame);
    boardLayout->setSpacing(9);
    boardLayout->setContentsMargins(14, 14, 14, 14);

    for (int i = 0; i < 9; ++i) {
        cells[i] = new QPushButton;
        cells[i]->setFixedSize(112, 112);
        cells[i]->setFont(QFont("Arial", 34, QFont::Bold));
        cells[i]->setStyleSheet(
            "QPushButton { background: white; border: 2px solid #e7c8df; "
            "border-radius: 14px; color: #8b4a78; }"
            "QPushButton:hover { background: #fff6fc; }"
            "QPushButton:disabled { background: white; color: #8b4a78; }");
        boardLayout->addWidget(cells[i], i / 3, i % 3);
        connect(cells[i], &QPushButton::clicked, this, [this, i]() {
            handleCellClick(i);
        });
    }

    QHBoxLayout* boardRow = new QHBoxLayout;
    boardRow->addStretch();
    boardRow->addWidget(boardFrame);
    boardRow->addStretch();
    mainLayout->addLayout(boardRow);

    scoreLabel = new QLabel;
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setStyleSheet("font-size: 15px; color: #764568; padding: 8px;");
    mainLayout->addWidget(scoreLabel);

    QHBoxLayout* buttons = new QHBoxLayout;
    QPushButton* newRoundButton = new QPushButton("New Round");
    QPushButton* resetScoreButton = new QPushButton("Reset Scores");
    newRoundButton->setStyleSheet("QPushButton { background: #c77eae; color: white; padding: 11px; border-radius: 9px; font-weight: bold; }");
    resetScoreButton->setStyleSheet("QPushButton { background: #9876b5; color: white; padding: 11px; border-radius: 9px; font-weight: bold; }");
    buttons->addWidget(newRoundButton);
    buttons->addWidget(resetScoreButton);
    mainLayout->addLayout(buttons);

    central->setStyleSheet(
        "QWidget { background: #fff8fc; }"
        "QGroupBox { color: #81516f; font-weight: bold; border: 1px solid #e8cadd; "
        "border-radius: 10px; margin-top: 8px; padding: 10px; }"
        "QLineEdit, QComboBox { background: white; border: 1px solid #e4c5d9; "
        "border-radius: 6px; padding: 6px; color: #65435c; }");

    connect(newRoundButton, &QPushButton::clicked, this, &XOGame::startRound);
    connect(resetScoreButton, &QPushButton::clicked, this, [this]() {
        xScore = oScore = draws = 0;
        refreshScores();
        startRound();
    });

    connect(modeBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &XOGame::settingsChanged);
    connect(difficultyBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &XOGame::settingsChanged);
    connect(symbolBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &XOGame::settingsChanged);
    connect(firstBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &XOGame::settingsChanged);

    settingsChanged();
}

void XOGame::settingsChanged()
{
    difficultyBox->setEnabled(modeBox->currentIndex() == 1);
    symbolBox->setEnabled(modeBox->currentIndex() == 1);
    nameTwoEdit->setEnabled(modeBox->currentIndex() == 0);
    startRound();
}

void XOGame::startRound()
{
    bool vsComputer = modeBox->currentIndex() == 1;
    char humanSymbol = symbolBox->currentIndex() == 0 ? 'X' : 'O';
    char firstSymbol = firstBox->currentIndex() == 0 ? 'X' : 'O';

    QString name1 = nameOneEdit->text().trimmed();
    QString name2 = nameTwoEdit->text().trimmed();
    if (name1.isEmpty()) name1 = "Player 1";
    if (name2.isEmpty()) name2 = "Player 2";

    game.start(vsComputer, humanSymbol, firstSymbol, difficultyBox->currentIndex(),
               name1.toStdString(), name2.toStdString());

    refreshBoard();
    refreshStatus();
    if (game.isComputerTurn())
        computerTurn();
}

void XOGame::handleCellClick(int index)
{
    if (!game.makeHumanMove(index)) {
        if (game.isFinished())
            statusLabel->setText("The round is over. Press New Round.");
        else
            statusLabel->setText("That cell is already taken.");
        return;
    }

    refreshBoard();
    if (game.isFinished()) {
        finishRound();
        return;
    }

    refreshStatus();
    if (game.isComputerTurn())
        computerTurn();
}

void XOGame::computerTurn()
{
    game.makeComputerMove();
    refreshBoard();

    if (game.isFinished())
        finishRound();
    else
        refreshStatus();
}

void XOGame::refreshBoard()
{
    for (int i = 0; i < 9; ++i) {
        char mark = game.getBoard().at(i);
        cells[i]->setText(mark == ' ' ? "" : QString(QChar(mark)));
        cells[i]->setEnabled(!game.isFinished() && !game.isComputerTurn());
        if (mark == 'X')
            cells[i]->setStyleSheet("QPushButton { background: white; border: 2px solid #e7c8df; border-radius: 14px; color: #bd659d; }");
        else if (mark == 'O')
            cells[i]->setStyleSheet("QPushButton { background: white; border: 2px solid #e7c8df; border-radius: 14px; color: #7d78bd; }");
        else
            cells[i]->setStyleSheet("QPushButton { background: white; border: 2px solid #e7c8df; border-radius: 14px; color: #8b4a78; }");
    }
}

void XOGame::refreshStatus()
{
    if (game.isFinished())
        return;

    QString currentName = QString::fromStdString(game.getCurrentPlayerName());
    statusLabel->setText(currentName + " (" + QChar(game.getCurrentSymbol()) + ")'s turn");
}

void XOGame::refreshScores()
{
    scoreLabel->setText(QString("X: %1     O: %2     Draws: %3")
                        .arg(xScore).arg(oScore).arg(draws));
}

void XOGame::finishRound()
{
    if (game.getWinner() == 'X') {
        ++xScore;
        statusLabel->setText("X wins! Congratulations!");
    } else if (game.getWinner() == 'O') {
        ++oScore;
        statusLabel->setText("O wins! Congratulations!");
    } else {
        ++draws;
        statusLabel->setText("It's a draw!");
    }

    refreshBoard();
    refreshScores();
    QMessageBox::information(this, "Round finished", statusLabel->text());
}
