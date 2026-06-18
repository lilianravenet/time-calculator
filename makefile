CXX = g++
CXXFLAGS = -Wall -std=c++17
TARGET = timecalc
SOURCES = main.cpp string_utils.cpp time_math.cpp display.cpp
OBJECTS = $(SOURCES:.cpp=.o)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET) -b 09:30:00 -e 17:45:30