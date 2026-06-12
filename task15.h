#pragma once

#include <string>
#include "stack.h"
 
int safeInt(int minv, int maxv, const std::string& prompt); // безопасное чтение целого числа 
void printStack(Stack& s);   // печать стека снизу вверх
bool isCorrect(int N, Stack stacks[]);
void solve(int N, Stack stacks[]);
void manualInput(int& N, Stack stacks[]);
void fileInput(int& N, Stack stacks[], const std::string& fname);
void randomInput(int& N, Stack stacks[]);
void printAll(int N, Stack stacks[]);

