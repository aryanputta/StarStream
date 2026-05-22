CXX ?= c++
CXXFLAGS ?= -Wall -Wextra -Werror -std=c++17

.PHONY: all test clean

all: starstream

starstream: src/main.cpp include/telemetry.hpp include/ring_buffer.hpp
	$(CXX) $(CXXFLAGS) src/main.cpp -Iinclude -o starstream

test: starstream
	./starstream

clean:
	rm -f starstream

