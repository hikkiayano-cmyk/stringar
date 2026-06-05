#include "test_main.h"

START_TEST(test_strrchr_basic)
{
    char *str = "Hello, School 21!";
    ck_assert_ptr_eq(s21_strrchr(str, 'o'), strrchr(str, 'o'));
}
END_TEST

START_TEST(test_strrchr_basic2)
{
    char *str = "Hello, School 21!";
    ck_assert_ptr_eq(s21_strrchr(str, 'z'), strrchr(str, 'z'));
}
END_TEST

START_TEST(test_strrchr_empty)
{
    char *str = "";
    ck_assert_ptr_eq(s21_strrchr(str, 'l'), strrchr(str, 'l'));
}
END_TEST

START_TEST(test_strrchr_terminator)
{
    char *str = "Hello";
    ck_assert_ptr_eq(s21_strrchr(str, '\0'), strrchr(str, '\0'));
}
END_TEST

Suite *test_strrchr_suite(void)
{
    Suite *s = suite_create("s21_strrchr_suite");
    TCase *tc = tcase_create("strrchr_core");

    tcase_add_test(tc, test_strrchr_basic);
    tcase_add_test(tc, test_strrchr_basic2);
    tcase_add_test(tc, test_strrchr_empty);
    tcase_add_test(tc, test_strrchr_terminator);

    suite_add_tcase(s, tc);

    return s;
}