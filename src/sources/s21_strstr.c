#include "../s21_string.h"

char *s21_strstr(const char *str1, const char *str2) {
    char *result = (char *)str1; 
    int found = 0;               

    if (str2[0] == '\0') {
        found = 1; 
    }

    for (int i = 0; str1[i] != '\0' && found == 0; i++) {
        if (str1[i] == str2[0]) {
            int j = 0;
            
            while (str2[j] != '\0' && str1[i + j] == str2[j]) {
                j++;
            }
            
            if (str2[j] == '\0') {
                result = (char *)&str1[i]; 
                found = 1;                 
            }
        }
    }

    if (found == 0) {
        result = S21_NULL;
    }

    return result; 
}