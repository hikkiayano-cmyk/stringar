#include "test_main.h"


// Тест 1: Базовое копирование обычной строки
START_TEST(test_memcpy_basic) {
    char src[] = "Hello, School 21!";
    char dest_orig[30] = {0};
    char dest_s21[30] = {0};
    s21_size n = strlen(src);

    // Просто запускаем функции без сохранения ненужных переменных
    memcpy(dest_orig, src, n);
    s21_memcpy(dest_s21, src, n);

    // Проверяем, что скопированные данные абсолютно одинаковы
    ck_assert_mem_eq(dest_s21, dest_orig, n);
}
END_TEST

// Тест 2: Копирование 0 байт (Буфер назначения должен остаться нетронутым)
START_TEST(test_memcpy_zero_bytes) {
    char src[] = "Danger Zone";
    char dest_orig[20] = "Untouched";
    char dest_s21[20] = "Untouched";
    s21_size n = 0;

    memcpy(dest_orig, src, n);
    s21_memcpy(dest_s21, src, n);

    // Строки не должны измениться
    ck_assert_mem_eq(dest_s21, dest_orig, 20);
}
END_TEST

// Тест 3: Главная фишка memcpy — копирование строки с '\0' внутри
START_TEST(test_memcpy_with_null_byte) {
    char src[] = "Look\0at\0this"; // Строка со скрытыми нулями, длина 12 байт с учетом конца
    char dest_orig[20] = {0};
    char dest_s21[20] = {0};
    s21_size n = 12;

    memcpy(dest_orig, src, n);
    s21_memcpy(dest_s21, src, n);

    // Робот проверит все 12 байт, обычный strcpy тут бы сломался на первом \0
    ck_assert_mem_eq(dest_s21, dest_orig, n);
}
END_TEST

// Тест 4: Жесткая проверка возвращаемого значения (Ловушка линкера)
START_TEST(test_memcpy_return_pointer) {
    char src[] = "Check return";
    char dest_s21[20] = {0};
    s21_size n = 5;

    void *expected_ptr = dest_s21;
    void *actual_ptr = s21_memcpy(dest_s21, src, n);

    // Функция ОБЯЗАНА вернуть указатель на начало dest, а не на место, где остановился цикл
    ck_assert_ptr_eq(actual_ptr, expected_ptr);
}
END_TEST

// Тест 5: Копирование не символов, а числового массива (чистая память)
START_TEST(test_memcpy_int_array) {
    int src[] = {10, 20, 30, 40, 50};
    int dest_orig[5] = {0};
    int dest_s21[5] = {0};
    s21_size n = sizeof(int) * 5; // Копируем 20 байт данных

    memcpy(dest_orig, src, n);
    s21_memcpy(dest_s21, src, n);

    ck_assert_mem_eq(dest_s21, dest_orig, n);
}
END_TEST


Suite *test_memcpy_suite(void) {
    Suite *s = suite_create("s21_memcpy_tests");
    TCase *tc = tcase_create("memcpy_cases");

    tcase_add_test(tc, test_memcpy_basic);
    tcase_add_test(tc, test_memcpy_zero_bytes);
    tcase_add_test(tc, test_memcpy_with_null_byte);
    tcase_add_test(tc, test_memcpy_return_pointer);
    tcase_add_test(tc, test_memcpy_int_array);

    suite_add_tcase(s, tc);
    return s;
}