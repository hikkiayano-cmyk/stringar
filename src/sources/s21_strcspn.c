#include <stddef.h>


size_t s21_strcspn(const char *str1, const char *str2) {
    size_t result = 0;
    int found = 0;
    size_t len1 = 0;
    while (str1[len1] != '\0') {
        len1++;
    }
    result = len1;
    for (size_t i = 0; str1[i] != '\0' && found == 0; i++) {
                for (size_t j = 0; str2[j] != '\0' && found == 0; j++) {
            
            if (str1[i] == str2[j]) {
                result = i; // НАШЛИ! Мгновенно запоминаем точный индекс
                found = 1;  // Поднимаем флаг, чтобы ОБОИХ циклов мягко завершились
            }
        }
    }
    return result;
}