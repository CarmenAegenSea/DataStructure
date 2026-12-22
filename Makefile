# Build each exercise in src/text as a separate executable with LLVM Clang.

SHELL := powershell.exe
.SHELLFLAGS := -NoLogo -NoProfile -NonInteractive -Command

CC := clang
CXX := clang++
CFLAGS := -std=c11 -Wall -I include
CXXFLAGS := -std=c++17 -Wall -I include
BUILD_DIR := build/text

PROGRAMS := \
	$(BUILD_DIR)/text1.exe \
	$(BUILD_DIR)/text2_1.exe \
	$(BUILD_DIR)/text2_2.exe \
	$(BUILD_DIR)/text3.exe \
	$(BUILD_DIR)/text3_Stack.exe \
	$(BUILD_DIR)/text4.exe \
	$(BUILD_DIR)/text5.exe \
	$(BUILD_DIR)/text6.exe \
	$(BUILD_DIR)/text7.exe

.PHONY: all clean

all: $(PROGRAMS)

$(BUILD_DIR):
	New-Item -ItemType Directory -Force -Path '$(BUILD_DIR)' | Out-Null

$(BUILD_DIR)/text1.exe: src/text/text1/text1.cpp include/List.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/text2_1.exe: src/text/text2/text2_1.c include/CharStack.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/text2_2.exe: src/text/text2/text2_2.c include/CharStack.c include/FloatStack.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/text3.exe: src/text/text3/text3.cpp include/Queue.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/text3_Stack.exe: src/text/text3/text3_Stack.cpp include/Stack.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/text4.exe: src/text/text4/text4.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/text5.exe: src/text/text5/text5.cpp include/BitTree.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/text6.exe: src/text/text6/text6.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/text7.exe: src/text/text7/text7.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	if (Test-Path '$(BUILD_DIR)') { Remove-Item -LiteralPath '$(BUILD_DIR)' -Recurse -Force }
