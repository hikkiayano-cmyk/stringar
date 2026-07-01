#include "../s21_string.h"

void *s21_insert(const char *src, const char *str, size_t start_index)
{
    char *str2 = S21_NULL;
    if (src != S21_NULL && str != S21_NULL)
    {
        s21_size len_src = s21_strlen(src);
        s21_size len_str = s21_strlen(str);
        str2 = calloc(len_src + len_str + 1, sizeof(char));
        if (str2 != S21_NULL && start_index <= len_src)
        {
            size_t i;
            for (i = 0; i < start_index; i++)
                str2[i] = src[i];
            for (size_t j = 0; j < len_str; j++, i++)
            {
                str2[i] = str[j];
            }
            size_t k = start_index;
            while (k < len_src)
            {
                str2[i] = src[k];
                k++;
                i++;
            }
            str2[i] = '\0';
        }
    }
    return str2;
}