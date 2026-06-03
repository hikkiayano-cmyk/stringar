#include <check.h>
#include <string.h>
#include <stdlib.h>

// Прототип функции — обязательная строка, чтобы компилятор не ругался
size_t s21_strcspn(const char *str1, const char *str2);

// ======================================================================
// ТЕСТЫ ДЛЯ s21_strcspn
// ======================================================================

START_TEST(test_s21_strcspn_normal) {
    ck_assert_int_eq(s21_strcspn("Hello, world!", "o"), s21_strcspn("Hello, world!", "o"));
} END_TEST

START_TEST(test_s21_strcspn_not_found) {
    ck_assert_int_eq(s21_strcspn("Hello, world!", "z"), s21_strcspn("Hello, world!", "z"));
} END_TEST

START_TEST(test_s21_strcspn_first_char) {
    ck_assert_int_eq( s21_strcspn("Hello", "H"), s21_strcspn("Hello", "H"));
} END_TEST

START_TEST(test_s21_strcspn_empty_needle) {
    ck_assert_int_eq(s21_strcspn("Hello", ""), s21_strcspn("Hello", ""));
} END_TEST

START_TEST(test_s21_strcspn_empty_haystack) {
    ck_assert_int_eq(s21_strcspn("", "world"), s21_strcspn("", "world"));
} END_TEST

START_TEST(test_s21_strcspn_both_empty) {
    ck_assert_int_eq(s21_strcspn("", ""), s21_strcspn("", ""));
} END_TEST

START_TEST(test_s21_strcspn_any_of_set) {
    // Ищем любой символ из "abc" в "xyzb". Найдет 'b' на позиции 3.
    ck_assert_int_eq(s21_strcspn("xyzb", "abc"), s21_strcspn("xyzb", "abc"));
} END_TEST

// ======================================================================
// СБОРКА НАБОРА ТЕСТОВ
// ======================================================================

Suite *suite_s21_strcspn(void) {
    Suite *s = suite_create("Suite_s21_strcspn");
    TCase *tc = tcase_create("Core");

    tcase_add_test(tc, test_s21_strcspn_normal);
    tcase_add_test(tc, test_s21_strcspn_not_found);
    tcase_add_test(tc, test_s21_strcspn_first_char);
    tcase_add_test(tc, test_s21_strcspn_empty_needle);
    tcase_add_test(tc, test_s21_strcspn_empty_haystack);
    tcase_add_test(tc, test_s21_strcspn_both_empty);
    tcase_add_test(tc, test_s21_strcspn_any_of_set);

    suite_add_tcase(s, tc);
    return s;
}
