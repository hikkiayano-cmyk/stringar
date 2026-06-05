#include "../s21_string.h"

char *s21_strchr(const char *str, int c)
{
    int i = 0;
    const char *result = S21_NULL;
    unsigned char ch1 = (unsigned char)c;
    while (str[i] != '\0' && result == S21_NULL)
    {
        unsigned char ch = (unsigned char)str[i];
        if (ch == ch1)
            result = &str[i];
        i++;
    }
    if (result == S21_NULL)
    {
        unsigned char ch = (unsigned char)str[i];
        if (ch == ch1)
            result = &str[i];
    }
    return (char *)result;
}