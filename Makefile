CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

tests: tests.cpp red-black-tree.hpp
	$(CXX) $(CXXFLAGS) tests.cpp -o tests

run: tests
	./tests

clean:
	rm -f tests tests.exe

.PHONY: run clean
