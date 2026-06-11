#include "test_main.h"

// Объявляем твою функцию
char *s21_strtok(char *str, const char *delim);

START_TEST(test_s21_strtok_normal) {
    char s1[] = "Hello, world!";
    char s2[] = "Hello, world!";
    char *delim = ",";
    // Сравниваем строки, а не адреса указателей!
    ck_assert_str_eq(s21_strtok(s1, delim), strtok(s2, delim));
} END_TEST

START_TEST(test_s21_strtok_not_found) {
    char s1[] = "Hello, world!";
    char s2[] = "Hello, world!";
    ck_assert_str_eq(s21_strtok(s1, "planet"), strtok(s2, "planet"));
} END_TEST

START_TEST(test_s21_strtok_empty_delim) {
    char s1[] = "Hello, world!";
    char s2[] = "Hello, world!";
    ck_assert_str_eq(s21_strtok(s1, ""), strtok(s2, ""));
} END_TEST

START_TEST(test_s21_strtok_empty_string) {
    char s1[] = "";
    char s2[] = "";
    ck_assert_ptr_null(s21_strtok(s1, "world"));
    ck_assert_ptr_null(strtok(s2, "world"));
} END_TEST

START_TEST(test_s21_strtok_only_delims) {
    char s1[] = "####";
    char s2[] = "####";
    ck_assert_ptr_null(s21_strtok(s1, "#"));
    ck_assert_ptr_null(strtok(s2, "#"));
} END_TEST

// САМЫЙ ВАЖНЫЙ ТЕСТ: проверяем последовательные вызовы с NULL
START_TEST(test_s21_strtok_multiple_loops) {
    char s1[] = "  A   B    C  ";
    char s2[] = "  A   B    C  ";
    char *delim = " ";
    
    char *t1 = s21_strtok(s1, delim);
    char *t2 = strtok(s2, delim);
    
    while (t1 != S21_NULL && t2 != S21_NULL) {
        ck_assert_str_eq(t1, t2);
        t1 = s21_strtok(S21_NULL, delim); 
        t2 = strtok(S21_NULL, delim);
    }
    ck_assert_ptr_null(t1);
    ck_assert_ptr_null(t2);
} END_TEST
// Стало (ровно то, что ищет твой main):
Suite *test_strtok_suite(void) {
    Suite *s = suite_create("Suite_s21_strtok");
    TCase *tc = tcase_create("Core");
    
    tcase_add_test(tc, test_s21_strtok_normal);
    tcase_add_test(tc, test_s21_strtok_not_found);
    tcase_add_test(tc, test_s21_strtok_empty_delim);
    tcase_add_test(tc, test_s21_strtok_empty_string);
    tcase_add_test(tc, test_s21_strtok_only_delims);
    tcase_add_test(tc, test_s21_strtok_multiple_loops);
    
    suite_add_tcase(s, tc);
    return s;
}