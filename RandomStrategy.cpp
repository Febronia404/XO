#include "RandomStrategy.h"
#include <vector>
#include <cstdlib>

int RandomStrategy::chooseMove(const Board& board, char computerSymbol)
{
    (void)computerSymbol;
    std::vector<int> available;

    for (int i = 0; i < 9; ++i) {
        if (board.isEmpty(i))
            available.push_back(i);
    }

    if (available.empty())
        return -1;

    return available[std::rand() % available.size()];
}
