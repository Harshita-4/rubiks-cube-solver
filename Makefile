CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall

all: solver

solver: src/main.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o solver

clean:
	rm -f solver