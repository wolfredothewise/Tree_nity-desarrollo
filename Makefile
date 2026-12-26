CXX      ?= c++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -pthread
CPPFLAGS := -Isrc -MMD -MP
LDFLAGS  := -pthread

# Only needed when Google Test is not installed system-wide.
GTEST_PREFIX ?=
ifneq ($(GTEST_PREFIX),)
TEST_CPPFLAGS := -isystem $(GTEST_PREFIX)/include
TEST_LDFLAGS  := -L$(GTEST_PREFIX)/lib
endif

BUILD_DIRECTORY     := build
MAIN_SOURCES     := src/ipc_cli/server_main.cpp src/ipc_cli/client_main.cpp
LIBRARY_SOURCES  := $(filter-out $(MAIN_SOURCES),$(wildcard src/core/*.cpp src/engine/*.cpp src/ipc_cli/*.cpp))
TEST_SOURCES := $(wildcard tests/*.cpp)
LIBRARY_OBJECTS  := $(LIBRARY_SOURCES:%.cpp=$(BUILD_DIRECTORY)/%.o)
TEST_OBJECTS := $(TEST_SOURCES:%.cpp=$(BUILD_DIRECTORY)/%.o)

all: server client

server: $(BUILD_DIRECTORY)/src/ipc_cli/server_main.o $(LIBRARY_OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@

client: $(BUILD_DIRECTORY)/src/ipc_cli/client_main.o $(LIBRARY_OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@

unit_tests: $(TEST_OBJECTS) $(LIBRARY_OBJECTS)
	$(CXX) $(LDFLAGS) $(TEST_LDFLAGS) $^ -lgtest_main -lgtest -o $@

test: unit_tests
	./unit_tests

$(TEST_OBJECTS): CPPFLAGS += $(TEST_CPPFLAGS)

$(BUILD_DIRECTORY)/%.o: %.cpp Makefile
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	$(RM) -r $(BUILD_DIRECTORY) server client unit_tests

re: clean
	$(MAKE) all

-include $(wildcard $(BUILD_DIRECTORY)/*/*.d $(BUILD_DIRECTORY)/*/*/*.d)

.PHONY: all test clean re
