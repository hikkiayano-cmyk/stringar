#include <stdlib.h>  // Обязательно для calloc и free!

#include "../s21_string.h"

void *s21_insert(const char *src, const char *str, s21_size start_index) {
  char *out = S21_NULL;

  // Объединяем проверки. Если src окажется S21_NULL, функция s21_strlen(src)
  // даже не вызовется, так что ошибки памяти (Segfault) не будет!
  if (src != S21_NULL && str != S21_NULL &&
      start_index <= (s21_size)s21_strlen(src)) {
    s21_size len_src = (s21_size)s21_strlen(src);
    s21_size len_str = (s21_size)s21_strlen(str);

    // Выделяем память только тогда, когда уверены, что все индексы корректны
    out = (char *)calloc(len_src + len_str + 1, sizeof(char));

    if (out != S21_NULL) {
      s21_size i = 0;

      // 1. Копируем первую часть исходной строки (до start_index)
      for (s21_size j = 0; j < start_index; j++) {
        out[i++] = src[j];
      }

      // 2. Вставляем новую строку
      for (s21_size j = 0; j < len_str; j++) {
        out[i++] = str[j];
      }

      // 3. Дописываем остаток исходной строки
      for (s21_size j = start_index; j < len_src; j++) {
        out[i++] = src[j];
      }

      out[i] = '\0';
    }
  }

  // Возвращаем результат или S21_NULL, если была ошибка
  return out;
}