#include "test_main.h"

START_TEST(test_strchr_basic)
{
    char *str = "Hello, School 21!";
    ck_assert_ptr_eq(s21_strchr(str, 'l'), strchr(str, 'l'));
}
END_TEST

START_TEST(test_strchr_basic2)
{
    char *str = "Hello, School 21!";
    ck_assert_ptr_eq(s21_strchr(str, 'z'), strchr(str, 'z'));
}
END_TEST

START_TEST(test_strchr_empty)
{
    char *str = "";
    ck_assert_ptr_eq(s21_strchr(str, 'l'), strchr(str, 'l'));
}
END_TEST

START_TEST(test_strchr_terminator)
{
    char *str = "Hello";
    ck_assert_ptr_eq(s21_strchr(str, '\0'), strchr(str, '\0'));
}
END_TEST

Suite *test_strchr_suite(void)
{
    Suite *s = suite_create("s21_strchr_suite");
    TCase *tc = tcase_create("strchr_core");

    tcase_add_test(tc, test_strchr_basic);
    tcase_add_test(tc, test_strchr_basic2);
    tcase_add_test(tc, test_strchr_empty);
    tcase_add_test(tc, test_strchr_terminator);

    suite_add_tcase(s, tc);

    return s;
}