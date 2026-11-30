CC := gcc
AR := ar
ARFLAGS := rcs
CFLAGS := -std=c11 -Wall -Wextra -Werror -I.

LIB := s21_string.a
SRC := s21_string.c $(wildcard utils/*.c)
OBJ := $(SRC:.c=.o)

TEST_SRC := $(wildcard tests/*.c)
TEST_BIN := s21_test
TEST_CFLAGS := $(CFLAGS) -Wno-stringop-truncation -Wno-stringop-overflow
CHECK_CFLAGS := $(shell pkg-config --cflags check 2>/dev/null)
CHECK_LIBS := $(shell pkg-config --libs check 2>/dev/null)
LDLIBS := -lm

ifeq ($(strip $(CHECK_LIBS)),)
  ifeq ($(shell uname -s),Darwin)
    CHECK_LIBS := -lcheck -lpthread
  else
    CHECK_LIBS := -lcheck -lpthread -lrt -lsubunit
  endif
endif

GCOV_FLAGS := --coverage
GCOV_DIR := gcov_report
CHECK_FILES := s21_string.c $(wildcard utils/*.c)
FORMAT_FILES := s21_string.c s21_string.h $(wildcard utils/*.c utils/*.h) \
                $(wildcard tests/*.c tests/*.h)

all: $(LIB)

$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB)
	$(CC) $(TEST_CFLAGS) $(CHECK_CFLAGS) $(TEST_SRC) $(LIB) -o $(TEST_BIN) \
		$(CHECK_LIBS) $(LDLIBS)
	./$(TEST_BIN)

gcov_report: clean
	$(CC) $(TEST_CFLAGS) $(GCOV_FLAGS) $(CHECK_CFLAGS) $(SRC) $(TEST_SRC) \
		-o $(TEST_BIN) $(CHECK_LIBS) $(LDLIBS)
	./$(TEST_BIN)
	mkdir -p $(GCOV_DIR)
	@if command -v gcovr >/dev/null 2>&1; then \
		gcovr -r . --exclude tests --html-details \
			-o $(GCOV_DIR)/index.html; \
	elif command -v lcov >/dev/null 2>&1 && \
		command -v genhtml >/dev/null 2>&1; then \
		lcov --capture --directory . --output-file coverage.info; \
		lcov --remove coverage.info '*/tests/*' '/usr/*' \
			--output-file coverage.info; \
		genhtml coverage.info --output-directory $(GCOV_DIR); \
	else \
		echo "Install gcovr or lcov to generate the HTML report"; \
		exit 1; \
	fi
	@echo "Coverage report: $(GCOV_DIR)/index.html"

format:
	clang-format -i $(FORMAT_FILES)

format_check:
	clang-format --dry-run --Werror $(FORMAT_FILES)
valgrind: test
	@if command -v valgrind >/dev/null 2>&1; then \
		valgrind --leak-check=full --show-leak-kinds=all \
			--track-origins=yes --error-exitcode=1 ./$(TEST_BIN); \
	else \
		echo "Install valgrind: sudo apt install valgrind"; \
		exit 1; \
	fi

cppcheck:
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --enable=all --suppress=missingIncludeSystem \
			--suppress=unusedFunction --suppress=staticFunction \
			--suppress=normalCheckLevelMaxBranches \
			--suppress=unmatchedSuppression \
			--inline-suppr --error-exitcode=1 \
			-I. $(CHECK_FILES); \
	else \
		echo "Install cppcheck: sudo apt install cppcheck"; \
		exit 1; \
	fi

lint: format_check cppcheck

check_all: test valgrind cppcheck format_check
	@echo "Все проверки пройдены"

clean:
	rm -f $(OBJ) $(LIB) $(TEST_BIN) coverage.info
	rm -f *.gcda *.gcno *.gcov
	rm -f utils/*.gcda utils/*.gcno utils/*.gcov
	rm -f tests/*.gcda tests/*.gcno tests/*.gcov
	rm -rf $(GCOV_DIR)

rebuild: clean all

.PHONY: all test gcov_report format format_check valgrind cppcheck lint \
        check_all clean rebuild