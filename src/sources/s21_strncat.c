#include "../s21_string.h"

char *s21_strncat(char *dest, const char *src, s21_size n)
{
    s21_size k = s21_strlen(dest);
    s21_size i;
    for (i = 0; i < n && src[i] != '\0'; i++, k++)
    {
        dest[k] = src[i];
    }
    dest[k] = '\0';
    return (dest);
}