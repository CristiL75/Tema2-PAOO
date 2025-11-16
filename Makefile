# Makefile for Restaurant Reservation System
# Demonstrates Effective C++ Item 4: Object Initialization

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -I include
DEBUGFLAGS = -g -DDEBUG
RELEASEFLAGS = -O2 -DNDEBUG

# Directories
SRCDIR = src
INCDIR = include
BUILDDIR = build
OBJDIR = $(BUILDDIR)/obj

# Target executable
TARGET = restaurant_reservation_system
DEBUG_TARGET = $(TARGET)_debug

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
DEBUG_OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%_debug.o)

# Header files
HEADERS = $(wildcard $(INCDIR)/*.h)

# Default target
all: release

# Release build
release: CXXFLAGS += $(RELEASEFLAGS)
release: $(BUILDDIR)/$(TARGET)

# Debug build
debug: CXXFLAGS += $(DEBUGFLAGS)
debug: $(BUILDDIR)/$(DEBUG_TARGET)

# Create release executable
$(BUILDDIR)/$(TARGET): $(OBJECTS) | $(BUILDDIR)
	$(CXX) $(OBJECTS) -o $@
	@echo "Release build completed: $@"

# Create debug executable
$(BUILDDIR)/$(DEBUG_TARGET): $(DEBUG_OBJECTS) | $(BUILDDIR)
	$(CXX) $(DEBUG_OBJECTS) -o $@
	@echo "Debug build completed: $@"

# Compile release object files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp $(HEADERS) | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile debug object files
$(OBJDIR)/%_debug.o: $(SRCDIR)/%.cpp $(HEADERS) | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create directories
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(OBJDIR):
	mkdir -p $(OBJDIR)

# Run the program
run: release
	./$(BUILDDIR)/$(TARGET)

# Run debug version
run-debug: debug
	./$(BUILDDIR)/$(DEBUG_TARGET)

# Clean build files
clean:
	rm -rf $(BUILDDIR)
	@echo "Build files cleaned"

# Show help
help:
	@echo "Available targets:"
	@echo "  all         - Build release version (default)"
	@echo "  release     - Build optimized release version"
	@echo "  debug       - Build debug version with debug symbols"
	@echo "  run         - Build and run release version"
	@echo "  run-debug   - Build and run debug version"
	@echo "  clean       - Remove all build files"
	@echo "  help        - Show this help message"

# Check code style (requires clang-format)
format:
	@if command -v clang-format >/dev/null 2>&1; then \
		find $(SRCDIR) $(INCDIR) -name "*.cpp" -o -name "*.h" | xargs clang-format -i; \
		echo "Code formatted"; \
	else \
		echo "clang-format not found, skipping formatting"; \
	fi

# Static analysis (requires cppcheck)
check:
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --enable=all --std=c++17 -I $(INCDIR) $(SRCDIR); \
	else \
		echo "cppcheck not found, skipping static analysis"; \
	fi

# Print build information
info:
	@echo "Restaurant Reservation System Build Information:"
	@echo "  Compiler: $(CXX)"
	@echo "  C++ Standard: C++17"
	@echo "  Include Directory: $(INCDIR)"
	@echo "  Source Directory: $(SRCDIR)"
	@echo "  Build Directory: $(BUILDDIR)"
	@echo "  Release Target: $(BUILDDIR)/$(TARGET)"
	@echo "  Debug Target: $(BUILDDIR)/$(DEBUG_TARGET)"
	@echo "  Source Files: $(SOURCES)"

# Mark targets as phony
.PHONY: all release debug run run-debug clean help format check info