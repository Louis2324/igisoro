
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
CPPFLAGS = -Iinclude

TARGET = igisoro.exe

SRC = src/main.cpp \
      src/board.cpp \
      src/player.cpp \
      src/movement.cpp \
      src/capture.cpp

HEADERS = include/board.h \
          include/player.h \
          include/movement.h \
          include/capture.h

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	del /Q $(TARGET) 2>NUL

.PHONY: all run clean
