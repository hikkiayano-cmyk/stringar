#include <check.h>
#include <string.h>
#include <stdlib.h>

// ЭТО САМОЕ ВАЖНОЕ: объявляем функцию здесь
char *s21_strpbrk(const char *str1, const char *str2);

START_TEST(test_s21_strpbrk_normal) {
    ck_assert_ptr_eq(s21_strpbrk("Hello, world!", "world"), strpbrk("Hello, world!", "world"));
} END_TEST

START_TEST(test_s21_strpbrk_not_found) {
    ck_assert_ptr_eq(s21_strpbrk("Hello, world!", "git"), strpbrk("Hello, world!", "git"));
} END_TEST

START_TEST(test_s21_strpbrk_empty_needle) {
    ck_assert_ptr_eq(s21_strpbrk("Hello, world!", ""), strpbrk("Hello, world!", ""));
} END_TEST

START_TEST(test_s21_strpbrk_empty_haystack) {
    ck_assert_ptr_eq(s21_strpbrk("", "world"), strpbrk("", "world"));
} END_TEST

START_TEST(test_s21_strpbrk_both_empty) {
    ck_assert_ptr_eq(s21_strpbrk("", ""), strpbrk("", ""));
} END_TEST

START_TEST(test_s21_strpbrk_needle_longer) {
    ck_assert_ptr_eq(s21_strpbrk("Hi", "Hello, world!"), strpbrk("Hi", "Hello, world!"));
} END_TEST

START_TEST(test_s21_strpbrk_multiple_matches) {
    ck_assert_ptr_eq(s21_strpbrk("aabaacaag", "ffg"), strpbrk("aabaacaag", "ffg"));
} END_TEST

Suite *suite_s21_strpbrk(void) {
    Suite *s = suite_create("Suite_s21_s21_strpbrk");
    TCase *tc = tcase_create("Core");
    tcase_add_test(tc, test_s21_strpbrk_normal);
    tcase_add_test(tc, test_s21_strpbrk_not_found);
    tcase_add_test(tc, test_s21_strpbrk_empty_needle);
    tcase_add_test(tc, test_s21_strpbrk_empty_haystack);
    tcase_add_test(tc, test_s21_strpbrk_both_empty);
    tcase_add_test(tc, test_s21_strpbrk_needle_longer);
    tcase_add_test(tc, test_s21_strpbrk_multiple_matches);
    suite_add_tcase(s, tc);
    return s;
}