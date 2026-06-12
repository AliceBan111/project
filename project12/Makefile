CXX := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -O2
TARGET := barrier_pricer
SOURCES := $(wildcard *.cpp)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
