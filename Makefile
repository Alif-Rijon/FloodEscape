# Flood Escape: Last Rooftop  --  "make" builds the game, "make clean" removes it.
CXX      = g++
CXXFLAGS = -Wall -O2 -Iinclude
SRC      = $(wildcard src/*.cpp)

ifeq ($(OS),Windows_NT)
    TARGET = FloodEscape.exe
    LIBS   = -lfreeglut -lopengl32 -lglu32
else
    TARGET = FloodEscape
    LIBS   = -lglut -lGLU -lGL
endif

$(TARGET): $(SRC) include/common.h
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)
