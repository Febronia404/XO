#ifndef RANDOMSTRATEGY_H
#define RANDOMSTRATEGY_H

#include "Strategy.h"

class RandomStrategy : public Strategy
{
public:
    int chooseMove(const Board& board, char computerSymbol) override;
};

#endif
