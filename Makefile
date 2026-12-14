ifeq ($(OS),Windows_NT)
	CXX = g++
	CXXFLAGS = -std=c++1z -Wall -Wextra -Wpedantic -O3 -Iinclude
	EXE = .exe
	MKDIR_BUILD = if not exist build mkdir build
	RM_BUILD = if exist build rmdir /s /q build
	RUN_PREFIX =
else
	CXX = clang++
	CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -O3 -Iinclude
	EXE =
	MKDIR_BUILD = mkdir -p build
	RM_BUILD = rm -rf build
	RUN_PREFIX = ./
endif

SRC = src/OrderBook.cpp
OBJ = build/OrderBook.o
DEMO = build/lob_demo$(EXE)
TESTS = build/test_order_book$(EXE)

all: $(DEMO) $(TESTS)

build:
	$(MKDIR_BUILD)

$(OBJ): $(SRC) | build
	$(CXX) $(CXXFLAGS) -c $(SRC) -o $(OBJ)

$(DEMO): src/main.cpp $(OBJ) | build
	$(CXX) $(CXXFLAGS) src/main.cpp $(OBJ) -o $(DEMO)

$(TESTS): tests/test_order_book.cpp $(OBJ) | build
	$(CXX) $(CXXFLAGS) tests/test_order_book.cpp $(OBJ) -o $(TESTS)

run-tests: $(TESTS)
	$(RUN_PREFIX)$(TESTS)

run-demo: $(DEMO)
	$(RUN_PREFIX)$(DEMO)

clean:
	$(RM_BUILD)

.PHONY: all clean run-tests run-demo
