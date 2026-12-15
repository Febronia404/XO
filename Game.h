#ifndef GAME_H
#define GAME_H

#include <memory>
#include <string>
#include "Board.h"
#include "Player.h"

class Game
{
private:
    Board gameBoard;
    std::unique_ptr<Player> players[2];
    int currentPlayerIndex;
    bool finished;
    char winningSymbol;

    int indexOfSymbol(char symbol) const;
    void updateResult();
    bool playTurn();

public:
    Game();

    void start(bool vsComputer,
               char humanSymbol,
               char firstSymbol,
               int difficulty,
               const std::string& humanName,
               const std::string& secondName);

    bool makeHumanMove(int cellIndex);
    bool makeComputerMove();

    const Board& getBoard() const;
    char getCurrentSymbol() const;
    std::string getCurrentPlayerName() const;
    bool isComputerTurn() const;
    bool isFinished() const;
    char getWinner() const;
    bool isDraw() const;
};

#endif
