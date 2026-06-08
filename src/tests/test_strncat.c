#include "test_main.h"

START_TEST(test_strncat_basic)
{
    char dest1[50] = "Hello, ";
    char dest2[50] = "Hello, ";
    char *src = "School 21!";
    ck_assert_ptr_eq(s21_strncat(dest1, src, 7), dest1);
    strncat(dest2, src, 7);
    ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_full)
{
    char dest1[50] = "Hello, ";
    char dest2[50] = "Hello, ";
    char *src = "School 21!";
    ck_assert_ptr_eq(s21_strncat(dest1, src, 11), dest1);
    strncat(dest2, src, 11);
    ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_empty_src)
{
    char dest1[50] = "Hello";
    char dest2[50] = "Hello";
    char *src = "";
    ck_assert_ptr_eq(s21_strncat(dest1, src, 5), dest1);
    strncat(dest2, src, 5);
    ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_empty_dest)
{
    char dest1[50] = "";
    char dest2[50] = "";
    char *src = "School";
    ck_assert_ptr_eq(s21_strncat(dest1, src, 3), dest1);
    strncat(dest2, src, 3);
    ck_assert_str_eq(dest1, dest2);
}
END_TEST

Suite *test_strncat_suite(void)
{
    Suite *s = suite_create("s21_strncat_suite");
    TCase *tc = tcase_create("strncat_core");

    tcase_add_test(tc, test_strncat_basic);
    tcase_add_test(tc, test_strncat_full);
    tcase_add_test(tc, test_strncat_empty_src);
    tcase_add_test(tc, test_strncat_empty_dest);

    suite_add_tcase(s, tc);
    return s;
}