#include "../s21_string.h"

void *s21_trim(const char *src, const char *trim_chars)
{
    char *str2 = S21_NULL;
    if (src != S21_NULL && trim_chars != S21_NULL)
    {
        s21_size len_src = s21_strlen(src);
        int i, j, start, end, flag_s, flag_e;
        start = len_src;
        flag_s = flag_e = end = 0;
        for (i = 0; i < (int)len_src && flag_s == 0; i++)
            if (s21_strchr(trim_chars, src[i]) == S21_NULL)
            {
                start = i;
                flag_s = 1;
            }
        for (i = len_src - 1; i >= 0 && flag_e == 0; i--)
            if (s21_strchr(trim_chars, src[i]) == S21_NULL)
            {
                end = i;
                flag_e = 1;
            }
        s21_size size = (flag_s == 0) ? 1 : (end - start + 2);
        str2 = calloc(size, sizeof(char));
        if (str2 != S21_NULL && flag_s != 0)
        {
            for (i = start, j = 0; i <= end; i++, j++)
                str2[j] = src[i];
            str2[j] = '\0';
        }
    }
    return (str2);
}
