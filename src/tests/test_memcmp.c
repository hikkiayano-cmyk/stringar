#include "test_main.h"

// 💡 Вспомогательная функция для приведения знака.
// Возвращает: 1 если x > 0, -1 если x < 0, и 0 если x == 0.
static int sign(int x) {
    return (x > 0) - (x < 0);
}


// Тест 1: Блоки памяти абсолютно одинаковы
START_TEST(test_memcmp_equal) {
    char str1[] = "School 21";
    char str2[] = "School 21";
    s21_size n = 9;

    int res_s21 = s21_memcmp(str1, str2, n);
    int res_orig = memcmp(str1, str2, n);

    ck_assert_int_eq(sign(res_s21), sign(res_orig));
}
END_TEST

// Тест 2: Первый блок больше второго (различие в середине строки)
START_TEST(test_memcmp_greater) {
    char str1[] = "School Z1"; // 'Z' (90 по ASCII)
    char str2[] = "School 21"; // '2' (50 по ASCII)
    s21_size n = 9;

    int res_s21 = s21_memcmp(str1, str2, n);
    int res_orig = memcmp(str1, str2, n);

    ck_assert_int_eq(sign(res_s21), sign(res_orig));
}
END_TEST

// Тест 3: Первый блок меньше второго (различие в самом последнем байте)
START_TEST(test_memcmp_less) {
    char str1[] = "School 20"; // '0'
    char str2[] = "School 21"; // '1'
    s21_size n = 9;

    int res_s21 = s21_memcmp(str1, str2, n);
    int res_orig = memcmp(str1, str2, n);

    ck_assert_int_eq(sign(res_s21), sign(res_orig));
}
END_TEST

// Тест 4: Различие в строках есть, но оно находится ЗА пределами n
// (Функция должна вернуть 0, так как до границы n строки равны)
START_TEST(test_memcmp_diff_beyond_n) {
    char str1[] = "School 21 - Best";
    char str2[] = "School 21 - Work"; // Различие в слове Work
    s21_size n = 9; // Ограничиваем проверку первыми 9 байтами ("School 21")

    int res_s21 = s21_memcmp(str1, str2, n);
    int res_orig = memcmp(str1, str2, n);

    ck_assert_int_eq(sign(res_s21), sign(res_orig));
}
END_TEST

// Тест 5: Проверка на нулевую длину n = 0
// Любые блоки памяти при n = 0 считаются равными (результат 0)
START_TEST(test_memcmp_zero_bytes) {
    char str1[] = "Apple";
    char str2[] = "Banana";
    s21_size n = 0;

    int res_s21 = s21_memcmp(str1, str2, n);
    int res_orig = memcmp(str1, str2, n);

    ck_assert_int_eq(sign(res_s21), sign(res_orig));
}
END_TEST


Suite *test_memcmp_suite(void) {
    Suite *s = suite_create("s21_memcmp_tests");
    TCase *tc = tcase_create("memcmp_cases");

    tcase_add_test(tc, test_memcmp_equal);
    tcase_add_test(tc, test_memcmp_greater);
    tcase_add_test(tc, test_memcmp_less);
    tcase_add_test(tc, test_memcmp_diff_beyond_n);
    tcase_add_test(tc, test_memcmp_zero_bytes);

    suite_add_tcase(s, tc);
    return s;
}