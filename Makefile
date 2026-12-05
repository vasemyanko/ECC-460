
CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

TARGET = ecc
SOURCES = main.cpp ecc.cpp tests.cpp
HEADERS = ecc.h tests.h

.PHONY: all run test benchmark clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	./$(TARGET) --test

benchmark: $(TARGET)
	./$(TARGET) --benchmark

clean:
	rm -f $(TARGET)
