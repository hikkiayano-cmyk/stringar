#include "../s21_string.h"

char *s21_strtok(char *str, const char *delim) {
    static char *last_pos = S21_NULL; 
    char *result = S21_NULL; 
    int flag = 0;

    if (str != S21_NULL) {
        last_pos = str;
    }
    
    int is_delim = 1; 
    while (last_pos != S21_NULL && *last_pos != '\0' && is_delim == 1) {
        int found = 0;
        
        for (int j = 0; delim[j] != '\0' && found == 0; j++) {
            if (*last_pos == delim[j]) {
                found = 1; 
            }
        }
        
        if (found == 1) {
            last_pos++;
        } else {
            is_delim = 0; // выходим из while
        }
    }

    if (last_pos != S21_NULL && *last_pos != '\0') {
        result = last_pos;
    }

    for (int i = 0; result != S21_NULL && result[i] != '\0' && flag == 0; i++) {
        
        for (int j = 0; delim[j] != '\0' && flag == 0; j++) {
            
            if (result[i] == delim[j]) {
                result[i] = '\0';          
                last_pos = &result[i + 1]; 
                flag = 1; 
            }
        }
    }
    
    if (result != S21_NULL && flag == 0) {
        last_pos = S21_NULL; 
    }

    return result; 
}