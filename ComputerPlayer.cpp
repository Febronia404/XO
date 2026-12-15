#include "ComputerPlayer.h"
#include <utility>

ComputerPlayer::ComputerPlayer(const std::string& playerName,
                               char playerSymbol,
                               std::unique_ptr<Strategy> computerStrategy)
    : Player(playerName, playerSymbol), strategy(std::move(computerStrategy))
{
}

int ComputerPlayer::chooseMove(const Board& board)
{
    if (!strategy)
        return -1;

    return strategy->chooseMove(board, symbol);
}

bool ComputerPlayer::isComputer() const
{
    return true;
}

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> newStrategy)
{
    strategy = std::move(newStrategy);
}
