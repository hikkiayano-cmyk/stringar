#include "test_main.h"

START_TEST(test_to_upper_basic)
{
    char *res1;
    const char *str = "ScHool21!";
    res1 = s21_to_upper(str);
    ck_assert_str_eq(res1, "SCHOOL21!");
    free(res1);
}
END_TEST

START_TEST(test_to_upper_basic2)
{
    char *res1;
    const char *str = "hello";
    res1 = s21_to_upper(str);
    ck_assert_str_eq(res1, "HELLO");
    free(res1);
}
END_TEST

START_TEST(test_to_upper_empty_str)
{
    char *res1;
    const char *str = "";
    res1 = s21_to_upper(str);
    ck_assert_str_eq(res1, "");
    free(res1);
}
END_TEST

START_TEST(test_to_upper_error)
{
    char *res1;
    const char *str = NULL;
    res1 = s21_to_upper(str);
    ck_assert_ptr_eq(res1, NULL);
    free(res1);
}
END_TEST

Suite *test_to_upper_suite(void)
{
    Suite *s = suite_create("s21_to_upper_suite");
    TCase *tc = tcase_create("to_upper_core");

    tcase_add_test(tc, test_to_upper_basic);
    tcase_add_test(tc, test_to_upper_error);
    tcase_add_test(tc, test_to_upper_basic2);
    tcase_add_test(tc, test_to_upper_empty_str);

    suite_add_tcase(s, tc);
    return s;
}