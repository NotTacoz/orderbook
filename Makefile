CXX = g++
CXXFLAGS = -std=c++20 -O3 -march=native -Wall -Wextra

# Target binary name
TARGET = orderbook

# Source files
SRCS = main.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
