#include "s21_string.h"

void reverse_string(char *s, int len) { // переворот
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

void fill_spaces(char *buffer, int *pos, int count) { // заполнение пробелами 
    for (int i = 0; i < count; i++) {
        buffer[*pos] = ' '; 
        (*pos)++;
    }
}

void apply_precision(char *str, int *len, int precision) { // заполнение нулями если точность больше длины
    int to_add = precision - *len;
    while (to_add > 0) {
        str[*len] = '0';
        (*len)++;
        to_add--;
    }
    str[*len] = '\0';
}

void apply_alignment(char *result, char *raw, int len, FormatToken token) {
    int padding = token.width - len;
    int pos = 0;
    if (padding <= 0) {
        s21_memcpy(result, raw, len);
        pos = len;
    } else {
        if (token.minus_flag) {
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

int process_unsigned(char *result, int value, FormatToken token) {
    char raw[1024];
    long long num; 
    int len = 0;
    if (value < 0) { // Математическая конвертация отрицательных чисел
        num = 4294967296LL + value;
    } else {
        num = (long long)value;
    }
    if (num == 0 && token.precision == 0 && token.has_precision) { // Обработка нуля при нулевой точности (остается пустой)
    } else if (num == 0) {
        raw[len++] = '0';
    } else {
        while (num > 0) {
            raw[len++] = (num % 10) + '0';
            num /= 10;
        }
    }
    raw[len] = '\0'; 
    if (token.has_precision) {
        apply_precision(raw, &len, token.precision);
    }
    reverse_string(raw, len);
    apply_alignment(result, raw, len, token);
    return (token.width > len) ? token.width : len;
}

int process_signed(char *result, int value, FormatToken token) {
    char raw[1024];
    int len = 0;
    long long num = value; // long long спасет от переполнения INT_MIN
    char sign = '\0'; // Хранит знак числа, если он нужен
    if (num < 0) { // 1. Определяем знак и делаем число положительным для извлечения
        sign = '-';
        num = -num; 
    } else if (token.plus_flag) {
        sign = '+';
    } else if (token.space_flag) {
        sign = ' ';
    }
    if (num == 0 && token.precision == 0 && token.has_precision) { // 2. Исключение для нуля: оставляем пустым
    } else if (num == 0) {
        raw[len++] = '0';
    } else { // 3. Извлечение цифр
        while (num > 0) {
            raw[len++] = (num % 10) + '0';
            num /= 10;
        }
    }
    raw[len] = '\0';
    if (token.has_precision) { // 4. Точность (добавит нули перед цифрами)
        apply_precision(raw, &len, token.precision);
    }
    if (sign != '\0') { // 5. ВАЖНО: Добавляем знак в конец черновика ПЕРЕД реверсом
        raw[len++] = sign;
        raw[len] = '\0';
    }
    reverse_string(raw, len); // 6. Реверс (знак окажется в начале)
    apply_alignment(result, raw, len, token); // 7. Выравнивание (ширина)
    return (token.width > len) ? token.width : len;
}

double s21_pow_int(double base, int exp) { // Вспомогательная функция возведения в степень для дробной части
    double res = 1.0;
    for (int i = 0; i < exp; i++) res *= base;
    return res;
}

int process_float(char *result, double value, FormatToken token) { // НОВЫЙ КОД ДЛЯ DOUBLE (FLOAT)
    char raw[1024];
    int len = 0;
    int precision = token.has_precision ? token.precision : 6; // Если точность не задана, по стандарту printf она равна 6
    char sign = '\0'; // Обработка знака
    if (value < 0) {
        sign = '-';
        value = -value;
    } else if (token.plus_flag) {
        sign = '+';
    } else if (token.space_flag) {
        sign = ' ';
    }
    // [ИСПРАВЛЕНО] Математическое округление к ближайшему. Прибавляем 0.5 на разряд, следующий за последним.
    double round_val = 0.5;
    for (int i = 0; i < precision; i++) round_val /= 10.0;
    value += round_val;
    
    long long int_part = (long long)value; // 1. Разбиваем на целую и дробную части
    double frac_part = value - (double)int_part;
    if (int_part == 0) { // 2. Извлечение целой части (аналогично process_unsigned)
        raw[len++] = '0';
    } else {
        while (int_part > 0) {
            raw[len++] = (int_part % 10) + '0';
            int_part /= 10;
        }
    }
    reverse_string(raw, len); // Разворачиваем целую часть в правильный порядок
    if (precision > 0 /* || token.hash_flag */) { // 3. Добавляем точку (если точность > 0 или есть флаг #)
        raw[len++] = '.';
    }
    for (int i = 0; i < precision; i++) { // 4. Дробная часть
        frac_part *= 10;
        int digit = (int)frac_part;
        raw[len++] = digit + '0';
        frac_part -= digit;
    }
    if (sign != '\0') { // 5. Добавляем знак в самое начало строки
        for (int i = len; i >= 0; i--) {
            raw[i + 1] = raw[i];
        }
        raw[0] = sign;
        len++;
    }
    raw[len] = '\0';
    apply_alignment(result, raw, len, token); // 6. Выравнивание (ширина) через вашу готовую функцию
    return (token.width > len) ? token.width : len;
}