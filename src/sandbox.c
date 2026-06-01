#include <stdio.h>
#include <string.h> // Подключаем ОРИГИНАЛЬНЫЙ стринг

int main() {
    printf("=== ТЕСТИРУЕМ ОРИГИНАЛЬНЫЕ ФУНКЦИИ ===\n\n");

    // 1. Тест strlen
    char *str_empty = "";
    char *str_normal = "School 21";
    printf("1. STRLEN:\n");
    printf("   Длина пустой: %lu\n", strlen(str_empty));
    printf("   Длина нормальной: %lu\n\n", strlen(str_normal));

    // 2. Тест strchr (ищет символ в строке)
    printf("2. STRCHR:\n");
    char *search_str = "Hello World";
    char *res_match = strchr(search_str, 'W');
    char *res_no_match = strchr(search_str, 'z');
    
    // Оригинальная функция возвращает указатель на место, где нашла символ.
    // Если мы распечатаем этот указатель как строку (%s), увидим остаток строки.
    printf("   Ищем 'W': %s\n", res_match); // Выведет "World"
    printf("   Ищем 'z' (если не нашла): %p\n\n", (void*)res_no_match); // Выведет 0x0 (NULL)

    // 3. Тест memchr (ищет байт в блоке памяти)
    printf("3. MEMCHR:\n");
    int numbers[] = {10, 20, 30, 40, 50};
    // Ищем байт со значением 30 в массиве интов
    void *found_byte = memchr(numbers, 30, sizeof(numbers));
    printf("   Адрес найденного байта: %p\n", found_byte);

    return 0;
}

// Для компиляции и запуска --   gcc sandbox.c -o sandbox_exec && ./sandbox_exec