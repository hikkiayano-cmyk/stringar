#include "test_main.h"


// Тест 1: Базовое заполнение буфера обычным символом
START_TEST(test_memset_basic) {
    char buf_orig[20] = "Hello School 21";
    char buf_s21[20] = "Hello School 21";
    int c = 'X';
    s21_size n = 5;

    memset(buf_orig, c, n);
    s21_memset(buf_s21, c, n);

    ck_assert_mem_eq(buf_s21, buf_orig, 20);
}
END_TEST

// Тест 2: Заполнение нуля байт (n = 0). Буфер должен остаться нетронутым
START_TEST(test_memset_zero_bytes) {
    char buf_orig[20] = "Do not touch";
    char buf_s21[20] = "Do not touch";
    int c = 'G';
    s21_size n = 0;

    memset(buf_orig, c, n);
    s21_memset(buf_s21, c, n);

    ck_assert_mem_eq(buf_s21, buf_orig, 20);
}
END_TEST

// Тест 3: Заполнение памяти нулями ('\0') — самый частый кейс использования memset
START_TEST(test_memset_to_null) {
    char buf_orig[10] = "Reset me";
    char buf_s21[10] = "Reset me";
    int c = '\0';
    s21_size n = 8;

    memset(buf_orig, c, n);
    s21_memset(buf_s21, c, n);

    ck_assert_mem_eq(buf_s21, buf_orig, 10);
}
END_TEST

// Тест 4: Проверка возвращаемого значения. Функция должна вернуть исходный адрес начала буфера
START_TEST(test_memset_return_pointer) {
    char buf_s21[20] = "Pointer check";
    int c = 'A';
    s21_size n = 10;

    void *expected_ptr = buf_s21;
    void *actual_ptr = s21_memset(buf_s21, c, n);

    ck_assert_ptr_eq(actual_ptr, expected_ptr);
}
END_TEST

// Тест 5: Ловушка с типом данных. В memset передается int c, но он должен 
// принудительно обрезаться до unsigned char. Передаем 257 (в байтовом виде это 1)
START_TEST(test_memset_int_overflow) {
    char buf_orig[10] = "Overflow";
    char buf_s21[10] = "Overflow";
    int c = 257; 
    s21_size n = 4;

    memset(buf_orig, c, n);
    s21_memset(buf_s21, c, n);

    ck_assert_mem_eq(buf_s21, buf_orig, 10);
}
END_TEST


Suite *test_memset_suite(void) {
    Suite *s = suite_create("s21_memset_tests");
    TCase *tc = tcase_create("memset_cases");

    tcase_add_test(tc, test_memset_basic);
    tcase_add_test(tc, test_memset_zero_bytes);
    tcase_add_test(tc, test_memset_to_null);
    tcase_add_test(tc, test_memset_return_pointer);
    tcase_add_test(tc, test_memset_int_overflow);

    suite_add_tcase(s, tc);
    return s;
}