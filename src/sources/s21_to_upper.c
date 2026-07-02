#include "../s21_string.h"

void *s21_to_upper(const char *str)
{
    char *str2 = S21_NULL;
    int flag = 0;
    s21_size len;
    if (str != S21_NULL)
    {
        len = s21_strlen(str);
        str2 = calloc(len + 1, sizeof(char));
        if (str2 != S21_NULL)
            flag = 1;
    }
    if (flag)
    {
        s21_size i;
        for (i = 0; i < len; i++)
        {
            if (str[i] <= 'z' && str[i] >= 'a')
                str2[i] = str[i] - 32;
            else
                str2[i] = str[i];
        }
        str2[i] = '\0';
    }
    return (str2);
}
