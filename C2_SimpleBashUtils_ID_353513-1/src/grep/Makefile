GCC = gcc
FLAGS = -Wall -Wextra -Werror -pedantic -g -std=c11 -D_POSIX_C_SOURCE=200809L
LIBR = -lpcre2-8
TARGET = s21_grep
COMMON_DIR = ../common
SRC = s21_grep.c auxiliary.c $(COMMON_DIR)/flags_init.c $(COMMON_DIR)/main_arg.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(GCC) $(FLAGS) $^ -o $@ $(LIBR)

clean:
	rm -rf *.o $(TARGET) a.out

rebuild:
	$(MAKE) clean
	$(MAKE) all

.PHONY: all clean rebuild
