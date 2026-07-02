#include "test_main.h"

START_TEST(test_to_lower_basic)
{
    char *res1;
    const char *str = "ScHool21!";
    res1 = s21_to_lower(str);
    ck_assert_str_eq(res1, "school21!");
    free(res1);
}
END_TEST

START_TEST(test_to_lower_basic2)
{
    char *res1;
    const char *str = "HELLO";
    res1 = s21_to_lower(str);
    ck_assert_str_eq(res1, "hello");
    free(res1);
}
END_TEST

START_TEST(test_to_lower_empty_str)
{
    char *res1;
    const char *str = "";
    res1 = s21_to_lower(str);
    ck_assert_str_eq(res1, "");
    free(res1);
}
END_TEST

START_TEST(test_to_lower_error)
{
    char *res1;
    const char *str = NULL;
    res1 = s21_to_lower(str);
    ck_assert_ptr_eq(res1, NULL);
    free(res1);
}
END_TEST

Suite *test_to_lower_suite(void)
{
    Suite *s = suite_create("s21_to_lower_suite");
    TCase *tc = tcase_create("to_lower_core");

    tcase_add_test(tc, test_to_lower_basic);
    tcase_add_test(tc, test_to_lower_error);
    tcase_add_test(tc, test_to_lower_basic2);
    tcase_add_test(tc, test_to_lower_empty_str);

    suite_add_tcase(s, tc);
    return s;
}