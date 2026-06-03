#include "test_main.h"

// Тест 1: Базовое заполнение строки символом 'X'
START_TEST(test_memset_basic) {
    char s21_buf[20] = "Hello, School 21!";
    char orig_buf[20] = "Hello, School 21!";
    
    // Заполняем первые 5 байт символом 'X'
    s21_memset(s21_buf, 'X', 5);
    memset(orig_buf, 'X', 5);
    
    // Сравниваем блоки памяти (все 20 байт, включая хвост)
    ck_assert_mem_eq(s21_buf, orig_buf, 20);
}
END_TEST

// Тест 2: Заполнение нулями (обнуление строки)
START_TEST(test_memset_zeros) {
    char s21_buf[10] = "123456789";
    char orig_buf[10] = "123456789";
    
    s21_memset(s21_buf, 0, 9);
    memset(orig_buf, 0, 9);
    
    ck_assert_mem_eq(s21_buf, orig_buf, 10);
}
END_TEST

// Тест 3: Крайний случай — передаем длину n = 0 (функция не должна ничего менять)
START_TEST(test_memset_zero_length) {
    char s21_buf[20] = "Don't touch";
    char orig_buf[20] = "Don't touch";
    
    s21_memset(s21_buf, 'A', 0);
    memset(orig_buf, 'A', 0);
    
    ck_assert_mem_eq(s21_buf, orig_buf, 11);
}
END_TEST

// Функция, которая собирает все тесты memset в один пакет (Suite)
Suite *s21_memset_suite(void) {
    Suite *s = suite_create("s21_memset_tests");
    TCase *tc = tcase_create("memset_tc");

    // Добавляем наши тесты в тест-кейс
    tcase_add_test(tc, test_memset_basic);
    tcase_add_test(tc, test_memset_zeros);
    tcase_add_test(tc, test_memset_zero_length);

    // Добавляем тест-кейс в общую корзину (Suite)
    suite_add_tcase(s, tc);
    return s;
}