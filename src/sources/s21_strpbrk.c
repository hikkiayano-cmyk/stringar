#include <stddef.h>


char *s21_strpbrk(const char *str1, const char *str2) {
char *res = NULL;
int found = 0;
    for (int i = 0; str1[i] != '\0' && !found; i++) {
            for (int j = 0; str2[j] != '\0' && !found; j++) {
            if (str1[i] == str2[j]) {
             res = (char *)&str1[i]; 
            found = 1;
            }
        }
    }
    return res;
}