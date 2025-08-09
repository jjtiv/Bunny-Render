CXX := g++
CXXFLAGS := -Wall -Wextra -O2 -std=c++17 -I /usr/local/include/eigen3

TARGET := smooth

SRCS := proj4.cpp io.cpp
OBJS := $(SRCS:.cpp=.o)

all: $(TARGET)


$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -f $(OBJS) $(TARGET)

