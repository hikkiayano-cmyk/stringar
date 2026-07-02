#include "test_main.h"

START_TEST(test_insert_basic)
{
    char *res1;
    const char *src = "Hello,";
    const char *str = "School21!";
    res1 = s21_insert(src, str, 6);
    ck_assert_str_eq(res1, "Hello,School21!");
    free(res1);
}
END_TEST

START_TEST(test_insert_begin)
{
    char *res1;
    const char *src = "Hello!";
    const char *str = "School21,";
    res1 = s21_insert(src, str, 0);
    ck_assert_str_eq(res1, "School21,Hello!");
    free(res1);
}
END_TEST

START_TEST(test_insert_empty_str)
{
    char *res1;
    const char *src = "Hello,";
    const char *str = "";
    res1 = s21_insert(src, str, 6);
    ck_assert_str_eq(res1, "Hello,");
    free(res1);
}
END_TEST

START_TEST(test_insert_empty_src)
{
    char *res1;
    const char *src = "";
    const char *str = "Result";
    res1 = s21_insert(src, str, 0);
    ck_assert_str_eq(res1, "Result");
    free(res1);
}
END_TEST

START_TEST(test_insert_empty_res)
{
    char *res1;
    const char *src = "";
    const char *str = "";
    res1 = s21_insert(src, str, 0);
    ck_assert_str_eq(res1, "");
    free(res1);
}
END_TEST

START_TEST(test_insert_error)
{
    char *res1;
    const char *src = NULL;
    const char *str = "Result";
    res1 = s21_insert(src, str, 1);
    ck_assert_ptr_eq(res1, NULL);
    free(res1);
}
END_TEST

START_TEST(test_insert_error2)
{
    char *res1;
    const char *src = "My";
    const char *str = "Result";
    res1 = s21_insert(src, str, 5);
    ck_assert_ptr_eq(res1, NULL);
    free(res1);
}
END_TEST

Suite *test_insert_suite(void)
{
    Suite *s = suite_create("s21_insert_suite");
    TCase *tc = tcase_create("insert_core");

    tcase_add_test(tc, test_insert_basic);
    tcase_add_test(tc, test_insert_begin);
    tcase_add_test(tc, test_insert_error);
    tcase_add_test(tc, test_insert_error2);
    tcase_add_test(tc, test_insert_empty_src);
    tcase_add_test(tc, test_insert_empty_res);
    tcase_add_test(tc, test_insert_empty_str);

    suite_add_tcase(s, tc);
    return s;
}