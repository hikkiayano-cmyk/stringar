#include "test_main.h"


START_TEST(test_s21_strcspn_normal) {
    ck_assert_int_eq(s21_strcspn("Hello, world!", "o"), strcspn("Hello, world!", "o"));
} END_TEST

START_TEST(test_s21_strcspn_not_found) {
    ck_assert_int_eq(s21_strcspn("Hello, world!", "z"), strcspn("Hello, world!", "z"));
} END_TEST

START_TEST(test_s21_strcspn_first_char) {
    ck_assert_int_eq( s21_strcspn("Hello", "H"), strcspn("Hello", "H"));
} END_TEST

START_TEST(test_s21_strcspn_empty_needle) {
    ck_assert_int_eq(s21_strcspn("Hello", ""), strcspn("Hello", ""));
} END_TEST

START_TEST(test_s21_strcspn_empty_haystack) {
    ck_assert_int_eq(s21_strcspn("", "world"), strcspn("", "world"));
} END_TEST

START_TEST(test_s21_strcspn_both_empty) {
    ck_assert_int_eq(s21_strcspn("", ""), strcspn("", ""));
} END_TEST

START_TEST(test_s21_strcspn_any_of_set) {
    // Ищем любой символ из "abc" в "xyzb". Найдет 'b' на позиции 3.
    ck_assert_int_eq(s21_strcspn("xyzb", "abc"), strcspn("xyzb", "abc"));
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
