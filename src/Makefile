CXX = g++

CODE_DIR = ./code
TEST_DIR = ./tests

CXXFLAGS = -g -Wall -Werror -Wextra -std=c++20
LDFLAGS = -lgtest -lgtest_main
GCOVFLAGS = --coverage

#==============================================================================
all: test

test: clean
	@$(CXX) $(CXXFLAGS) $(TEST_DIR)/*.cc -o test $(LDFLAGS)
	@./test

gcov_report: clean
	@$(CXX) $(CXXFLAGS) $(GCOVFLAGS) $(TEST_DIR)/*.cc -o test $(LDFLAGS)
	@./test
	lcov -t "test" -o test.info -c -d . --ignore-errors mismatch --no-external
	genhtml -o report test.info
	xdg-open report/index.html

check_style:
	cp ../materials/linters/.clang-format .
	clang-format -n *.h code/* tests/*

clean:
	@rm -f test
	@rm -f *.a *.o *.out
	@rm -f *.gc* *.info
	@rm -rf report
	@rm -f .clang-format

rebuild: clean all