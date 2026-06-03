#include <check.h>
#include <stdlib.h>

char *s21_strstr(const char *str1, const char *str2);
size_t s21_strcspn(const char *str1, const char *str2);
char *s21_strpbrk(const char *str1, const char *str2);
// Прототипы сьютов
Suite *suite_s21_strstr(void);
Suite *suite_s21_strcspn(void);
Suite *suite_s21_strpbrk(void);

int main(void) {
    SRunner *sr = srunner_create(suite_s21_strstr());
    srunner_add_suite(sr, suite_s21_strcspn());
    srunner_add_suite(sr, suite_s21_strpbrk()); 

    srunner_run_all(sr, CK_VERBOSE);
    int failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}