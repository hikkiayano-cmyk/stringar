#ifndef TEST_MAIN_H
#define TEST_MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <check.h>        // Библиотека Check
#include "../s21_string.h" // Наша библиотека

// Прототипы функций, которые возвращают наборы тестов
Suite *test_strlen_suite(void);
// Сюда мы будем дописывать свои строки, например: Suite *test_memset_suite(void);

#endif