#include "Game.h"
#include <iostream>
#include <string>
#include <cstdlib>

void Game::showMenu() // Отображение главного меню.
{
    std::system("cls");

    std::cout << "МОРСКОЙ БОЙ\n";
    std::cout << "1. Начать новую игру\n";
    std::cout << "2. Выйти из игры\n";
    std::cout << "Ваш выбор: ";
}

void Game::enterPlayerNames() // Ввод имён игроков.
{
    std::cout << "\nВведите имя первого игрока: ";
    std::getline(std::cin, playerNames[0]); // Использую getline, чтобы имена могли содержать пробелы.

    std::cout << "Введите имя второго игрока: ";
    std::getline(std::cin, playerNames[1]);

    if (playerNames[0].empty()) // Проверка: если игрок просто нажал Enter, имя по умолчанию.
    {
        playerNames[0] = "Игрок 1";
    }

    if (playerNames[1].empty())
    {
        playerNames[1] = "Игрок 2";
    }

    std::cout << "\nДобро пожаловать!\n";
    std::cout << playerNames[0] << " против "
        << playerNames[1] << "\n";

    std::cout << "\nИгра скоро начнётся.\n";
    std::cout << "Нажмите Enter для возврата в меню...";

    std::string input;
    std::getline(std::cin, input);
}

void Game::run()
{
    while (true)
    {
        showMenu();

        std::string choice;
        std::getline(std::cin, choice);

        if (choice == "1")
        {
            enterPlayerNames();
        }
        else if (choice == "2")
        {
            std::cout << "\nСпасибо за игру.\n";
            return;
        }
        else
        {
            std::cout << "\nНеверный выбор.\n";
            std::cout << "Нажмите Enter...";

            std::getline(std::cin, choice);
        }
    }
}