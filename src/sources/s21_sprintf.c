#include "../s21_string.h"

const char *parser_function(const char *format, s21_parser *arg);
// void s21_itoa(long long value, char *str);


// main функция
int s21_sprintf(char *str, const char *format, ...) {
    va_list args;
    va_start(args, format);

    while (*format != '\0') {

        if (*format != '%') {
            *str = *format;
            str++;
            format++;

        } else if (*format == '%' && *(format + 1) == '%') {
            *str = '%';
            str++;
            format += 2;

        } else if (*format == '%') {
            s21_parser arg = {0};
            format = parser_function(format + 1, &arg);

            if (arg.specifier == 'c') {
                int ch = va_arg(args, int);
                int len = process_char(arg.width, arg.flag_minus, ch, str);
                str += len;
            } else if (arg.specifier == 's')
            
            /* else if (arg.specifier == 'd') {
                int d = va_arg(args, int);
                s21_itoa(d, str);
                int len = s21_strlen(str);
                str += len;
            }  */
        }
    }

    *str = '\0';
    va_end(args);
    return 0;
}


//  функция парсер
const char *parser_function(const char *format, s21_parser *arg) {
    s21_memset(arg, 0, sizeof(s21_parser)); // обнуляем флаги

    // цикл обработки флагов +, - и пробела
    while (*format == '+' || *format == '-' || *format == ' ') {
        if (*format == '+') arg->plus = 1;
        if (*format == '-') arg->minus = 1;
        if (*format == ' ') arg->space = 1;
        format++;
    }

    // обработка ширины
    if (*format >= '0' && *format <= '9') {
        arg->width = 0;
        while (*format >= '0' && *format <= '9') {
            arg->width = arg->width * 10 + *format - '0';
            format++;
        }
    }

    // обработка точности
    if (*format == '.') {
        format++;
        arg->precision = 0;
        while (*format >= '0' && *format <= '9') {
            arg->precision = arg->precision * 10 + *format - '0';
            format++;
        }
    }

    //  обработка длины 'h' и 'l'
    if (*format == 'h' || *format == 'l') {
        arg->length = *format;
        format++;
    }

    // обработка спецификаторов c, d, f, s, u, %
    if (s21_strchr("cdfsu%", *format)) {
        arg->specifier = *format;
        format++;
    }

    return format;
}

/* void s21_itoa(long long value, char *str) {
    if (value == 0) {
        *str = '0';
        *(str + 1) = '\0';
    } else if (value < 0) {
        *str = '-';
        str++;
        value = -value;
    }
    char *start = str;
    while(value != 0) {
        *str = value % 10 + '0';
        str++;
        value = value / 10;
    }
    *str = '\0';
    char *end = str - 1;
    while(start < end) {
    }
} */