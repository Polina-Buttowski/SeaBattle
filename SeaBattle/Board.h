#pragma once

class Board
{

private:
    char cells[10][10];
    bool isInside(int row, int col);

public:
    Board();
    void print();
    bool placeShip(int row, int col, int size, char direction);
};
