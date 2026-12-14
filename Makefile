# settings

CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -MMD -MP -Isrc -Ithird_party
LDFLAGS := -fsanitize=address,undefined

#file groups
SRC_OBJS  := $(patsubst %.cpp,%.o,$(wildcard src/*.cpp))
CORE      := $(filter-out src/main.o,$(SRC_OBJS))
TEST_OBJS := $(patsubst %.cpp,%.o,$(wildcard tests/*.cpp))

#targets
all: huff run_tests

huff: src/main.o $(CORE)
	$(CXX) $^ $(LDFLAGS) -o $@

run_tests: $(TEST_OBJS) $(CORE)
	$(CXX) $^ $(LDFLAGS) -o $@

test: run_tests
	./run_tests


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(SRC_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

clean:
	rm -f huff run_tests src/*.o src/*.d tests/*.o tests/*.d

.PHONY: all test clean



