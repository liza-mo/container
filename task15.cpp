#include "task15.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <limits>
#include <string>

//безопасный ввод целого числа 
int safeInt(int minv, int maxv, const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        size_t start = line.find_first_not_of(" \t");
        if (start == std::string::npos) {
            std::cout << "Ошибка. Введите целое число.\n";
            continue;
        }
        size_t end = line.find_last_not_of(" \t");
        line = line.substr(start, end - start + 1);
        bool valid = true;
        for (size_t i = 0; i < line.size(); ++i) {
            if (i == 0 && line[i] == '-') continue;
            if (!std::isdigit(static_cast<unsigned char>(line[i]))) {
                valid = false;
                break;
            }
        }
        if (!valid) {
            std::cout << "Ошибка. Введите целое число.\n";
            continue;
        }
        long long x = std::stoll(line);
        if (x < minv || x > maxv) {
            std::cout << "Ошибка. Введите от " << minv << " до " << maxv << ".\n";
            continue;
        }
        return static_cast<int>(x);
    }
}

// печать стека временно вынимаем все элементы, 
//запоминаем в массиве, выводим снизу вверх, затем восстанавливаем
void printStack(Stack& s) {
    int arr[500];
    int cnt = 0;
    while (!s.empty()) {
        arr[cnt++] = s.top();
        s.pop();
    }
    for (int i = cnt-1; i >= 0; --i) std::cout << arr[i] << " ";
    for (int i = cnt-1; i >= 0; --i) s.push(arr[i]);
}

// проверка все ли стопки уже содержат только контейнеры своего вида
bool isCorrect(int N, Stack stacks[]) {
    for (int i = 0; i < N; ++i) {
        int arr[500];
        int cnt = 0;
        while (!stacks[i].empty()) {
            arr[cnt++] = stacks[i].top();
            stacks[i].pop();
        }
        for (int j = 0; j < cnt; ++j) {
            if (arr[j] != i+1) {
                // восстанавливаем стек
                for (int k = cnt-1; k >= 0; --k) stacks[i].push(arr[k]);
                return false;
            }
        }
        for (int k = cnt-1; k >= 0; --k) stacks[i].push(arr[k]);
    }
    return true;
}

//перестановка контейнеров
void solve(int N, Stack stacks[]) {
    
    if (isCorrect(N, stacks)) return;

    if (N == 1) {       //проверка на все еденицы
        bool ok = true;
        int arr[500];
        int cnt = 0;
        while (!stacks[0].empty()) {
            arr[cnt++] = stacks[0].top();
            stacks[0].pop();
        }
        for (int i = 0; i < cnt; ++i) if (arr[i] != 1) ok = false;
        for (int i = cnt-1; i >= 0; --i) stacks[0].push(arr[i]);
        if (!ok) std::cout << "0\n";
        return;
    }


    if (N == 2) {
        // перекладываем всё из стопки 2 в стопку 1
        while (!stacks[1].empty()) {
            int v = stacks[1].top(); stacks[1].pop();
            stacks[0].push(v);
            std::cout << "2 1\n";
        }
        // перекладываем всё из стопки 1 в стопку 2
        while (!stacks[0].empty()) {
            int v = stacks[0].top(); stacks[0].pop();
            stacks[1].push(v);
            std::cout << "1 2\n";
        }
        // теперь все во второй стопке, перекладываем единицы обратно в 1
        int arr[500];
        int cnt = 0;
        while (!stacks[1].empty()) {
            arr[cnt++] = stacks[1].top();
            stacks[1].pop();
        }
        for (int i = cnt-1; i >= 0; --i) stacks[1].push(arr[i]);
        for (int i = 0; i < cnt; ++i) {
            int v = stacks[1].top(); stacks[1].pop();
            if (v == 1) {
                stacks[0].push(v);
                std::cout << "2 1\n";
            } else {
                stacks[1].push(v);
                std::cout << "2 2\n";
            }
        }
        return;
    }

   
    // перекладываем все контейнеры из стопок 2..N в стопку 1 (индекс 0)
    for (int i = 1; i < N; ++i) {
        while (!stacks[i].empty()) {
            int v = stacks[i].top(); stacks[i].pop();
            stacks[0].push(v);
            std::cout << i+1 << " 1\n";
        }
    }

    int last = N-1;          // индекс последней стопки (будет временной)
    for (int cur = N; cur >= 2; --cur) {
        int target = cur-1;   // индекс целевой стопки для вида cur
        int temp = (last != target) ? last : last-1; // выбираем временную стопку, отличную от целевой

        // распределяем из стопки 0 в target и temp
        while (!stacks[0].empty()) {
            int v = stacks[0].top(); stacks[0].pop();
            if (v == cur) {
                stacks[target].push(v);
                std::cout << "1 " << target+1 << "\n";
            } else {
                stacks[temp].push(v);
                std::cout << "1 " << temp+1 << "\n";
            }
        }
        // возвращаем временные контейнеры обратно в стопку 0
        while (!stacks[temp].empty()) {
            int v = stacks[temp].top(); stacks[temp].pop();
            stacks[0].push(v);
            std::cout << temp+1 << " 1\n";
        }
    }

    // перекладываем неправильные верхние контейнеры, пока не останется ни одного
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < N; ++i) {
            if (stacks[i].empty()) continue;
            int val = stacks[i].top();
            int target = val - 1;
            if (target != i) {
                stacks[i].pop();
                stacks[target].push(val);
                std::cout << i+1 << " " << target+1 << "\n";
                changed = true;
                break;
            }
        }
    }
}

