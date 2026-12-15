#include "MediumStrategy.h"
#include "RandomStrategy.h"

int MediumStrategy::findWinningMove(const Board& board, char symbol) const
{
    for (int i = 0; i < 9; ++i) {
        if (!board.isEmpty(i))
            continue;

        Board test = board;
        test.placeMark(i, symbol);

        if (test.winner() == symbol)
            return i;
    }

    return -1;
}

int MediumStrategy::chooseMove(const Board& board, char computerSymbol)
{
    int move = findWinningMove(board, computerSymbol);
    if (move != -1)
        return move;

    char humanSymbol = (computerSymbol == 'X') ? 'O' : 'X';
    move = findWinningMove(board, humanSymbol);
    if (move != -1)
        return move;

    RandomStrategy random;
    return random.chooseMove(board, computerSymbol);
}
