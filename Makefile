CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

TARGET = igisoro
SRC = src/main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	del /Q $(TARGET).exe 2>NUL

.PHONY: all run clean