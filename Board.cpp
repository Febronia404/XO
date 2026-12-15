#include "Board.h"

Board::Board()
{
    reset();
}

void Board::reset()
{
    for (int i = 0; i < 9; ++i)
        cells[i] = ' ';
}

bool Board::isEmpty(int index) const
{
    return index >= 0 && index < 9 && cells[index] == ' ';
}

bool Board::placeMark(int index, char symbol)
{
    if (!isEmpty(index) || (symbol != 'X' && symbol != 'O'))
        return false;

    cells[index] = symbol;
    return true;
}

char Board::at(int index) const
{
    if (index < 0 || index >= 9)
        return ' ';
    return cells[index];
}

char Board::winner() const
{
    const int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; ++i) {
        int a = lines[i][0];
        int b = lines[i][1];
        int c = lines[i][2];

        if (cells[a] != ' ' && cells[a] == cells[b] && cells[b] == cells[c])
            return cells[a];
    }

    return ' ';
}

bool Board::isDraw() const
{
    if (winner() != ' ')
        return false;

    for (int i = 0; i < 9; ++i) {
        if (cells[i] == ' ')
            return false;
    }

    return true;
}
