#include "Board.h"
#include <windows.h> 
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





void Board::print(bool showShips)
{
    std::cout << "    A B C D E F G H I J\n";

    for (int row = 0; row < 10; row++)
    {
        if (row + 1 < 10)
        {
            std::cout << " ";
        }

        std::cout << row + 1 << "  ";

        for (int col = 0; col < 10; col++)
        {
            char symbol = cells[row][col];

            if (!showShips && symbol == 'S')//Скрываем корабли если нужно
            {
                symbol = '~';
            }

            if (symbol == 'S') {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 11); //Окрашивание корабля в голубой цвет
            }

            else if (symbol == 'X') {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12); //Окрашивание попадания в красный цввет
            }

            else if (symbol == 'o')
            {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14); //Окрашивание промаха в желтый цвет
            }
            else {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); //Сброс окрашивания
            }


            std::cout << symbol << " ";

            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); //Сброс окрашивания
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




char Board::shoot(int row, int col)
{
    if (!isInside(row, col))
    {
        return 'A'; //Недопустимое значение
    }

    if (cells[row][col] == 'X' || cells[row][col] == 'o')
    {
        return 'A';//Недопустимое значение
    }


    if (cells[row][col] == 'S')
    {
        cells[row][col] = 'X';
        return 'H'; //Попадание
    }
    cells[row][col] = 'o';
    return 'M'; //Промах
}






bool Board::allShipsDestroyed()
{
    for (int row = 0; row < 10; row++)
    {
        for (int col = 0; col < 10; col++)
        {
            if (cells[row][col] == 'S') //Проверка остался ли хоть один корабль
            {
                return false;
            }
        }
    }

    return true;
}

