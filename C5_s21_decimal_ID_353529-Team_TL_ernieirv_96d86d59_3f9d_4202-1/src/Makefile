CC = gcc
AR = ar
ARFLAGS = rcs

CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic 

CPPFLAGS = -I.

CHECK_CFLAGS = $(shell pkg-config --cflags check)
CHECK_LIBS = -lcheck -lsubunit -lpthread -lrt

LIB = s21_decimal.a

SOURCES = $(wildcard *.c)
HEADERS = $(wildcard *.h)

OBJECTS = $(SOURCES:%.c=build/%.o)
COV_OBJECTS = $(SOURCES:%.c=build/cov/%.o)

TEST_SOURCES = $(wildcard tests/*.c)
TEST_BINARIES = $(TEST_SOURCES:tests/%.c=build/tests/%)

COV_FLAGS = --coverage -O0 -g

.PHONY: all clean test valgrind cppcheck check gcov_report format format_check

all: $(LIB)

$(LIB): $(OBJECTS)
	$(AR) $(ARFLAGS) $@ $^

build/%.o: %.c $(HEADERS)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# ==================== TESTS ====================

build/tests/%: tests/%.c $(LIB) $(HEADERS)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(CHECK_CFLAGS) \
		$< $(LIB) $(CHECK_LIBS) -lm -o $@

test: $(TEST_BINARIES)
	@for test in $(TEST_BINARIES); do \
		echo "========================================"; \
		echo "Running $$test"; \
		echo "========================================"; \
		./$$test || exit 1; \
	done

# ==================== VALGRIND ====================

valgrind: $(TEST_BINARIES)
	@for test in $(TEST_BINARIES); do \
		echo "========================================"; \
		echo "Valgrind: $$test"; \
		echo "========================================"; \
		valgrind --leak-check=full \
			--show-leak-kinds=all \
			--track-origins=yes \
			--error-exitcode=1 \
			./$$test || exit 1; \
	done

# ==================== CPPCHECK ====================

cppcheck:
	cppcheck --enable=all -I. \
		--std=c11 \
		--inconclusive \
		--suppress=missingIncludeSystem \
		--suppress=unusedFunction \
		--suppress=staticFunction \
		--suppress=unusedStructMember \
		$(SOURCES) $(HEADERS) $(TEST_SOURCES)

# ==================== FULL CHECK ====================

check: format_check cppcheck test valgrind

# ==================== COVERAGE ====================

build/cov/%.o: %.c $(HEADERS)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(COV_FLAGS) -c $< -o $@

COV_BINARY = build/cov/test_decimal

$(COV_BINARY): tests/test_decimal.c $(COV_OBJECTS) $(HEADERS)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(COV_FLAGS) $(CHECK_CFLAGS) \
		tests/test_decimal.c $(COV_OBJECTS) $(CHECK_LIBS) -lm -o $@

gcov_report: $(COV_BINARY)
	@mkdir -p report
	@find build/cov -name '*.gcda' -delete
	./$(COV_BINARY)
	gcovr --root . \
		--filter '.*s21_(big|arithmetic|compare|convert|other)\.c$$' \
		--html-details report/index.html \
		--print-summary

# ==================== FORMAT ====================

format:
	clang-format -i $(SOURCES) $(HEADERS) $(TEST_SOURCES)

format_check:
	clang-format --dry-run --Werror $(SOURCES) $(HEADERS) $(TEST_SOURCES)

# ==================== CLEAN ====================

clean:
	rm -rf build report $(LIB)



# ============================================================
# КОМАНДЫ MAKE
# ============================================================
#
# make              - собрать библиотеку
# make test         - собрать и запустить все тесты
# make valgrind     - запустить все тесты через Valgrind
# make cppcheck     - проверить код через Cppcheck
# make check        - выполнить все проверки: формат, cppcheck,
#                     тесты и Valgrind
# make gcov_report  - создать HTML-отчёт покрытия кода
# make format       - отформатировать код через clang-format
# make format_check - проверить форматирование без изменения файлов
# make clean        - удалить файлы сборки, отчёты и библиотеку
#
# ============================================================