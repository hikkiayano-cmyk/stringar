#include "../s21_string.h"

void *s21_memcpy(void *dest, const void *src, s21_size n) {
  unsigned char *dest_ptr = (unsigned char *)dest;
  unsigned char *ptr = (unsigned char *)src;

  while (n--) {
    *dest_ptr++ = *ptr++;
  }

  return (void *)dest;
}