#include "test_main.h"

// 1. Описываем сами тесты (Cases)
START_TEST(test_strlen_basic) {
    char *str = "Hello, School 21!";
    // Сравниваем результат нашей функции с оригинальной
    ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(test_strlen_empty) {
    char *str = "";
    ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

// 2. Упаковываем тесты в один Suite (набор)
Suite *test_strlen_suite(void) {
    Suite *s = suite_create("s21_strlen_suite");
    TCase *tc = tcase_create("strlen_core");

    // Добавляем тесты в чемодан (TCase)
    tcase_add_test(tc, test_strlen_basic);
    tcase_add_test(tc, test_strlen_empty);

    // Добавляем чемодан в общий набор (Suite)
    suite_add_tcase(s, tc);

    return s;
}