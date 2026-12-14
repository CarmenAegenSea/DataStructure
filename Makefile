# ============================================================
#  Makefile — DataStructure 项目
# ============================================================

CC     = gcc
CXX    = g++
CFLAGS   = -Wall -g -O2 -std=c11 -Iinclude
CXXFLAGS = -Wall -g -O2 -std=c++17 -Iinclude
SRC_DIR = src
BUILD_DIR = build
OUT_DIR = build

# ---- C++ 源文件（全项目） ----
SRCS = $(shell find $(SRC_DIR) -name '*.cpp')
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
PROGS = $(SRCS:$(SRC_DIR)/%.cpp=$(OUT_DIR)/%)

# ---- 纯 C 源文件（仅 text2） ----
C_SRCS = $(wildcard $(SRC_DIR)/text/text2/*.c)
C_PROGS = $(OUT_DIR)/text/text2/text2_1 \
          $(OUT_DIR)/text/text2/text2_2 \
          $(OUT_DIR)/text/text2/text2_2_copy

# ============================================================
# 规则
# ============================================================

all: $(PROGS) $(C_PROGS)

# ---- C++：编译与链接 ----
$(OUT_DIR)/%: $(BUILD_DIR)/%.o | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ---- 纯 C（text2）：编译 ----
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/include/%.o: include/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# ---- 纯 C（text2）：链接（显式列出所需的栈实现） ----
$(OUT_DIR)/text/text2/text2_1: $(BUILD_DIR)/text/text2/text2_1.o \
                               $(BUILD_DIR)/include/CharStack.o
	$(CC) $(CFLAGS) $^ -o $@

$(OUT_DIR)/text/text2/text2_2: $(BUILD_DIR)/text/text2/text2_2.o \
                               $(BUILD_DIR)/include/CharStack.o \
                               $(BUILD_DIR)/include/FloatStack.o
	$(CC) $(CFLAGS) $^ -o $@

$(OUT_DIR)/text/text2/text2_2_copy: $(BUILD_DIR)/text/text2/text2_2_copy.o \
                                    $(BUILD_DIR)/include/CharStack.o
	$(CC) $(CFLAGS) $^ -o $@

# ---- 目录 ----
$(OUT_DIR):
	mkdir -p $(OUT_DIR)

clean:
	rm -rf $(BUILD_DIR) $(OUT_DIR)

.PHONY: all clean
