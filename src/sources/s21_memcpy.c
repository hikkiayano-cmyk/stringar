#include "../s21_string.h"

void *s21_memcpy(void *dest, const void *src, s21_size n) {
    unsigned char *best = (unsigned char*) dest;
    unsigned char *ptr = (unsigned char*) src;

    while (n--) {
        *best++ = *ptr++;
    }

    return (void *) dest;
}