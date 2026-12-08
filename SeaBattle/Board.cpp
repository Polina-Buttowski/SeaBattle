#include "Board.h"
#include <iostream>

Board::Board()
{
    for (int row = 0; row < 10; row++)
    {
        for (int col = 0; col < 10; col++)
        {
            cells[row][col] = '~';
        }
    }
}





void Board::print()
{
    std::cout << "      A B C D E F G H I J\n";

    for (int row = 0; row < 10; row++)
    {
        if (row + 1 < 10)
        {
            std::cout << " ";
        }

        std::cout << row + 1 << "    ";

        for (int col = 0; col < 10; col++)
        {
            std::cout << cells[row][col] << " ";
        }

        std::cout << "\n";
    }
}





bool Board::isInside(int row, int col) // Проверка границ игрового поля
{
    return row >= 0 && row < 10 &&
        col >= 0 && col < 10;
}







bool Board::placeShip(int row, int col, int size, char direction)
{
    // Проверяем допустимый размер корабля
    if (size < 1 || size > 4)
    {
        return false;
    }

    // Проверяем начальные координаты
    if (!isInside(row, col))
    {
        return false;
    }



    int endRow = row;
    int endCol = col;

    if (direction != 'H' && direction != 'V')
    {
        return false;
    }

    if (direction == 'H')
    {
        endCol += size - 1;
    }
    else
    {
        endRow += size - 1;
    }

 

    if (!isInside(row, col) || !isInside(endRow, endCol))// Проверка: помещается ли корабль на поле?
    {
        return false;
    }



    for (int i = 0; i < size; i++)// Проверка свободны ли клетки корабля?
    {
        int currentRow = row;
        int currentCol = col;

        if (direction == 'H')
        {
            currentCol += i;
        }
        else
        {
            currentRow += i;
        }

        if (cells[currentRow][currentCol] != '~')
        {
            return false;
        }
    }



    for (int r = row - 1; r <= endRow + 1; r++)// Проверяем соседние клетки
    {
        for (int c = col - 1; c <= endCol + 1; c++)
        {
            if (!isInside(r, c))
            {
                continue;
            }

            // Проверяем, не находится ли здесь другой корабль
            if (cells[r][c] == 'S')
            {
                return false;
            }
        }
    }





    for (int i = 0; i < size; i++)//Размещение корабля
    {
        if (direction == 'H')
        {
            cells[row][col + i] = 'S';
        }
        else
        {
            cells[row + i][col] = 'S';
        }
    }

    return true;
}

