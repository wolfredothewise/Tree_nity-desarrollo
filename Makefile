CXX      ?= c++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -pthread
CPPFLAGS := -Isrc -MMD -MP
LDFLAGS  := -pthread
LDLIBS   :=

# Set GTEST_PREFIX if Google Test is not installed system-wide.
GTEST_PREFIX ?=
ifneq ($(GTEST_PREFIX),)
TEST_CPPFLAGS := -isystem $(GTEST_PREFIX)/include
TEST_LDFLAGS  := -L$(GTEST_PREFIX)/lib
endif

BUILD := build

MAINS      := src/ipc_cli/server_main.cpp src/ipc_cli/client_main.cpp
LIB_SRCS   := $(filter-out $(MAINS),$(wildcard src/core/*.cpp src/engine/*.cpp src/ipc_cli/*.cpp))
TEST_SRCS  := $(wildcard tests/*.cpp)
LIB_OBJS   := $(LIB_SRCS:%.cpp=$(BUILD)/%.o)
TEST_OBJS  := $(TEST_SRCS:%.cpp=$(BUILD)/%.o)
MAIN_OBJS  := $(MAINS:%.cpp=$(BUILD)/%.o)

all: server client

server: $(BUILD)/src/ipc_cli/server_main.o $(LIB_OBJS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

client: $(BUILD)/src/ipc_cli/client_main.o $(LIB_OBJS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

unit_tests: $(TEST_OBJS) $(LIB_OBJS)
	$(CXX) $(LDFLAGS) $(TEST_LDFLAGS) $^ -lgtest_main -lgtest $(LDLIBS) -o $@

test: unit_tests
	./unit_tests

$(TEST_OBJS): CPPFLAGS += $(TEST_CPPFLAGS)

$(BUILD)/%.o: %.cpp Makefile
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	$(RM) -r $(BUILD) server client unit_tests

re: clean
	$(MAKE) all

-include $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d) $(MAIN_OBJS:.o=.d)

.PHONY: all test clean re
