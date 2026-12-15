#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"

class HumanPlayer : public Player
{
private:
    int pendingMove;

public:
    HumanPlayer(const std::string& playerName, char playerSymbol);

    void setPendingMove(int index) override;
    int chooseMove(const Board& board) override;
    bool isComputer() const override;
};

#endif
