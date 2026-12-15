#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Board.h"

class Player
{
protected:
    std::string name;
    char symbol;

public:
    Player(const std::string& playerName, char playerSymbol);
    virtual ~Player() {}

    char getSymbol() const;
    std::string getName() const;

    virtual int chooseMove(const Board& board) = 0;
    virtual bool isComputer() const = 0;

    // Only a human uses this; for a computer it does nothing.
    virtual void setPendingMove(int index) { (void)index; }
};

#endif
