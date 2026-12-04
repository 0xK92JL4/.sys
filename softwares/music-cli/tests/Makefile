NAME := music-cli-tests

CXX := c++

include test_config.mk

BUILD := ../build
OBJ_DIR := $(BUILD)/test-obj
BIN := $(BUILD)/bin/$(NAME)
APP_BIN := $(BUILD)/bin/music-cli

CPPFLAGS += -I../src

CPPFLAGS += \
	-DMUSIC_DIR='"$(MUSIC_DIR)"' \
	-DPLAYLISTS_DIR='"$(PLAYLISTS_DIR)"' \
	-DDB_PATH='"$(DB_PATH)"' \
	-DTERMINAL='"$(TERMINAL)"' \
	-DNOTIFY='"$(NOTIFY)"' \
	-DMUSIC_CLI_TEST_BIN='"$(abspath $(APP_BIN))"'

CXXFLAGS += -std=c++17 -Wall -Wextra -MMD -MP

LDLIBS += -lsqlite3 -lutf8proc

SRC_SRCS := $(shell find ../src -name '*.cpp' ! -path '../src/app/main.cpp')
TEST_SRCS := $(shell find . -name '*.cpp')

SRC_OBJS := $(patsubst ../src/%.cpp,$(OBJ_DIR)/src/%.o,$(SRC_SRCS))
TEST_OBJS := $(patsubst ./%.cpp,$(OBJ_DIR)/tests/%.o,$(TEST_SRCS))

OBJS := $(SRC_OBJS) $(TEST_OBJS)
DEPS := $(OBJS:.o=.d)

.PHONY: all app test test-v clean

all: $(BIN)

app:
	$(MAKE) -C .. all

test: app $(BIN)
	$(BIN)

test-v: app $(BIN)
	$(BIN) --success

$(BIN): $(OBJS)
	mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(OBJ_DIR)/src/%.o: ../src/%.cpp test_config.mk
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/tests/%.o: ./%.cpp test_config.mk
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN)

-include $(DEPS)
