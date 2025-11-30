# Educational Search Engine - Makefile

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -O2
INCLUDES = -Iinclude
SRCDIR = src
OBJDIR = obj

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

# Target executable
TARGET = search_engine

# Default target
all: $(OBJDIR) $(TARGET)

# Create object directory
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Link executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)
	@echo "Build complete: $(TARGET)"

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(OBJDIR) $(TARGET) index.dat
	@echo "Clean complete"

# Test target
test: $(TARGET)
	@echo "Running basic tests..."
	@# Check if executable was built
	@if [ -f $(TARGET) ]; then \
		echo "✓ Executable built successfully"; \
	else \
		echo "✗ Build failed"; \
		exit 1; \
	fi
	@# Display usage
	./$(TARGET)

# Phony targets
.PHONY: all clean test

# Dependencies (simplified - in production, use makedepend or similar)
$(OBJDIR)/main.o: include/search_engine.h include/crawler.h include/inverted_index.h include/trie.h
$(OBJDIR)/search_engine.o: include/search_engine.h include/inverted_index.h include/trie.h include/utils.h
$(OBJDIR)/crawler.o: include/crawler.h include/inverted_index.h include/trie.h include/utils.h
$(OBJDIR)/inverted_index.o: include/inverted_index.h
$(OBJDIR)/trie.o: include/trie.h
$(OBJDIR)/utils.o: include/utils.h
