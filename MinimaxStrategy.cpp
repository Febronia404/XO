#include "MinimaxStrategy.h"

int MinimaxStrategy::minimax(Board board, char currentSymbol, char computerSymbol) const
{
    char result = board.winner();

    if (result == computerSymbol)
        return 10;
    if (result != ' ' && result != computerSymbol)
        return -10;
    if (board.isDraw())
        return 0;

    bool maximizing = (currentSymbol == computerSymbol);
    int bestScore = maximizing ? -1000 : 1000;

    for (int i = 0; i < 9; ++i) {
        if (!board.isEmpty(i))
            continue;

        Board next = board;
        next.placeMark(i, currentSymbol);

        char nextSymbol = (currentSymbol == 'X') ? 'O' : 'X';
        int score = minimax(next, nextSymbol, computerSymbol);

        if (maximizing) {
            if (score > bestScore)
                bestScore = score;
        } else {
            if (score < bestScore)
                bestScore = score;
        }
    }

    return bestScore;
}

int MinimaxStrategy::chooseMove(const Board& board, char computerSymbol)
{
    int bestMove = -1;
    int bestScore = -1000;
    char humanSymbol = (computerSymbol == 'X') ? 'O' : 'X';

    for (int i = 0; i < 9; ++i) {
        if (!board.isEmpty(i))
            continue;

        Board next = board;
        next.placeMark(i, computerSymbol);

        int score = minimax(next, humanSymbol, computerSymbol);

        if (score > bestScore) {
            bestScore = score;
            bestMove = i;
        }
    }

    return bestMove;
}
