CXX ?= g++
CXXFLAGS := -std=c++11 -Wall -Wextra -Werror -O2

.PHONY: test demo clean
build:
	mkdir -p build
build/test_assistant: tests/test_assistant_logic.cpp simulation/assistant_logic.h | build
	$(CXX) $(CXXFLAGS) tests/test_assistant_logic.cpp -o $@
build/demo: simulation/demo.cpp simulation/assistant_logic.h | build
	$(CXX) $(CXXFLAGS) simulation/demo.cpp -o $@
test: build/test_assistant
	./build/test_assistant
demo: build/demo
	./build/demo
clean:
	rm -rf build
