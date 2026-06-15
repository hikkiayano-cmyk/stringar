#include "../s21_string.h"

char *s21_strstr(const char *haystack, const char *needle) {
    char *result = (char *)haystack; 
    int found = 0;               

    if (needle[0] == '\0') {
        found = 1; 
    }

    for (int i = 0; haystack[i] != '\0' && found == 0; i++) {
        if (haystack[i] == needle[0]) {
            int j = 0;
            
            while (needle[j] != '\0' && haystack[i + j] == needle[j]) {
                j++;
            }
            
            if (needle[j] == '\0') {
                result = (char *)&haystack[i]; 
                found = 1;                 
            }
        }
    }

    if (found == 0) {
        result = S21_NULL;
    }

    return result; 
}