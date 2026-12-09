#pragma once
#include <string>

class Game
{

private:
    std::string playerNames[2];

    void showMenu(); // Отображение главного меню.

    void enterPlayerNames(); // Ввод имён игроков.

public:
    void run();
};