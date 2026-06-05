#include "test_main.h"

START_TEST(test_strncpy_less) // если n < длины исходной строки
{
    char *str = "Hello, School 21!";
    char dest1[50] = {0};
    char dest2[50] = {0};
    ck_assert_ptr_eq(s21_strncpy(dest1, str, 5), dest1); // сравниваем возвраащет ли функция верный указатель
    strncpy(dest2, str, 5);
    for (s21_size i = 0; i < 5; i++)
    {
        ck_assert_int_eq(dest1[i], dest2[i]); //  сравниваем посимвольно строки
    }
}
END_TEST

START_TEST(test_strncpy_more) // если n > длины исходной строки
{
    char *str = "Hello, School 21!";
    char dest1[50] = {0};
    char dest2[50] = {0};
    ck_assert_ptr_eq(s21_strncpy(dest1, str, 22), dest1); // сравниваем возвраащет ли функция верный указатель
    strncpy(dest2, str, 22);
    for (s21_size i = 0; i < 22; i++)
    {
        ck_assert_int_eq(dest1[i], dest2[i]); //  сравниваем посимвольно строки
    }
}

END_TEST

START_TEST(test_strncpy_equals) // если n = длине строки исходной
{
    char *str = "Hello!";
    char dest1[50] = {0};
    char dest2[50] = {0};
    ck_assert_ptr_eq(s21_strncpy(dest1, str, 6), dest1); // сравниваем возвраащет ли функция верный указатель
    strncpy(dest2, str, 6);
    for (s21_size i = 0; i < 6; i++)
    {
        ck_assert_int_eq(dest1[i], dest2[i]); //  сравниваем посимвольно строки
    }
}
END_TEST

Suite *test_strncpy_suite(void)
{
    Suite *s = suite_create("s21_strncpy_suite");
    TCase *tc = tcase_create("strncpy_core");

    tcase_add_test(tc, test_strncpy_less);
    tcase_add_test(tc, test_strncpy_more);
    tcase_add_test(tc, test_strncpy_equals);

    suite_add_tcase(s, tc);

    return s;
}