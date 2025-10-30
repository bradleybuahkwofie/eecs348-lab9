# EECS 348 - Lab 9 (C++) Matrix Operations
CXX      := g++
CXXFLAGS := -Wall -Wextra -O2 -std=c++17
TARGET   := Lab9
SRC      := Lab9.cpp

# --- OS-specific settings ---
ifeq ($(OS),Windows_NT)
  EXEEXT := .exe
  RM     := del /Q
  RUN    := .\$(TARGET)$(EXEEXT)
else
  EXEEXT :=
  RM     := rm -f
  RUN    := ./$(TARGET)
endif

# --- Default build ---
all: $(TARGET)$(EXEEXT)

$(TARGET)$(EXEEXT): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

# --- Run (interactive prompt for filename) ---
run: all
	$(RUN)

# --- Run with a file argument (e.g., matrices.txt) ---
run-file: all
	$(RUN) matrices.txt

# --- Debug build (no optimization, symbols) ---
debug: CXXFLAGS := -Wall -Wextra -g -O0 -std=c++17
debug: clean all

# --- Clean artifacts ---
clean:
	-$(RM) $(TARGET)$(EXEEXT)

.PHONY: all run run-file debug clean
