CC = /usr/bin/gcc
CXX = /usr/bin/g++
CFLAGS = -std=c11 -Wall -Wextra -g
CXXFLAGS = -std=c++17 -Wall -Wextra -g

.PHONY: all apps tests check clean

all: apps tests

apps: PR_12.1_C/Lab_12_1_C PR_12.1_CPP/Lab_12_1_CPP PR_12.2_B/Lab_12_2_B PR_12.3_B/Lab_12_3_B

PR_12.1_C/Lab_12_1_C: PR_12.1_C/Lab_12_1_C.c PR_12.1_C/file_io.c PR_12.1_C/process.c PR_12.1_C/file_io.h PR_12.1_C/process.h
	$(CC) $(CFLAGS) PR_12.1_C/Lab_12_1_C.c PR_12.1_C/file_io.c PR_12.1_C/process.c -o $@

PR_12.1_CPP/Lab_12_1_CPP: PR_12.1_CPP/Lab_12_1_CPP.cpp PR_12.1_CPP/file_io.cpp PR_12.1_CPP/process.cpp PR_12.1_CPP/file_io.h PR_12.1_CPP/process.h
	$(CXX) $(CXXFLAGS) PR_12.1_CPP/Lab_12_1_CPP.cpp PR_12.1_CPP/file_io.cpp PR_12.1_CPP/process.cpp -o $@

PR_12.2_B/Lab_12_2_B: PR_12.2_B/Lab_12_2_B.cpp PR_12.2_B/file_io.cpp PR_12.2_B/search.cpp PR_12.2_B/student.h PR_12.2_B/file_io.h PR_12.2_B/search.h
	$(CXX) $(CXXFLAGS) PR_12.2_B/Lab_12_2_B.cpp PR_12.2_B/file_io.cpp PR_12.2_B/search.cpp -o $@

PR_12.3_B/Lab_12_3_B: PR_12.3_B/Lab_12_3_B.cpp PR_12.3_B/file_io.cpp PR_12.3_B/sort_search.cpp PR_12.3_B/student.h PR_12.3_B/file_io.h PR_12.3_B/sort_search.h
	$(CXX) $(CXXFLAGS) PR_12.3_B/Lab_12_3_B.cpp PR_12.3_B/file_io.cpp PR_12.3_B/sort_search.cpp -o $@

tests: tests/UnitTest_12_1_C tests/UnitTest_12_1_CPP tests/UnitTest_12_2_B tests/UnitTest_12_3_B

tests/UnitTest_12_1_C: tests/UnitTest_12_1_C.cpp PR_12.1_C/file_io.c PR_12.1_C/process.c
	$(CC) $(CFLAGS) -c PR_12.1_C/file_io.c -o tests/file_io_c.o
	$(CC) $(CFLAGS) -c PR_12.1_C/process.c -o tests/process_c.o
	$(CXX) $(CXXFLAGS) -I. tests/UnitTest_12_1_C.cpp tests/file_io_c.o tests/process_c.o -o $@
	rm -f tests/file_io_c.o tests/process_c.o

tests/UnitTest_12_1_CPP: tests/UnitTest_12_1_CPP.cpp PR_12.1_CPP/file_io.cpp PR_12.1_CPP/process.cpp
	$(CXX) $(CXXFLAGS) -I. tests/UnitTest_12_1_CPP.cpp PR_12.1_CPP/file_io.cpp PR_12.1_CPP/process.cpp -o $@

tests/UnitTest_12_2_B: tests/UnitTest_12_2_B.cpp PR_12.2_B/file_io.cpp PR_12.2_B/search.cpp
	$(CXX) $(CXXFLAGS) -I. tests/UnitTest_12_2_B.cpp PR_12.2_B/file_io.cpp PR_12.2_B/search.cpp -o $@

tests/UnitTest_12_3_B: tests/UnitTest_12_3_B.cpp PR_12.3_B/file_io.cpp PR_12.3_B/sort_search.cpp
	$(CXX) $(CXXFLAGS) -I. tests/UnitTest_12_3_B.cpp PR_12.3_B/file_io.cpp PR_12.3_B/sort_search.cpp -o $@

check: tests
	./tests/UnitTest_12_1_C
	./tests/UnitTest_12_1_CPP
	./tests/UnitTest_12_2_B
	./tests/UnitTest_12_3_B

clean:
	rm -f PR_12.1_C/Lab_12_1_C PR_12.1_CPP/Lab_12_1_CPP PR_12.2_B/Lab_12_2_B PR_12.3_B/Lab_12_3_B \
	      tests/UnitTest_12_1_C tests/UnitTest_12_1_CPP tests/UnitTest_12_2_B tests/UnitTest_12_3_B \
	      tests/*.o *.dat *.idx PR_12.*/*.dat PR_12.*/*.idx
