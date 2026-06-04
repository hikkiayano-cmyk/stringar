#include "test_main.h"

START_TEST(test_strrchr_basic)
{
    char *str = "Hello, School 21!";
    ck_assert_ptr_eq(s21_strrchr(str, 'o'), strrchr(str, 'o'));
}
END_TEST

START_TEST(test_strrchr_empty)
{
    char *str = "";
    ck_assert_ptr_eq(s21_strrchr(str, 'S'), strrchr(str, 'S'));
}
END_TEST

Suite *test_strrchr_suite(void)
{
    Suite *s = suite_create("s21_strrchr_suite");
    TCase *tc = tcase_create("strrchr_core");

    tcase_add_test(tc, test_strrchr_basic);
    tcase_add_test(tc, test_strrchr_empty);

    suite_add_tcase(s, tc);

    return s;
}
