#include "test_main.h"

// Здесь мы проверяем %c, %d, двойной %% и обычный текст.
START_TEST(sprintf_basic_and_ints) {
  char str1[100] = {0};
  char str2[100] = {0};
  const char *format = "User: %c, ID: %d, Progress: %d%%";

  int res1 = sprintf(str1, format, 'A', 12345, 85);
  int res2 = s21_sprintf(str2, format, 'A', 12345, 85);

  ck_assert_str_eq(str1, str2);  // Сравниваем сами строки
  ck_assert_int_eq(res1, res2);  // Сравниваем возвращаемую длину
}
END_TEST

// Проверяем %f и %u (с большим числом, чтобы убедиться, что беззнаковость
// работает корректно).
START_TEST(sprintf_float_and_unsigned) {
  char str1[100] = {0};
  char str2[100] = {0};
  const char *format = "Pi: %f, MaxUInt: %u";

  int res1 = sprintf(str1, format, 3.141592, 4294967295U);
  int res2 = s21_sprintf(str2, format, 3.141592, 4294967295U);

  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(res1, res2);
}
END_TEST

// Проверяем %s и то самое зависание на одиночном знаке процента в конце, от
// которого мы защитили код.
START_TEST(sprintf_strings_and_edge_case) {
  char str1[100] = {0};
  char str2[100] = {0};
  // Одиночный % в конце строки
  const char *format = "Welcome to %s %";

  int res1 = sprintf(str1, format, "School 21");
  int res2 = s21_sprintf(str2, format, "School 21");

  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(sprintf_length_modifiers) {
  char str1[100] = {0};
  char str2[100] = {0};
  const char *format = "ld=%ld hu=%hu d=%d";

  int res1 = sprintf(str1, format, 12345678901L, 65000, -42);
  int res2 = s21_sprintf(str2, format, 12345678901L, 65000, -42);

  ck_assert_str_eq(str1, str2);
  ck_assert_int_eq(res1, res2);
}
END_TEST

static const char *make_null(void) { return S21_NULL; }

START_TEST(sprintf_cov_u_zero) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%u", 0U);
  int n2 = s21_sprintf(s2, "%u", 0U);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_u_preci) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%.5u", 42U);
  int n2 = s21_sprintf(s2, "%.5u", 42U);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_u_preci_zero) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%.0u", 0U);
  int n2 = s21_sprintf(s2, "%.0u", 0U);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_space_d) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "% d", 5);
  int n2 = s21_sprintf(s2, "% d", 5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_plus_d) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%+d", 5);
  int n2 = s21_sprintf(s2, "%+d", 5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_plus_f) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%+f", 5.5);
  int n2 = s21_sprintf(s2, "%+f", 5.5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_space_f) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "% f", 5.5);
  int n2 = s21_sprintf(s2, "% f", 5.5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_width_right) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%10d", 5);
  int n2 = s21_sprintf(s2, "%10d", 5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_width_left) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%-10d|", 5);
  int n2 = s21_sprintf(s2, "%-10d|", 5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_c_width) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%5c|%c|%-5c|", 'A', 'B', 'C');
  int n2 = s21_sprintf(s2, "%5c|%c|%-5c|", 'A', 'B', 'C');
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_s_align) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "|%20s|%-20s|", "hi", "ho");
  int n2 = s21_sprintf(s2, "|%20s|%-20s|", "hi", "ho");
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_s_preci) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "|%.3s|", "abcdef");
  int n2 = s21_sprintf(s2, "|%.3s|", "abcdef");
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_s_null) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "|%s|", make_null());
  int n2 = s21_sprintf(s2, "|%s|", make_null());
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_f_neg) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%f", -2.5);
  int n2 = s21_sprintf(s2, "%f", -2.5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_f_small_frac) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%f", 0.5);
  int n2 = s21_sprintf(s2, "%f", 0.5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_f_width) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%5f", 1.5);
  int n2 = s21_sprintf(s2, "%5f", 1.5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_f_preci) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%.2f", 1.5);
  int n2 = s21_sprintf(s2, "%.2f", 1.5);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_d_zero) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%d", 0);
  int n2 = s21_sprintf(s2, "%d", 0);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(sprintf_cov_d_preci) {
  char s1[120] = {0}, s2[120] = {0};
  int n1 = sprintf(s1, "%.5d", 42);
  int n2 = s21_sprintf(s2, "%.5d", 42);
  ck_assert_str_eq(s1, s2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

Suite *test_sprintf_suite(void) {
  Suite *s = suite_create("s21_sprintf_tests");
  TCase *tc = tcase_create("sprintf_cases");

  tcase_add_test(tc, sprintf_basic_and_ints);
  tcase_add_test(tc, sprintf_float_and_unsigned);
  tcase_add_test(tc, sprintf_strings_and_edge_case);
  tcase_add_test(tc, sprintf_length_modifiers);
  tcase_add_test(tc, sprintf_cov_u_zero);
  tcase_add_test(tc, sprintf_cov_u_preci);
  tcase_add_test(tc, sprintf_cov_u_preci_zero);
  tcase_add_test(tc, sprintf_cov_space_d);
  tcase_add_test(tc, sprintf_cov_plus_d);
  tcase_add_test(tc, sprintf_cov_plus_f);
  tcase_add_test(tc, sprintf_cov_space_f);
  tcase_add_test(tc, sprintf_cov_width_right);
  tcase_add_test(tc, sprintf_cov_width_left);
  tcase_add_test(tc, sprintf_cov_c_width);
  tcase_add_test(tc, sprintf_cov_s_align);
  tcase_add_test(tc, sprintf_cov_s_preci);
  tcase_add_test(tc, sprintf_cov_s_null);
  tcase_add_test(tc, sprintf_cov_f_neg);
  tcase_add_test(tc, sprintf_cov_f_small_frac);
  tcase_add_test(tc, sprintf_cov_f_width);
  tcase_add_test(tc, sprintf_cov_f_preci);
  tcase_add_test(tc, sprintf_cov_d_zero);
  tcase_add_test(tc, sprintf_cov_d_preci);

  suite_add_tcase(s, tc);
  return s;
}