#include "Game.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <windows.h>

void Game::clearScreen() // Очистка консоли.
{
    std::system("cls");
}

void Game::waitForEnter() // Ожидание нажатия Enter.
{
    std::cout << "\nНажмите Enter для продолжения...";
    std::string input;
    std::getline(std::cin, input);
}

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
    std::cout << "Нажмите Enter для продолжения...";

    std::string input;
    std::getline(std::cin, input);
}

// Ввод координат клетки
// 1 - координаты введены правильно
// 2 - возврат в главное меню
// 0 - выход из игры
int Game::readCoordinate(int& row, int& col)
{
    while (true)
    {
        std::string coordinate;

        std::cout << "Введите координаты (например, A1): ";
        std::getline(std::cin, coordinate);

        if (coordinate == "M" || coordinate == "m")
        {
            return 2;
        }

        if (coordinate == "Q" || coordinate == "q")
        {
            return 0;
        }

        if (coordinate.length() < 2 || coordinate.length() > 3)
        {
            std::cout << "Неверные координаты.\n";
            continue;
        }

        char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(coordinate[0])));  // Переводим первый символ в верхний регистр.

        if (letter < 'A' || letter > 'J')
        {
            std::cout << "Столбец должен быть от A до J.\n";
            continue;
        }

        col = letter - 'A'; // Преобразуем букву в индекс столбца массива.

        int number = 0;
        bool valid = true;

        // Считываем оставшиеся символы и собираем из них число (номер строки)
        for (int i = 1; i < static_cast<int>(coordinate.length()); i++)
        {
            if (coordinate[i] < '0' || coordinate[i] > '9')
            {
                valid = false;
                break;
            }

            number = number * 10 + (coordinate[i] - '0');
        }

        if (!valid || number < 1 || number > 10)
        {
            std::cout << "Строка должна быть от 1 до 10.\n";
            continue;
        }

        row = number - 1;

        return 1;
    }
}

int Game::placeShips(int player) // Расстановка кораблей игрока.
{
    int shipSizes[4] = { 4, 3, 2, 1 };

    int shipCounts[4] = { 1, 2, 3, 4 };

    for (int type = 0; type < 4; type++) // Перебираем все 4 типа кораблей.
    {
        for (int ship = 0; ship < shipCounts[type]; ship++)
        {
            while (true)
            {
                clearScreen();

                std::cout << "РАССТАНОВКА КОРАБЛЕЙ\n";
                std::cout << "Игрок: " << playerNames[player] << "\n\n";

                boards[player].print(true);

                std::cout << "\nРазмер корабля: " << shipSizes[type] << "\n";

                std::cout << "Осталось кораблей этого типа: "
                    << shipCounts[type] - ship << "\n";

                std::cout << "\nM - главное меню";
                std::cout << "\nQ - выход из игры\n\n";

                int row, col;

                int result = readCoordinate(row, col);

                if (result != 1)
                {
                    return result;
                }

                char direction = 'H';

                if (shipSizes[type] > 1)
                {
                    std::cout << "Направление (H - горизонтально, V - вертикально): ";

                    std::string input;
                    std::getline(std::cin, input);

                    if (input == "M" || input == "m")
                    {
                        return 2;
                    }

                    if (input == "Q" || input == "q")
                    {
                        return 0;
                    }

                    if (input.length() != 1)
                    {
                        std::cout << "Неверное направление.\n";
                        waitForEnter();
                        continue;
                    }

                    direction = static_cast<char>(
                        std::toupper(static_cast<unsigned char>(input[0]))
                        );

                    if (direction != 'H' && direction != 'V')
                    {
                        std::cout << "Введите H или V.\n";
                        waitForEnter();
                        continue;
                    }
                }

                if (boards[player].placeShip(row, col, shipSizes[type], direction)) // Пытаемся разместить корабль на поле, если успешно, то переходим к следующему кораблю.
                {
                    break;
                }

                std::cout << "\nНевозможно установить корабль.";
                std::cout << "\nПопробуйте другие координаты.\n";

                waitForEnter();
            }
        }
    }

    clearScreen();

    std::cout << playerNames[player]
        << ", все корабли расставлены!\n";

    waitForEnter();

    return 1;
}

int Game::startGame()
{
    // Создаём новые пустые поля.
    boards[0] = Board();
    boards[1] = Board();

    clearScreen();

    enterPlayerNames();

    int result = placeShips(0); // Расстановка кораблей первого игрока.

    if (result != 1)
    {
        return result;
    }

    result = placeShips(1); // Расстановка кораблей второго игрока.

    if (result != 1)
    {
        return result;
    }

    return playGame(); // Начало сражения.
}

int Game::playGame() // Основной игровой процесс.
{
    int currentPlayer = 0;

    while (true)
    {
        clearScreen();

        int enemy = 1 - currentPlayer;

        std::cout << "         МОРСКОЙ БОЙ";

        std::cout << "\nПоле игрока " << playerNames[0] << ":\n";
        boards[0].print(false);

        std::cout << "\nХод игрока: " << playerNames[currentPlayer] << "\n";

        std::cout << "\nПоле игрока " << playerNames[1] << ":\n";
        boards[1].print(false);

        std::cout << "\nM - главное меню";
        std::cout << "\nQ - выход из игры\n\n";

        int row, col;

        int result = readCoordinate(row, col);

        if (result == 2)
        {
            return 2;
        }

        if (result == 0)
        {
            return 0;
        }

        char shotResult = boards[enemy].shoot(row, col); // Выполняем выстрел по полю противника.

        if (shotResult == 'A')
        {
            std::cout << "\nВ эту клетку уже стреляли.\n";
            waitForEnter();
            continue;
        }

        if (shotResult == 'H')
        {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10); // Цвет в консоли.
            std::cout << "\nПОПАДАНИЕ!\n";
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);


            if (boards[enemy].allShipsDestroyed()) // Проверяем, остались ли корабли противника.
            {
                clearScreen();

                std::cout << "          ПОБЕДА!\n";

                std::cout << "\nПобедитель: "
                    << playerNames[currentPlayer] << "\n";

                std::cout << "Все корабли противника уничтожены.\n";

                waitForEnter();

                return 2;
            }

            std::cout << "Вы получаете дополнительный выстрел.\n";

            waitForEnter();
        }
        else
        {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14); // Цвет в консоли.
            std::cout << "\nМИМО!\n";
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);

            waitForEnter();

            currentPlayer = enemy;
        }
    }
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
            int result = startGame();

            if (result == 0)
            {
                std::cout << "\nСпасибо за игру!\n";
                return;
            }

        }
        else if (choice == "2")
        {
            std::cout << "\nСпасибо за игру!\n";
            return;
        }
        else
        {
            std::cout << "\nНеверный выбор.\n";
            waitForEnter();
        }
    }
}