GCC = gcc
FLAGS = -Wall -Wextra -Werror -pedantic -g -std=c11 -D_POSIX_C_SOURCE=200809L
TARGET = s21_cat
COMMON_DIR = ../common
SRC = s21_cat.c $(COMMON_DIR)/flags_init.c $(COMMON_DIR)/main_arg.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(GCC) $(FLAGS) $^ -o $@

clean:
	rm -rf *.o $(TARGET) a.out

rebuild:
	$(MAKE) clean
	$(MAKE) all

.PHONY: all clean rebuild
