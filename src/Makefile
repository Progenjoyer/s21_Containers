CXX = g++

CODE_DIR = ./code
TEST_DIR = ./tests

CXXFLAGS = -g -Wall -Werror -Wextra -std=c++17
LDFLAGS = -lgtest -lgtest_main
#GCOVFLAGS = -fprofile-arcs -ftest-coverage --coverage
GCOVFLAGS = --coverage

#==============================================================================
all: test

test: clean
	@$(CXX) $(CXXFLAGS) $(TEST_DIR)/*.cc -o test $(LDFLAGS)
	@./test

gcov_report:	clean
	@$(CXX) $(CXXFLAGS) $(GCOVFLAGS) $(TEST_DIR)/*.cc -o test $(LDFLAGS)
	@./test
	lcov -t "test" -o test.info -c -d . --no-external
	genhtml -o report test.info
	open report/index.html

clean:
	@rm -f test
	@rm -f *.a *.o *.out
	@rm -f *.gc* *.info
	@rm -rf report

rebuild: clean all

