#include "test_main.h"

int main(void) {
    int failed_count = 0;
    
    // Создаем раннер и кладем туда наш первый Suite
    SRunner *sr = srunner_create(test_strlen_suite());

    // Когда ребята напишут свои тесты, ты будешь добавлять их сюда одной строкой:
    // srunner_add_suite(sr, test_memset_suite());

    // Запускаем тесты. CK_NORMAL выведет только ошибки, CK_VERBOSE — подробный отчет
    srunner_run_all(sr, CK_NORMAL);

    // Считаем количество проваленных тестов
    failed_count = srunner_ntests_failed(sr);
    
    // Освобождаем память за раннером
    srunner_free(sr);

    // Если ошибки есть — возвращаем не ноль (проект не прошел проверку)
    return (failed_count == 0) ? 0 : 1;
}