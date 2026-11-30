CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -Iinclude

SRCS := src/utils.c src/bubble_sort.c src/selection_sort.c src/insertion_sort.c src/main.c
OBJS := $(SRCS:.c=.o)
TARGET := ordenar.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

src/%.o: src/%.c include/sort.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

check:
	cppcheck --enable=all --suppress=missingIncludeSystem -Iinclude src

clean:
	rm -f $(OBJS) $(TARGET) *.o *.gcda *.gcno *.gcov gmon.out

.PHONY: all run check clean