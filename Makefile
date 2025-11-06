CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2

TARGET := lab10
OBJS := main.o numstr.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

main.o: main.cpp numstr.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp

numstr.o: numstr.cpp numstr.hpp
	$(CXX) $(CXXFLAGS) -c numstr.cpp

run: $(TARGET)
	@if [ -z "$(FILE)" ]; then \
		echo "Usage: make run FILE=<path-to-test-cases>"; \
	else \
		./$(TARGET) $(FILE); \
	fi

clean:
	rm -f $(TARGET) $(OBJS)
