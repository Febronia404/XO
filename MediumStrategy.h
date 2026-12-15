#ifndef MEDIUMSTRATEGY_H
#define MEDIUMSTRATEGY_H

#include "Strategy.h"

class MediumStrategy : public Strategy
{
private:
    int findWinningMove(const Board& board, char symbol) const;

public:
    int chooseMove(const Board& board, char computerSymbol) override;
};

#endif
