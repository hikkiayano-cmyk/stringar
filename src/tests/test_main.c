#include "test_main.h"

// Прототипы сьютов
Suite *suite_s21_strstr(void);
Suite *suite_s21_strcspn(void);
Suite *suite_s21_strpbrk(void);
Suite *test_memset_suite(void);
Suite *test_strlen_suite(void);
Suite *test_strchr_suite(void);
Suite *test_strrchr_suite(void);
Suite *test_strncpy_suite(void);
Suite *test_strncat_suite(void);
Suite *test_strncmp_suite(void);
Suite *test_memchr_suite(void);
Suite *test_memcpy_suite(void);
Suite *test_memcmp_suite(void);
Suite *test_strtok_suite(void);
Suite *test_strerror_suite(void);
Suite *test_sprintf_suite(void);
Suite *test_insert_suite(void);
Suite *test_to_lower_suite(void);
Suite *test_to_upper_suite(void);
Suite *test_trim_suite(void);

int main(void) {
  SRunner *sr = srunner_create(suite_s21_strstr());
  srunner_add_suite(sr, suite_s21_strcspn());
  srunner_add_suite(sr, suite_s21_strpbrk());
  srunner_add_suite(sr, test_memset_suite());
  srunner_add_suite(sr, test_strlen_suite());
  srunner_add_suite(sr, test_strchr_suite());
  srunner_add_suite(sr, test_strrchr_suite());
  srunner_add_suite(sr, test_strncpy_suite());
  srunner_add_suite(sr, test_strncat_suite());
  srunner_add_suite(sr, test_strncmp_suite());
  srunner_add_suite(sr, test_memchr_suite());
  srunner_add_suite(sr, test_memcpy_suite());
  srunner_add_suite(sr, test_memcmp_suite());
  srunner_add_suite(sr, test_strtok_suite());
  srunner_add_suite(sr, test_strerror_suite());
  srunner_add_suite(sr, test_sprintf_suite());
  srunner_add_suite(sr, test_insert_suite());
  srunner_add_suite(sr, test_to_lower_suite());
  srunner_add_suite(sr, test_to_upper_suite());
  srunner_add_suite(sr, test_trim_suite());

  srunner_run_all(sr, CK_VERBOSE);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}