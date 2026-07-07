#include "../s21_string.h"

static void reverse_string(char *s, int len) {  // переворот
  int i = 0;
  int j = len - 1;
  char temp;
  while (i < j) {
    temp = s[i];
    s[i] = s[j];
    s[j] = temp;
    i++;
    j--;
  }
}

static void fill_spaces(char *buffer, int *pos,
                        int count) {  // заполнение пробелами
  for (int i = 0; i < count; i++) {
    buffer[*pos] = ' ';
    (*pos)++;
  }
}

static void apply_precision(
    char *str, int *len,
    int precision) {  // заполнение нулями если точность больше длины
  int to_add = precision - *len;
  while (to_add > 0) {
    str[*len] = '0';
    (*len)++;
    to_add--;
  }
  str[*len] = '\0';
}

static void apply_alignment(char *result, char *raw, int len, s21_parser arg) {
  int padding = arg.width - len;
  int pos = 0;
  if (padding <= 0) {
    s21_memcpy(result, raw, len);
    pos = len;
  } else {
    if (arg.flag_minus) {
      s21_memcpy(result, raw, len);
      pos = len;
      fill_spaces(result, &pos, padding);
    } else {
      fill_spaces(result, &pos, padding);
      s21_memcpy(result + pos, raw, len);
      pos += len;
    }
  }
  result[pos] = '\0';
}

int process_unsigned(char *result, unsigned long long value, s21_parser arg) {
  char raw[1024];
  unsigned long long num = value;
  int len = 0;
  if (num == 0 && arg.precision == 0 &&
      arg.has_precision) {  // Обработка нуля при нулевой точности (остается
                            // пустой)
  } else if (num == 0) {
    raw[len++] = '0';
  } else {
    while (num > 0) {
      raw[len++] = (num % 10) + '0';
      num /= 10;
    }
  }
  raw[len] = '\0';
  if (arg.has_precision) {
    apply_precision(raw, &len, arg.precision);
  }
  reverse_string(raw, len);
  apply_alignment(result, raw, len, arg);
  return (arg.width > len) ? arg.width : len;
}

int process_signed(char *result, long long value, s21_parser arg) {
  char raw[1024];
  int len = 0;
  long long num = value;  // long long спасет от переполнения INT_MIN
  char sign = '\0';  // Хранит знак числа, если он нужен
  if (num <
      0) {  // 1. Определяем знак и делаем число положительным для извлечения
    sign = '-';
    num = -num;
  } else if (arg.flag_plus) {
    sign = '+';
  } else if (arg.flag_space) {
    sign = ' ';
  }
  if (num == 0 && arg.precision == 0 &&
      arg.has_precision) {  // 2. Исключение для нуля: оставляем пустым
  } else if (num == 0) {
    raw[len++] = '0';
  } else {  // 3. Извлечение цифр
    while (num > 0) {
      raw[len++] = (num % 10) + '0';
      num /= 10;
    }
  }
  raw[len] = '\0';
  if (arg.has_precision) {  // 4. Точность (добавит нули перед цифрами)
    apply_precision(raw, &len, arg.precision);
  }
  if (sign !=
      '\0') {  // 5. ВАЖНО: Добавляем знак в конец черновика ПЕРЕД реверсом
    raw[len++] = sign;
    raw[len] = '\0';
  }
  reverse_string(raw, len);  // 6. Реверс (знак окажется в начале)
  apply_alignment(result, raw, len, arg);  // 7. Выравнивание (ширина)
  return (arg.width > len) ? arg.width : len;
}

static char float_resolve_sign(double *value, s21_parser arg) {
  char sign = '\0';
  if (*value < 0) {
    sign = '-';
    *value = -*value;
  } else if (arg.flag_plus) {
    sign = '+';
  } else if (arg.flag_space) {
    sign = ' ';
  }
  return sign;
}

static int float_int_digits(char *raw, long long int_part) {
  int len = 0;
  if (int_part == 0) {
    raw[len++] = '0';
  } else {
    while (int_part > 0) {
      raw[len++] = (int_part % 10) + '0';
      int_part /= 10;
    }
  }
  return len;
}

static void float_frac_digits(char *raw, int *len, double frac_part,
                              int precision) {
  for (int i = 0; i < precision; i++) {
    frac_part *= 10;
    int digit = (int)frac_part;
    raw[*len] = digit + '0';
    (*len)++;
    frac_part -= digit;
  }
}

static void float_prepend(char *raw, int *len, char sign) {
  if (sign == '\0') return;
  for (int i = *len; i >= 0; i--) raw[i + 1] = raw[i];
  raw[0] = sign;
  (*len)++;
}

int process_float(char *result, double value,
                  s21_parser arg) {  // НОВЫЙ КОД ДЛЯ DOUBLE (FLOAT)
  char raw[1024];
  int precision = arg.has_precision ? arg.precision : 6;
  char sign = float_resolve_sign(&value, arg);
  double round_val = 0.5;
  for (int i = 0; i < precision; i++) round_val /= 10.0;
  value += round_val;

  long long int_part = (long long)value;
  double frac_part = value - (double)int_part;
  int len = float_int_digits(raw, int_part);
  reverse_string(raw, len);
  if (precision > 0) raw[len++] = '.';
  float_frac_digits(raw, &len, frac_part, precision);
  float_prepend(raw, &len, sign);
  raw[len] = '\0';
  apply_alignment(result, raw, len, arg);
  return (arg.width > len) ? arg.width : len;
}