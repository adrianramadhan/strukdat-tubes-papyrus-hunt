CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = papyrus
SRCS = main.cpp papyrus.cpp fitur.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp papyrus.h fitur.h
papyrus.o: papyrus.cpp papyrus.h
fitur.o: fitur.cpp fitur.h papyrus.h

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
