CXX=g++
CXXFLAGS=-Wall -Werror -Wextra -std=c++17
COVERAGE_FLAGS=-fprofile-arcs -ftest-coverage
TESTFLAGS=-lgtest -lgtest_main

all: clean s21_matrix_oop.a

test: clean s21_matrix_oop.a
	$(CXX) $(CXXFLAGS) Tests.cpp s21_matrix_oop.a $(TESTFLAGS) -o Test
	./Test

s21_matrix_oop.a:
	$(CXX) $(CXXFLAGS) -c s21_matrix_oop.cpp -o s21_matrix_oop.o
	ar rcs s21_matrix_oop.a s21_matrix_oop.o

gcov_report:
	$(CXX) $(CXXFLAGS) Tests.cpp s21_matrix_oop.cpp $(TESTFLAGS) $(COVERAGE_FLAGS) -o Test
	./Test
	lcov --no-external --capture --directory . --output-file coverage.info --ignore-errors mismatch
	genhtml coverage.info -o report

make clean:
	rm -rf *.o *.a *.gcno *.gcda *.info Test ./report