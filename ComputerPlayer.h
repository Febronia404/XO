#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include <memory>
#include "Player.h"
#include "Strategy.h"

class ComputerPlayer : public Player
{
private:
    std::unique_ptr<Strategy> strategy;

public:
    ComputerPlayer(const std::string& playerName,
                   char playerSymbol,
                   std::unique_ptr<Strategy> computerStrategy);

    int chooseMove(const Board& board) override;
    bool isComputer() const override;
    void setStrategy(std::unique_ptr<Strategy> newStrategy);
};

#endif
