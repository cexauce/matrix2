CXX      ?= g++
CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra

all: test benchmark

test: Test.cpp Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) Test.cpp Matrix.cpp -o $@

benchmark: Test2.cpp Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) Test2.cpp Matrix.cpp -o $@

check: test
	./test

docs:
	doxygen Doxyfile

clean:
	rm -f test benchmark

.PHONY: all check docs clean
