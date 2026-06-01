CC          = gcc
CFLAGS      = -Wall -Werror -Wextra -std=c11 -I.
CHECK_FLAGS = -lcheck

#Системные библиотеки для Check, если сборка на Linux
ifeq ($(shell uname), Linux)
	CHECK_FLAGS += -lsubunit -lm -lrt -lpthread
endif

SRC_DIR     = sources
TEST_DIR    = tests

SRC         = $(wildcard $(SRC_DIR)/s21_*c)
TEST_SRC    = $(wildcard $(TEST_DIR)/test_*c)

OBJ         = $(SRC:.c=.o)
TEST_OBJ    = $(TEST_SRC:.c=.o)

LIB_NAME    = s21_string.a

.PHONY      = all test s21_string.a clean


all : s21_string.a test

s21_string.a : $(OBJ)
	ar rcs $(LIB_NAME) $(OBJ)
	ranlib $(LIB_NAME)

$(SRC_DIR)/%.o : $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

test : s21_string.a $(TEST_OBJ)
	$(CC) $(CFLAGS) $(TEST_OBJ) $(LIB_NAME) $(CHECK_FLAGS) -o test_exec
	./test_exec

$(TEST_DIR)/%.o : $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean :
	rm -rf $(SRC_DIR)/*.o
	rm -rf $(TEST_DIR)/*.o
	rm -rf *.a
	rm -rf test_exec
	rm -rf gcov_report