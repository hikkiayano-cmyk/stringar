#include "s21_string.h"

s21_size strlen(const char *str) {
    s21_size lenght = 0; // инициализация переменной результата
    while (str[lenght] != '\0') lenght++;
    
    return lenght; // единственная точка выхода
}