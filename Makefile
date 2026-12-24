CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g
SOURCES := $(wildcard *.cpp)
OBJECTS := $(SOURCES:.cpp=.o)
TARGET := gestion_parc
ifeq ($(OS),Windows_NT)
TARGET := gestion_parc.exe
endif

.PHONY: all run test clean
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	./$(TARGET) --test

clean:
ifeq ($(OS),Windows_NT)
	cmd /C del /Q $(OBJECTS) $(OBJECTS:.o=.d) $(TARGET)
else
	$(RM) $(OBJECTS) $(OBJECTS:.o=.d) $(TARGET)
endif
