#include "../s21_string.h"

void *s21_memchr(const void *str, int c, s21_size n){
    unsigned char *ptr = (unsigned char *) str;
    void *status = 0;

    while(n-- && !status) {
        if (*ptr == (const unsigned char) c) status = (void *) ptr;
        ptr++;
    }

    return status;
}