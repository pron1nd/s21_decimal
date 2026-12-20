CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

CHECK = -lcheck -lm -lsubunit

AR = ar
ARFLAGS = rcs

LIB = s21_decimal.a

SRC = $(wildcard core/*.c) \
      $(wildcard arithmetic/*.c) \
      $(wildcard compare/*.c) \
      $(wildcard convert/*.c) \
      $(wildcard other/*.c) \
      $(wildcard big_decimal/*.c)

OBJ = $(SRC:.c=.o)

TEST = $(wildcard test/*.c)

all: $(LIB)


$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $(LIB) $(OBJ)


%.o: %.c
	$(CC) $(CFLAGS) -I . -c $< -o $@


test: $(LIB)
	$(CC) $(CFLAGS) $(TEST) $(LIB) -I . $(CHECK) -o test_runner
	./test_runner


GCOVFLAGS = -fprofile-arcs -ftest-coverage --coverage -fprofile-abs-path

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOVFLAGS) $(SRC) $(TEST) -I . $(CHECK) -o test_runner
	./test_runner
	lcov -t "s21_decimal" \
	-o coverage.info \
	-c -d . \
	--rc branch_coverage=1 \
	--ignore-errors mismatch,unused
	lcov --remove coverage.info '*/test/*' -o coverage.info --ignore-errors unused
	genhtml coverage.info -o report
	@echo "Отчет успешно пересобран в папке report/index.html"

clean:
	find . -type f \( -name "*.o" -o -name "*.gcno" -o -name "*.gcda" \) -delete
	rm -f $(LIB)
	rm -f test_runner
	rm -f *.info
	rm -rf report

.PHONY: all clean test gcov_report format
