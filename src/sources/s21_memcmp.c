#include "../s21_string.h"

int s21_memcmp(const void *str1, const void *str2, s21_size n) {
    int status = 0;
    unsigned char *ptr1 = (unsigned char*) str1;
    unsigned char *ptr2 = (unsigned char*) str2;

    while(n-- && !status) {
        if (*ptr1 != *ptr2){
            status = *ptr1 - *ptr2;
        }
        ptr1++;
        ptr2++;
    }

    return status;
}

// while(условие) что_делать