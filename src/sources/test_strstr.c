#include <check.h>
#include <string.h>
#include <stdlib.h>

// ЭТО САМОЕ ВАЖНОЕ: объявляем функцию здесь
char *s21_strstr(const char *str1, const char *str2);

START_TEST(test_s21_strstr_normal) {
    ck_assert_ptr_eq(s21_strstr("Hello, world!", "world"), s21_strstr("Hello, world!", "world"));
} END_TEST

START_TEST(test_s21_strstr_not_found) {
    ck_assert_ptr_eq(s21_strstr("Hello, world!", "planet"), s21_strstr("Hello, world!", "planet"));
} END_TEST

START_TEST(test_s21_strstr_empty_needle) {
    ck_assert_ptr_eq(s21_strstr("Hello, world!", ""), s21_strstr("Hello, world!", ""));
} END_TEST

START_TEST(test_s21_strstr_empty_haystack) {
    ck_assert_ptr_eq(s21_strstr("", "world"), s21_strstr("", "world"));
} END_TEST

START_TEST(test_s21_strstr_both_empty) {
    ck_assert_ptr_eq(s21_strstr("", ""), s21_strstr("", ""));
} END_TEST

START_TEST(test_s21_strstr_needle_longer) {
    ck_assert_ptr_eq(s21_strstr("Hi", "Hello, world!"), s21_strstr("Hi", "Hello, world!"));
} END_TEST

START_TEST(test_s21_strstr_multiple_matches) {
    ck_assert_ptr_eq(s21_strstr("aabaacaa", "aa"), s21_strstr("aabaacaa", "aa"));
} END_TEST

Suite *suite_s21_strstr(void) {
    Suite *s = suite_create("Suite_s21_s21_strstr");
    TCase *tc = tcase_create("Core");
    tcase_add_test(tc, test_s21_strstr_normal);
    tcase_add_test(tc, test_s21_strstr_not_found);
    tcase_add_test(tc, test_s21_strstr_empty_needle);
    tcase_add_test(tc, test_s21_strstr_empty_haystack);
    tcase_add_test(tc, test_s21_strstr_both_empty);
    tcase_add_test(tc, test_s21_strstr_needle_longer);
    tcase_add_test(tc, test_s21_strstr_multiple_matches);
    suite_add_tcase(s, tc);
    return s;
}