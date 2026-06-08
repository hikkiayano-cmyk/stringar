#include "test_main.h"

START_TEST(test_strncmp_basic)
{
    char *str1 = "Hello, School 21!";
    char *str2 = "Hello, School 21!";
    ck_assert_int_eq(s21_strncmp(str1, str2, 20), strncmp(str1, str2, 20));
}
END_TEST

START_TEST(test_strncmp_mismatch)
{
    char *str1 = "Hello";
    char *str2 = "Aello";
    ck_assert_int_eq(s21_strncmp(str1, str2, 5), strncmp(str1, str2, 5));
}
END_TEST

START_TEST(test_strncmp_n_limit)
{
    char *str1 = "abcde";
    char *str2 = "abcfg";
    ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST

START_TEST(test_strncmp_empty)
{
    char *str1 = "";
    char *str2 = "";
    ck_assert_int_eq(s21_strncmp(str1, str2, 5), strncmp(str1, str2, 5));
}
END_TEST

START_TEST(test_strncmp_one_empty)
{
    char *str1 = "abc";
    char *str2 = "";
    ck_assert_int_eq(s21_strncmp(str1, str2, 3), strncmp(str1, str2, 3));
}
END_TEST

START_TEST(test_strncmp_n_zero)
{
    char *str1 = "abc";
    char *str2 = "def";
    ck_assert_int_eq(s21_strncmp(str1, str2, 0), strncmp(str1, str2, 0));
}
END_TEST

START_TEST(test_strncmp_terminator)
{
    char *str1 = "Hel\0lo";
    char *str2 = "Hel\0lo";
    ck_assert_int_eq(s21_strncmp(str1, str2, 10), strncmp(str1, str2, 10));
}
END_TEST

Suite *test_strncmp_suite(void)
{
    Suite *s = suite_create("s21_strncmp_suite");
    TCase *tc = tcase_create("strncmp_core");

    tcase_add_test(tc, test_strncmp_basic);
    tcase_add_test(tc, test_strncmp_mismatch);
    tcase_add_test(tc, test_strncmp_n_limit);
    tcase_add_test(tc, test_strncmp_empty);
    tcase_add_test(tc, test_strncmp_one_empty);
    tcase_add_test(tc, test_strncmp_n_zero);
    tcase_add_test(tc, test_strncmp_terminator);

    suite_add_tcase(s, tc);
    return s;
}