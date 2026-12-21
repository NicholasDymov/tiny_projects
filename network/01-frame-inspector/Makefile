CXX      := clang++
TARGET   := inspector
BUILD    := build

SRCS     := $(filter-out test_%.cpp, $(wildcard *.cpp))
OBJS     := $(patsubst %.cpp, $(BUILD)/%.o, $(SRCS))
DEPS     := $(OBJS:.o=.d)

CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g -O0 -MMD -MP
LDFLAGS  :=

SAN ?= 1
ifeq ($(SAN),1)
  CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
  LDFLAGS  += -fsanitize=address,undefined
endif

.PHONY: all clean cap

all: $(TARGET)

$(TARGET): $(OBJS)
	@if [ -z "$(OBJS)" ]; then \
		echo "No .cpp files found yet (e.g. create main.cpp first)."; \
		exit 1; \
	fi
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/%.o: %.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

cap: $(TARGET)
	sudo setcap cap_net_raw+ep ./$(TARGET)

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(DEPS)
