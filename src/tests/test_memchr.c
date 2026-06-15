#include "test_main.h"


// Тест 1: Обычный успешный поиск символа
START_TEST(test_memchr_basic_found) {
    char data[] = "School 21";
    char target = '2';
    s21_size n = 9;

    ck_assert_ptr_eq(s21_memchr(data, target, n), memchr(data, target, n));
}
END_TEST

// Тест 2: Символ отсутствует в строке
START_TEST(test_memchr_not_found) {
    char data[] = "School 21";
    char target = 'x';
    s21_size n = 9;

    ck_assert_ptr_eq(s21_memchr(data, target, n), memchr(data, target, n));
}
END_TEST

// Тест 3: Размер поиска n = 0 (Функция должна сразу вернуть NULL, даже если символ есть)
START_TEST(test_memchr_zero_length) {
    char data[] = "School 21";
    char target = 'S'; // Символ стоит первым
    s21_size n = 0;    // Но искать просим в 0 байт

    ck_assert_ptr_eq(s21_memchr(data, target, n), memchr(data, target, n));
}
END_TEST

// Тест 4: Символ находится на самой первой позиции (Индекс 0)
START_TEST(test_memchr_first_byte) {
    char data[] = "School 21";
    char target = 'S';
    s21_size n = 9;

    ck_assert_ptr_eq(s21_memchr(data, target, n), memchr(data, target, n));
}
END_TEST

// Тест 5: Символ находится на самой последней допустимой позиции (Индекс n - 1)
START_TEST(test_memchr_last_byte) {
    char data[] = "School 21";
    char target = '1';
    s21_size n = 9;

    ck_assert_ptr_eq(s21_memchr(data, target, n), memchr(data, target, n));
}
END_TEST

// Тест 6: Поиск нуль-терминатора '\0' как обычного байта
START_TEST(test_memchr_null_terminator) {
    char data[] = "School\0 21"; // Нуль-терминатор посреди строки
    char target = '\0';
    s21_size n = 10;

    ck_assert_ptr_eq(s21_memchr(data, target, n), memchr(data, target, n));
}
END_TEST

// Тест 7: Работа с расширенными символами (Extended ASCII / Отрицательные char)
// Важно, так как memchr должна приводить всё к типу unsigned char
START_TEST(test_memchr_extended_ascii) {
    char data[] = "Обычный текст с флагом \xFF внутри";
    char target = (char)255; // Или '\xFF'
    s21_size n = 30;

    ck_assert_ptr_eq(s21_memchr(data, target, n), memchr(data, target, n));
}
END_TEST

Suite *test_memchr_suite(void) {
    Suite *s = suite_create("s21_memchr_tests");
    TCase *tc = tcase_create("memchr_edge_cases");

    // базовые тесты
    tcase_add_test(tc, test_memchr_basic_found);
    tcase_add_test(tc, test_memchr_not_found);

    // ГРАНИЧНЫЕ ТЕСТЫ:
    tcase_add_test(tc, test_memchr_zero_length);
    tcase_add_test(tc, test_memchr_first_byte);
    tcase_add_test(tc, test_memchr_last_byte);
    tcase_add_test(tc, test_memchr_null_terminator);
    tcase_add_test(tc, test_memchr_extended_ascii);

    suite_add_tcase(s, tc);

    return s;
}