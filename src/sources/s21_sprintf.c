#include "../s21_string.h"

static const char *parser_function(const char *format, s21_parser *arg);
static int write_specifier(char **str, va_list *args, s21_parser arg);

int s21_sprintf(char *str, const char *format, ...) {
  char *start = str;
  va_list args;
  va_start(args, format);
  int error = 0;

  while (*format != '\0' && !error) {
    if (*format != '%') {
      *str = *format;
      str++;
      format++;
    } else if (format[1] == '%') {
      *str = '%';
      str++;
      format += 2;
    } else if (format[1] == '\0') {
      error = 1;
      format++;
    } else {
      s21_parser arg;
      format = parser_function(format + 1, &arg);
      write_specifier(&str, &args, arg);
    }
  }

  *str = '\0';
  va_end(args);
  return error ? -1 : (str - start);
}

static const char *parser_function(const char *format, s21_parser *arg) {
  s21_memset(arg, 0, sizeof(s21_parser));  // обнуляем флаги
  arg->precision = -1;  // по умолчанию точность не указана

  // цикл обработки флагов +, - и пробела
  while (*format == '+' || *format == '-' || *format == ' ') {
    if (*format == '+') arg->flag_plus = 1;
    if (*format == '-') arg->flag_minus = 1;
    if (*format == ' ') arg->flag_space = 1;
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
    arg->has_precision = 1;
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

static int write_specifier(char **str, va_list *args, s21_parser arg) {
  int len = 0;
  if (arg.specifier == 'c') {
    len = process_char(arg.width, arg.flag_minus, va_arg(*args, int), *str);
  } else if (arg.specifier == 's') {
    len = process_string(arg.width, arg.precision, arg.flag_minus,
                         va_arg(*args, char *), *str);
  } else if (arg.specifier == 'd') {
    long long val;
    if (arg.length == 'l')
      val = (long long)va_arg(*args, long);
    else if (arg.length == 'h')
      val = (long long)(short)va_arg(*args, int);
    else
      val = (long long)va_arg(*args, int);
    len = process_signed(*str, val, arg);
  } else if (arg.specifier == 'u') {
    unsigned long long val;
    if (arg.length == 'l')
      val = (unsigned long long)va_arg(*args, unsigned long);
    else if (arg.length == 'h')
      val = (unsigned long long)(unsigned short)va_arg(*args, int);
    else
      val = (unsigned long long)va_arg(*args, unsigned int);
    len = process_unsigned(*str, val, arg);
  } else if (arg.specifier == 'f') {
    len = process_float(*str, va_arg(*args, double), arg);
  } else if (arg.specifier == '%') {
    (*str)[0] = '%';
    len = 1;
  }
  *str += len;
  return len;
}