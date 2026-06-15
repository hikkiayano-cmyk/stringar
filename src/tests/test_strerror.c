#include "test_main.h"

char *s21_strerror(int errnum);
// Тест 1: Проверяем базовые стандартные ошибки по отдельности
START_TEST(test_s21_strerror_basic) {
    ck_assert_str_eq(s21_strerror(0), strerror(0)); // Success
    ck_assert_str_eq(s21_strerror(1), strerror(1)); // Operation not permitted
    ck_assert_str_eq(s21_strerror(2), strerror(2)); // No such file or directory
}
END_TEST

// Тест 2: Проверяем неизвестные системе коды (границы массива)
START_TEST(test_s21_strerror_unknown) {
    ck_assert_str_eq(s21_strerror(-1), strerror(-1));
    ck_assert_str_eq(s21_strerror(150), strerror(150));
    ck_assert_str_eq(s21_strerror(9999), strerror(9999));
}
END_TEST

// Тест 3: Пробегаем циклом по большому числу кодов для надежности
START_TEST(test_s21_strerror_loop) {
    for (int i = 0; i < 110; i++) {
        ck_assert_str_eq(s21_strerror(i), strerror(i));
    }
}
END_TEST

// Функция сборки всех тестов strerror в один пакет (Suite)
Suite *test_strerror_suite(void) {
    Suite *s = suite_create("Suite_s21_strerror");
    TCase *tc = tcase_create("Core");

    // Добавляем наши тесты в кейс
    tcase_add_test(tc, test_s21_strerror_basic);
    tcase_add_test(tc, test_s21_strerror_unknown);
    tcase_add_test(tc, test_s21_strerror_loop);

    suite_add_tcase(s, tc);
    return s;
}