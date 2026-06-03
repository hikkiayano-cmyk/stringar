CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

# Флаги для отчета о покрытии
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

# ======================================================================
# 📍 МЕСТО ДЛЯ ФУНКЦИЙ
# Сюда добавляй новые файлы: s21_strlen.c s21_strcat.c и т.д.
# ======================================================================
SRCS = s21_strstr.c s21_strcspn.c s21_strpbrk.c
# ======================================================================
# 📍 МЕСТО ДЛЯ ТЕСТОВ
# Сюда добавляй файлы тестов, если решишь их разделить
# ======================================================================
TEST_SRCS = test_main.c test_strstr.c test_strcspn.c test_strpbrk.c
# Превращаем список .c файлов в список .o (объектных) файлов
OBJS = $(SRCS:.c=.o)

# Имя итоговой статической библиотеки
LIB_NAME = s21_string.a

# Определение операционной системы
OS := $(shell uname -s)
ifeq ($(OS), Darwin)
	LDFLAGS = -lcheck
	OPEN_CMD = open
else
	LDFLAGS = -lcheck -lsubunit -lm -lrt -lpthread
	OPEN_CMD = xdg-open
endif

# Главная цель
all: clean s21_string.a test gcov_report

# Правило сборки статической библиотеки
s21_string.a: $(OBJS)
	ar rc $(LIB_NAME) $(OBJS)
	ranlib $(LIB_NAME)

# Правило компиляции .c файлов в .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Компиляция и запуск тестов
test: s21_string.a
	$(CC) $(CFLAGS) $(TEST_SRCS) -L. s21_string.a $(LDFLAGS) -o test_run
	./test_run

# Сборка тестов с gcov и генерация отчета
gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(TEST_SRCS) $(SRCS) $(LDFLAGS) -o test_run
	./test_run
	lcov -t "s21_string_tests" -o s21_string.info -c -d .
	genhtml -o report s21_string.info
	$(OPEN_CMD) report/index.html

# Удаление мусора
clean:
	rm -rf *.o *.a *.gcno *.gcda *.info test_run report

.PHONY: all s21_string.a test gcov_report clean
