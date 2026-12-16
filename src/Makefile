CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage -O0

# Автоопределение операционной системы для флагов Check
OS := $(shell uname -s)
ifeq ($(OS), Linux)
    TEST_FLAGS = -lcheck -lm -lrt -lpthread -lsubunit
else ifeq ($(OS), Darwin) # macOS
    TEST_FLAGS = -lcheck -lm -lpthread
endif

SRC = sp_string.c sp_sprintf.c sp_sscanf.c sp_string_sharp.c
OBJ = $(SRC:.c=.o)
LIB = sp_string.a

.PHONY: all test clean clang clang-fix gcov_report

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $(LIB) $(OBJ)
	ranlib $(LIB)

%.o: %.c sp_string.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB) unit_tests.o
	$(CC) $(CFLAGS) unit_tests.o $(LIB) $(TEST_FLAGS) -o test_exec
	./test_exec

unit_tests.o: unit_tests.c sp_string.h
	$(CC) $(CFLAGS) -c $< -o $@

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $(SRC)
	ar rcs $(LIB) $(OBJ)
	ranlib $(LIB)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) unit_tests.c $(LIB) $(TEST_FLAGS) -o gcov_exec
	./gcov_exec
	lcov -t "sp_string_report" -o sp_string_report.info -c -d .
	lcov --remove sp_string_report.info '*/unit_tests.c' -o sp_string_report.info
	genhtml -o report sp_string_report.info
	
clean:
	rm -f *.o *.a *.gcno *.gcda *.info test_exec gcov_exec
	rm -rf report

clang:
	clang-format -n *.c *.h

clang-fix:
	clang-format -i *.c *.h