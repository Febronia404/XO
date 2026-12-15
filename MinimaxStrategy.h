#ifndef MINIMAXSTRATEGY_H
#define MINIMAXSTRATEGY_H

#include "Strategy.h"

class MinimaxStrategy : public Strategy
{
private:
    int minimax(Board board, char currentSymbol, char computerSymbol) const;

public:
    int chooseMove(const Board& board, char computerSymbol) override;
};

#endif
