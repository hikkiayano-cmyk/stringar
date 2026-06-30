int process_signed(char *result, int value, FormatToken token) {
    char raw[512];  // Временный буфер для "голой" строки (число + нули + знак)
    int raw_len = 0;
    int is_negative = 0;
    unsigned int uvalue;

    if (value < 0) {
        is_negative = 1;
        uvalue = (unsigned int)(-value);
    } else {
        uvalue = (unsigned int)value;
    }

    char digits[256];
    int d_len = 0;
    
    if (uvalue == 0 && token.precision != 0) {
        digits[d_len++] = '0';
    } else {
        while (uvalue > 0) {
            digits[d_len++] = (uvalue % 10) + '0';
            uvalue /= 10;
        }
    }
    if (is_negative) {
        raw[raw_len++] = '-';
    } else if (token.flag_plus) {
        raw[raw_len++] = '+';
    } else if (token.flag_space) {
        raw[raw_len++] = ' ';
    }

    int zeros_needed = 0;
    if (token.precision > d_len) {
        zeros_needed = token.precision - d_len;
    }
    for (int i = 0; i < zeros_needed; i++) {
        raw[raw_len++] = '0';
    }

    for (int i = d_len - 1; i >= 0; i--) {
        raw[raw_len++] = digits[i];
    }
    raw[raw_len] = '\0'; // Закрываем сырую строку нулем

    // ШАГ 4: Финальное выравнивание (передаем ШИРИНУ и МИНУС в обертку)
    // Функция apply_width возьмет наш raw (например, "+0042") 
    // и добьет его пробелами слева или справа, записав итог в result.
    return apply_width(result, raw, token);
}