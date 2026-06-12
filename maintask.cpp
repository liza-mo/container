#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "stack.h"
#include "task15.h"


void showHelp() {
    std::cout << "\n ~ СПРАВКА ~ \n";
    std::cout << "Задача: на складе есть N стопок контейнеров.\n";
    std::cout << "В каждой стопке контейнеры лежат друг на друге (снизу вверх).\n";
    std::cout << "Автопогрузчик может взять верхний контейнер из любой стопки\n";
    std::cout << "и положить его сверху в любую стопку.\n";
    std::cout << "Цель: расставить контейнеры так, чтобы в стопке i находились\n";
    std::cout << "только контейнеры вида i (для всех i от 1 до N).\n";
    std::cout << "Программа выводит последовательность действий (откуда и куда переложить).\n";
    std::cout << "Если решения нет (например, для N=1 и есть контейнер не вида 1) – выводит 0.\n";
    std::cout << "Если контейнеры уже расставлены правильно – ничего не выводит.\n";
}


void showExample() {
    std::cout << "\n ~ ПРИМЕР ~ \n";
    std::cout << "Входные данные:\n";
    std::cout << "3\n";
    std::cout << "4 1 2 3 2\n";
    std::cout << "0\n";
    std::cout << "0\n\n";
    std::cout << "Обозначения: первая строка – N=3 (три стопки).\n";
    std::cout << "Стопка 1: 4 контейнера снизу вверх: 1,2,3,2.\n";
    std::cout << "Стопка 2 и 3 пусты.\n";
    std::cout << "Ожидаемый вывод (одно из возможных решений):\n";
    std::cout << "1 2\n1 3\n1 2\n... (и так далее)\n";
    std::cout << "В итоге в стопке 1 – только единицы, в стопке 2 – двойки, в стопке 3 – тройки.\n";
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::setlocale(LC_ALL, "Russian");

    std::cout << "\n    АВТОПОГРУЗЧИК. ПЕРЕСТАНОВКА КОНТЕЙНЕРОВ\n";
    while (true) {
        std::cout << "\n ~ ГЛАВНОЕ МЕНЮ ~ \n";
        std::cout << "1. Справка\n";
        std::cout << "2. Пример\n";
        std::cout << "3. Решение\n";
        std::cout << "4. Выход\n";
        int choice = safeInt(1, 4, "Выберите пункт: ");

        if (choice == 4) break;

        if (choice == 1) {
            showHelp();
            continue;
        }
        if (choice == 2) {
            showExample();
            continue;
        }


        std::cout << "\n ~ Выберите способ заполнения данных ~ \n";
        std::cout << "1. Ввод с консоли\n";
        std::cout << "2. Ввод из файла\n";
        std::cout << "3. Случайная генерация\n";
        int sub = safeInt(1, 3, "Ваш выбор: ");

        int N = 0;
        Stack stacks[500];

        try {
            switch (sub) {
                case 1:
                    manualInput(N, stacks);
                    break;
                case 2: {
                    std::string fname;
                    std::cout << "Введите имя файла: ";
                    std::getline(std::cin, fname);
                    fileInput(N, stacks, fname);;
                    break;
                }
                case 3:
                    randomInput(N, stacks);
                    break;
            }
            // Проверка, что уже правильно расставлено
            if (isCorrect(N, stacks)) {
                continue;
            }
            std::cout << "\n ~ Входные данные (снизу вверх) ~ \n";
            printAll(N, stacks);
            std::cout << "\n ~ Последовательность действий ~ \n";
            solve(N, stacks);
            std::cout << "\n ~ Итоговое состояние стопок (снизу вверх) ~ \n";
            printAll(N, stacks);
        } catch (const StackException& e) {
            // Исключение, связанное с некорректными данными – выводим только 0
            std::cout << "0\n";
        } catch (const std::exception& e) {
            // Любые другие ошибки – выводим сообщение, но не прерываем программу
            std::cerr << "\n!!! НЕОЖИДАННАЯ ОШИБКА: " << e.what() << std::endl;
        }
    }
    return 0;
}
       