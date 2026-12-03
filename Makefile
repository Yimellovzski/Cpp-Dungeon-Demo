# Compiler and Linker configurations
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS = -lncurses

# Files and Folders
SRCS = src/main.cpp src/game.cpp src/ui.cpp
OBJS = $(SRCS:.cpp=.o)
EXEC = cya_game

# Default target runs when you just type 'make'
all: $(EXEC)

# Rule to link the object files into the final executable
# NOTE: The indented lines MUST start with a TAB character, not spaces!
$(EXEC): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

# Rule to compile each .cpp file into an .o (object) file
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Utility rule to clean up compiled files
clean:
	rm -f $(OBJS) $(EXEC)

# Utility rule to run the game immediately after building
run: $(EXEC)
	./$(EXEC)
