#include "../s21_string.h"
int process_string(int width, int precision, int flag_minus, char *str_arg, char *result)
{
    int padding = 0;
    int k = 0;
    int i;
    if (str_arg == S21_NULL)
        str_arg = "(null)";
    int len = s21_strlen(str_arg);
    if (precision >= 0 && precision < len)
        len = precision;
    if (width > len)
        padding = width - len;
    if (flag_minus == 1)
    {
        for (i = 0; i < len; i++)
            result[i] = str_arg[i];
        while (k < padding)
        {
            result[i] = ' ';
            i++;
            k++;
        }
        result[i] = '\0';
    }
    else
    {
        for (i = 0; i < padding; i++)
            result[i] = ' ';
        while (k < len)
        {
            result[i] = str_arg[k];
            k++;
            i++;
        }
        result[i] = '\0';
    }
    return (i);
}

int process_char(int width, int flag_minus, int ch_arg, char *result)
{
    int i;
    if (width > 1)
    {
        if (flag_minus == 1)
        {
            result[0] = ch_arg;
            for (i = 1; i < width; i++)
                result[i] = ' ';
            result[i] = '\0';
        }
        else
        {
            for (i = 0; i < width - 1; i++)
                result[i] = ' ';
            result[i] = ch_arg;
            result[i + 1] = '\0';
        }
    }
    else
    {
        result[0] = ch_arg;
        result[1] = '\0';
        i = 1;
    }
    return (i);
}
