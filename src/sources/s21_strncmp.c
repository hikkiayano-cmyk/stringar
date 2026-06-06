#include "../s21_string.h"

int s21_strncmp(const char *str1, const char *str2, s21_size n)
{
    s21_size i;
    int result = 0;
    for (i = 0; i < n && result == 0; i++)
    {
        unsigned char ch1 = (unsigned char)str1[i];
        unsigned char ch2 = (unsigned char)str2[i];
        if (ch1 != ch2)
            result = ch1 - ch2;
        else if (ch1 == '\0')
            i = n;
    }
    return result;
}