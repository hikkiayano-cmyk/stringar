#include "s21_sterror.h"
char *s21_strerror(int errnum)
{
  const char *res = S21_NULL;
  if (errnum < 0 || errnum >= NUM_ERROR)
  {
    static char result[256] = {'\0'};
    s21_sprintf(result, "%s%d", UNKNOWN_ERR, errnum);
    res = result;
  }
  else
  {
    ERROR_LIST;
    res = custom_errors[errnum];
  }
  return (char *)res;
}
