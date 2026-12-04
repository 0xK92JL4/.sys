#┌─────────────────────────────────────────────────────────────────────────────┐#
#│                                                                             │#
#│  Makefile                                                 ▒▒▒▒    ▒▒▒▒      │#
#│                                                           ▒▒▒▒    ▒▒▒▒      │#
#│  By: 0xK92JL4                                                 ▒▒▒▒          │#
#│                                                             ▒▒▒▒▒▒▒▒        │#
#│  Created: 2026/11/16 21:42:43 by 0xK92JL4                   ▒▒▒▒▒▒▒▒        │#
#│  Updated: 2026/11/16 21:42:43 by 0xK92JL4                   ▒▒    ▒▒        │#
#│                                                                             │#
#└─────────────────────────────────────────────────────────────────────────────┘#

NAME     := music-cli

CXX      := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -MMD -MP -O3
CPPFLAGS := -Isrc

-include config.mk

CPPFLAGS += \
	-DMUSIC_DIR='"$(MUSIC_DIR)"' \
	-DPLAYLISTS_DIR='"$(PLAYLISTS_DIR)"' \
	-DDB_PATH='"$(DB_PATH)"' \
	-DTERMINAL='"$(TERMINAL)"' \
	-DNOTIFY='"$(NOTIFY)"'

LDLIBS := -lsqlite3 -lutf8proc

BUILD := build
OBJ_DIR := $(BUILD)/obj
BIN := $(BUILD)/bin/$(NAME)
INSTALL_DIR := $(HOME)/.local/bin

SRCS := $(wildcard src/*/*.cpp)
OBJS := $(SRCS:src/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all clean install

all: $(BIN)

$(BIN): $(OBJS)
	mkdir -p $(dir $@)
	$(CXX) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: src/%.cpp config.mk
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

install: all
	mkdir -p $(INSTALL_DIR)
	install -m 755 $(BIN) $(INSTALL_DIR)/$(NAME)

-include $(DEPS)
