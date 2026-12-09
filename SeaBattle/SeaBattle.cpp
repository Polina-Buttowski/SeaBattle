#include "Board.h"
#include "Game.h"
#include <windows.h>

int main()
{
    SetConsoleCP(CP_UTF8); // Для русского языка.
    SetConsoleOutputCP(CP_UTF8);

    Game game;
    game.run();

    return 0;
}