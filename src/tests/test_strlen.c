#include "test_main.h"


// Тест 1: Обычная стандартная строка
START_TEST(test_strlen_basic) {
    char str[] = "Hello, School 21!";
    
    ck_assert_int_eq(s21_strlen(str), strlen(str));
}
END_TEST

// Тест 2: Пустая строка (Длина должна быть строго 0)
START_TEST(test_strlen_empty) {
    char str[] = "";
    
    ck_assert_int_eq(s21_strlen(str), strlen(str));
}
END_TEST

// Тест 3: Строка, состоящая только из одного нуль-терминатора
START_TEST(test_strlen_only_null) {
    char str[] = "\0";
    
    ck_assert_int_eq(s21_strlen(str), strlen(str));
}
END_TEST

// Тест 4: Строка со скрытым нулем внутри (Важнейший тест!)
// Функция должна остановиться на первом \0 и вернуть 5, проигнорировав "World"
START_TEST(test_strlen_hidden_null) {
    char str[] = "Hello\0World";
    
    ck_assert_int_eq(s21_strlen(str), strlen(str));
}
END_TEST

// Тест 5: Строка, состоящая только из пробелов и спецсимволов
START_TEST(test_strlen_special_chars) {
    char str[] = " \n\t\b\\\"";
    
    ck_assert_int_eq(s21_strlen(str), strlen(str));
}
END_TEST

// Тест 6: Длинная строка (Проверяем, что счетчик не переполняется на больших объемах)
START_TEST(test_strlen_long_string) {
    char str[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. "
                 "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. "
                 "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris "
                 "nisi ut aliquip ex ea commodo consequat.";
                 
    ck_assert_int_eq(s21_strlen(str), strlen(str));
}
END_TEST


Suite *test_strlen_suite(void) {
    Suite *s = suite_create("s21_strlen_tests");
    TCase *tc = tcase_create("strlen_cases");

    tcase_add_test(tc, test_strlen_basic);
    tcase_add_test(tc, test_strlen_empty);
    tcase_add_test(tc, test_strlen_only_null);
    tcase_add_test(tc, test_strlen_hidden_null);
    tcase_add_test(tc, test_strlen_special_chars);
    tcase_add_test(tc, test_strlen_long_string);

    suite_add_tcase(s, tc);
    return s;
}


/*
1. test_strlen_basic — это «Счастливый путь» (Happy Path)
Здесь ты тестируешь функцию на обычных, идеальных данных.

Что подаем на вход: Стандартную строку со словами и символами ("Hello, School 21!").

Какая цель: Проверить, что базовая математика твоего алгоритма вообще работает.
Что цикл корректно считает символы от начала и доходит до конца, выдавая ожидаемые 17.


2. test_strlen_empty — это «Граничный случай» (Edge Case)
Здесь ты тестируешь функцию на минимально допустимых экстремальных данных.

Что подаем на вход: Пустую строку ("").
В памяти компьютера это просто один единственный нулевой символ \0.

Какая цель: Проверить, как твоя функция ведет себя в
искусственно созданной «стрессовой» ситуации.


Зачем разделять это на два теста?
Представь, что кто-то из твоей команды (например, Пир 2) написал код s21_strlen
с небольшой ошибкой: его цикл do-while сначала прибавляет счетчик,
а только потом проверяет, не закончилась ли строка.



ВАЖНО ПРИ ВЫПОЛНЕНИЕ 5-ой ЧАСТИ:
 
Нам нужно будет добавить третью проверку на _NULL

Единственные функции в этом проекте, которые обязаны адекватно реагировать на NULL
и не падать — это функции специальной обработки строк из пятой части задания
(s21_to_upper, s21_to_lower, s21_insert, s21_trim).

Там в ТЗ прямо написано: "В случае какой-либо ошибки возвращается значение NULL".
Вот для них тесты на NULL будут обязательны!
*/