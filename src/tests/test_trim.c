#include "test_main.h"

START_TEST(test_trim_basic)
{
    char *res1;
    const char *src = "mOSchool21!Mm";
    const char *trim_chars = "MmO";
    res1 = s21_trim(src, trim_chars);
    ck_assert_str_eq(res1, "School21!");
    free(res1);
}
END_TEST

START_TEST(test_trim_empty_chars)
{
    char *res1;
    const char *src = "Hello";
    const char *trim_chars = "";
    res1 = s21_trim(src, trim_chars);
    ck_assert_str_eq(res1, "Hello");
    free(res1);
}
END_TEST

START_TEST(test_trim_empty_src)
{
    char *res1;
    const char *src = "";
    const char *trim_chars = "NnPp";
    res1 = s21_trim(src, trim_chars);
    ck_assert_str_eq(res1, "");
    free(res1);
}
END_TEST

START_TEST(test_trim_empty_res)
{
    char *res1;
    const char *src = "KKkkokOk";
    const char *trim_chars = "KkOo";
    res1 = s21_trim(src, trim_chars);
    ck_assert_str_eq(res1, "");
    free(res1);
}
END_TEST

START_TEST(test_trim_error)
{
    char *res1;
    const char *src = NULL;
    const char *trim_chars = "KkOo";
    res1 = s21_trim(src, trim_chars);
    ck_assert_ptr_eq(res1, NULL);
    free(res1);
}
END_TEST

Suite *test_trim_suite(void)
{
    Suite *s = suite_create("s21_trim_suite");
    TCase *tc = tcase_create("trim_core");

    tcase_add_test(tc, test_trim_basic);
    tcase_add_test(tc, test_trim_error);
    tcase_add_test(tc, test_trim_empty_src);
    tcase_add_test(tc, test_trim_empty_res);
    tcase_add_test(tc, test_trim_empty_chars);

    suite_add_tcase(s, tc);
    return s;
}