// ручной ввод с консоли
void manualInput(int& N, Stack stacks[]) {
    N = safeInt(1, 500, "Введите количество стопок N (1..500): ");
    for (int i = 0; i < N; ++i) {
        std::cout << "\nСтопка " << i+1 << " (снизу вверх):\n";
        int k = safeInt(0, 500, "  Количество контейнеров: ");
        int* arr = new int[k];
        for (int j = 0; j < k; ++j) {
            arr[j] = safeInt(1, N, "  Вид контейнера " + std::to_string(j+1) + ": ");
        }
        // кладём в стек первый введённый внизу, последний  наверху
        for (int j = 0; j < k; ++j) stacks[i].push(arr[j]);
        delete[] arr;
    }
}

// ввод из файла
void fileInput(int& N, Stack stacks[], const std::string& fname) {
    std::ifstream f(fname);
    if (!f) throw std::runtime_error("Не удалось открыть файл");
    if (!(f >> N)) throw std::runtime_error("Некорректный формат файла");
    if (N < 1 || N > 500) throw std::runtime_error("Некорректное N (должно быть 1..500)");
    for (int i = 0; i < N; ++i) {
        int k;
        if (!(f >> k)) throw std::runtime_error("Ошибка чтения количества контейнеров");
        if (k < 0) throw std::runtime_error("Отрицательное количество контейнеров");
        int* arr = new int[k];
        for (int j = 0; j < k; ++j) {
            if (!(f >> arr[j])) {
                delete[] arr;
                throw std::runtime_error("Ошибка чтения вида контейнера");
            }
            if (arr[j] < 1 || arr[j] > N) {
                delete[] arr;
                throw StackException(); // отсутствие решения
            }
        }
        for (int j = 0; j < k; ++j) stacks[i].push(arr[j]);
        delete[] arr;
    }
    f.close();
}

// случайная генерация данных
void randomInput(int& N, Stack stacks[]) {
    N = safeInt(1, 500, "Введите количество стопок N (1..500): ");
    int maxPerStack = rand() % 10 + 1;
    std::cout << "Генерация случайных данных (макс. контейнеров в стопке: " << maxPerStack << ")\n";
    for (int i = 0; i < N; ++i) {
        int k = rand() % (maxPerStack + 1);
        int* arr = new int[k];
        for (int j = 0; j < k; ++j) arr[j] = rand() % N + 1;
        for (int j = 0; j < k; ++j) stacks[i].push(arr[j]);
        delete[] arr;
    }
}

// вывод всех стопок
void printAll(int N, Stack stacks[]) {
    for (int i = 0; i < N; ++i) {
        std::cout << i+1 << ": ";
        printStack(stacks[i]);
        std::cout << "\n";
    }
}