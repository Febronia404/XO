#ifndef BOARD_H
#define BOARD_H

class Board
{
private:
    char cells[9];

public:
    Board();

    void reset();
    bool isEmpty(int index) const;
    bool placeMark(int index, char symbol);
    char at(int index) const;
    char winner() const;
    bool isDraw() const;
};

#endif
