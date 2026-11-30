CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -Iinclude

ALGO_SRCS := src/utils.c src/bubble_sort.c src/selection_sort.c src/insertion_sort.c
ALGO_OBJS := $(ALGO_SRCS:.c=.o)

MAIN_OBJ := src/main.o
TEST_OBJ := tests/test_sort.o

TARGET := ordenar.exe
TEST_TARGET := test_sort.exe

all: $(TARGET)

$(TARGET): $(ALGO_OBJS) $(MAIN_OBJ)
	$(CC) $(CFLAGS) $(ALGO_OBJS) $(MAIN_OBJ) -o $(TARGET)

$(TEST_TARGET): $(ALGO_OBJS) $(TEST_OBJ)
	$(CC) $(CFLAGS) $(ALGO_OBJS) $(TEST_OBJ) -o $(TEST_TARGET)

src/%.o: src/%.c include/sort.h
	$(CC) $(CFLAGS) -c $< -o $@

tests/%.o: tests/%.c include/sort.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

check:
	cppcheck --enable=all --suppress=missingIncludeSystem -Iinclude src tests

clean:
	rm -f $(ALGO_OBJS) $(MAIN_OBJ) $(TEST_OBJ) $(TARGET) $(TEST_TARGET) *.o *.gcda *.gcno *.gcov gmon.out

.PHONY: all run test check clean