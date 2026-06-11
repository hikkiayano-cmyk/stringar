#include "test_main.h"

#define S21_NULL ((void *)0)
typedef unsigned long s21_size;

char *s21_strstr(const char *str1, const char *str2);
size_t s21_strcspn(const char *str1, const char *str2);
char *s21_strpbrk(const char *str1, const char *str2);
void *s21_memset(void *str, int c, s21_size n);
s21_size s21_strlen(const char *str);
char *s21_strtok(char *str, const char *delim);
char *s21_strerror(int errnum);


// Прототипы сьютов
Suite *suite_s21_strstr(void);
Suite *suite_s21_strcspn(void);
Suite *suite_s21_strpbrk(void);
Suite *s21_memset_suite(void);
Suite *test_strlen_suite(void);
Suite *test_strchr_suite(void);
Suite *test_strrchr_suite(void);
Suite *test_strncpy_suite(void);
Suite *test_strncat_suite(void);
Suite *test_strncmp_suite(void);
Suite *test_strtok_suite(void);
Suite *test_strerror_suite(void);



int main(void)
{

    SRunner *sr = srunner_create(suite_s21_strstr());
    srunner_add_suite(sr, suite_s21_strcspn());
    srunner_add_suite(sr, suite_s21_strpbrk());
    srunner_add_suite(sr, s21_memset_suite());
    srunner_add_suite(sr, test_strlen_suite());
    srunner_add_suite(sr, test_strchr_suite());
    srunner_add_suite(sr, test_strrchr_suite());
    srunner_add_suite(sr, test_strncpy_suite());
    srunner_add_suite(sr, test_strncat_suite());
    srunner_add_suite(sr, test_strncmp_suite());
    srunner_add_suite(sr, test_strtok_suite());
    srunner_add_suite(sr, test_strerror_suite());



    srunner_run_all(sr, CK_VERBOSE);
    int failed = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}