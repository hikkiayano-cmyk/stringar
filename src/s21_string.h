#ifndef S21_STRING_H
#define S21_STRING_H
#include <stdlib.h>

// Подключаем библиотеку для работы с аргументами (...) в sprintf
#include <stdarg.h>

#define S21_NULL ((void *)0)

typedef unsigned long s21_size;

typedef struct {
  int specifier;
  int flag_minus;
  int flag_plus;
  int flag_space;
  int width;
  int precision;
  int length;
  int has_precision;  // Была ли указана точка
} s21_parser;

// 15 фунций из первого задания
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

// функции для второго задания
int s21_sprintf(char *str, const char *format, ...);
int process_unsigned(char *result, unsigned long long value, s21_parser arg);
int process_signed(char *result, long long value, s21_parser arg);
int process_string(int width, int precision, int flag_minus, char *str_arg,
                   char *result);
int process_char(int width, int flag_minus, int ch_arg, char *result);
int process_float(char *result, double value, s21_parser arg);

// функции для пятого задания
void *s21_trim(const char *src, const char *trim_chars);
void *s21_insert(const char *src, const char *str, size_t start_index);
void *s21_to_lower(const char *str);
void *s21_to_upper(const char *str);

#endif