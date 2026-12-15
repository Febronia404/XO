#include "HumanPlayer.h"

HumanPlayer::HumanPlayer(const std::string& playerName, char playerSymbol)
    : Player(playerName, playerSymbol), pendingMove(-1)
{
}

void HumanPlayer::setPendingMove(int index)
{
    pendingMove = index;
}

int HumanPlayer::chooseMove(const Board& board)
{
    (void)board;
    int move = pendingMove;
    pendingMove = -1;   // used up, so one click cannot be played twice
    return move;
}

bool HumanPlayer::isComputer() const
{
    return false;
}
