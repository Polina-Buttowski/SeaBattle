#pragma once
#include <string>
#include "Board.h"

class Game
{

private:
    std::string playerNames[2];

    Board boards[2]; // Игровые поля.

    void showMenu(); // Отображение главного меню.

    void enterPlayerNames(); // Ввод имён игроков.
   
    int startGame(); // Начало новой игры.
   
    int placeShips(int player); // Расстановка кораблей.
    
    int playGame(); // Основной игровой процесс.
   
    int readCoordinate(int& row, int& col); // Ввод координат.
    
    void clearScreen(); // Очистка консоли.

    void waitForEnter(); // Ожидание нажатия Enter.

public:
    void run();
};