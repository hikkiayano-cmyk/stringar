#include "../s21_string.h"


s21_size s21_strcspn(const char *str1, const char *str2) {
    s21_size result = 0;
    int found = 0;
    s21_size len1 = 0;
    while (str1[len1] != '\0') {
        len1++;
    }
    result = len1;
    for (s21_size i = 0; str1[i] != '\0' && found == 0; i++) {
                for (s21_size j = 0; str2[j] != '\0' && found == 0; j++) {
            
            if (str1[i] == str2[j]) {
                result = i; // НАШЛИ! Мгновенно запоминаем точный индекс
                found = 1;  // Поднимаем флаг, чтобы ОБОИХ циклов мягко завершились
            }
        }
    }
    return result;
}