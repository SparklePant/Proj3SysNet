CXX = g++
CXXFLAGS = -g -Wall -std=c++11 -O0

TARGET = matrix
SOURCE = matrix.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

.PHONY: all clean