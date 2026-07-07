CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

# Флаги для отчета о покрытии
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

# Пути к исходникам и тестам
SRCS = $(wildcard sources/*.c)
TEST_SRCS = $(wildcard tests/*.c)

# Правильное превращение путей sources/file.c -> sources/file.o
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
all: clean $(LIB_NAME) test gcov_report

# Правило сборки статической библиотеки
$(LIB_NAME): $(OBJS)
	ar rc $(LIB_NAME) $(OBJS)
	ranlib $(LIB_NAME)

# Правило компиляции .c файлов в .o
sources/%.o: sources/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Компиляция и запуск тестов
test: $(LIB_NAME)
	$(CC) $(CFLAGS) $(TEST_SRCS) -L. s21_string.a $(LDFLAGS) -o test_run
	./test_run

# Сборка тестов с gcov и генерация отчета
gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRCS) $(TEST_SRCS) $(LDFLAGS) -o test_run
	./test_run
	lcov -t "s21_string_tests" -o s21_string.info -c -d .
# Фильтрация: удаляем из отчета покрытие самих тестов и системных библиотек
	lcov --ignore-errors unused --remove s21_string.info '/usr/*' '*/tests/*' -o s21_string.info
	genhtml -o report s21_string.info
	$(OPEN_CMD) report/index.html

# Глубокое удаление мусора (включая файлы в подпапках)
clean:
	rm -rf sources/*.o tests/*.o *.o *.a test_run report
	rm -rf *.gcno *.gcda sources/*.gcno sources/*.gcda tests/*.gcno tests/*.gcda
	rm -rf *.info

rebuild : clean all

style_check :
	clang-format -n *.h sources/*.c tests/*.c tests/*.h

style_fix :
	clang-format -i *.h sources/*.c tests/*.c tests/*.h

# Статический анализ кода
cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem $(SRCS) $(TEST_SRCS) *.h

# Проверка на утечки памяти с помощью Valgrind
# Собираем заново с флагом -g для получения номеров строк в отчете
valgrind: clean
	$(CC) $(CFLAGS) -g $(SRCS) $(TEST_SRCS) $(LDFLAGS) -o test_run
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose ./test_run

leaks: clean
	$(CC) $(CFLAGS) -g $(SRCS) $(TEST_SRCS) $(LDFLAGS) -o test_run
	leaks -atExit -- ./test_run


.PHONY : all test gcov_report clean rebuild style_fix style_check cppcheck valgrind leaks
