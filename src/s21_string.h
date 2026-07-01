#ifndef S21_STRING_H
#define S21_STRING_H
#include <stdlib.h>

// Подключаем библиотеку для работы с аргументами (...) в sprintf
#include <stdarg.h> 

#define S21_NULL ((void *)0)

typedef unsigned long s21_size;


// 1. Обновленная структура (добавили недостающие флаги)
typedef struct {
  int specifier;
  int flag_minus;
  int flag_plus;
  int flag_space;
  int width;
  int precision;
  int length;
  
  // -- Новые поля для sprintf --
  int has_precision;  // Была ли указана точка
} s21_parser;

// 2. Ваши стандартные функции s21_string
void *s21_memchr(const void *str, int c, s21_size n);
int s21_memcmp(const void *str1, const void *str2, s21_size n);
void *s21_memcpy(void *dest, const void *src, s21_size n);
void *s21_memset(void *str, int c, s21_size n);
char *s21_strncat(char *dest, const char *src, s21_size n);

char *s21_strchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, s21_size n);
char *s21_strncpy(char *dest, const char *src, s21_size n);
s21_size s21_strcspn(const char *str1, const char *str2);
char *s21_strerror(int errnum);

s21_size s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);

int s21_sprintf(char *str, const char *format, ...);
void *s21_trim(const char *src, const char *trim_chars);
void *s21_insert(const char *src, const char *str, size_t start_index);

// =========================================================
// 3. НОВЫЕ ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ SPRINTF
// (Здесь мы используем s21_parser вместо FormatToken)
// =========================================================

void reverse_string(char *s, int len);
void fill_spaces(char *buffer, int *pos, int count);
void apply_precision(char *str, int *len, int precision);
void apply_alignment(char *result, char *raw, int len, s21_parser token);

int process_unsigned(char *result, int value, s21_parser token);
int process_signed(char *result, int value, s21_parser token);

#endif