# Makefile for Rectangle Manipulation System
# Author: Maria Sarabando
# Project: Advanced Rectangle Management with Gravity Physics

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic -g
LDFLAGS = 
TARGET = rectangle-system
SRCDIR = .
OBJDIR = obj
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Colors for output
GREEN = \033[0;32m
BLUE = \033[0;34m
RED = \033[0;31m
NC = \033[0m # No Color

# Default target
.PHONY: all clean run test debug release install uninstall help

all: $(TARGET)
	@echo "$(GREEN)✓ Build completed successfully!$(NC)"

# Create object directory if it doesn't exist
$(OBJDIR):
	@mkdir -p $(OBJDIR)
	@echo "$(BLUE)📁 Created object directory$(NC)"

# Compile object files
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	@echo "$(BLUE)🔨 Compiling $<$(NC)"
	@$(CC) $(CFLAGS) -c $< -o $@

# Link the final executable
$(TARGET): $(OBJECTS)
	@echo "$(BLUE)🔗 Linking $(TARGET)$(NC)"
	@$(CC) $(OBJECTS) $(LDFLAGS) -o $(TARGET)

# Development build with debug symbols
debug: CFLAGS += -DDEBUG -O0
debug: $(TARGET)
	@echo "$(GREEN)🐛 Debug build completed$(NC)"

# Release build with optimizations
release: CFLAGS += -O2 -DNDEBUG
release: clean $(TARGET)
	@echo "$(GREEN)🚀 Release build completed$(NC)"

# Run the program
run: $(TARGET)
	@echo "$(GREEN)▶️  Running Rectangle System...$(NC)"
	@./$(TARGET)

# Run unit tests automatically
test: $(TARGET)
	@echo "$(GREEN)🧪 Running automated unit tests...$(NC)"
	@echo "3" | ./$(TARGET)

# Run with Valgrind for memory checking (if available)
memcheck: $(TARGET)
	@which valgrind > /dev/null 2>&1 && \
		echo "$(GREEN)🔍 Running memory check...$(NC)" && \
		valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) || \
		echo "$(RED)⚠️  Valgrind not available$(NC)"

# Static analysis with cppcheck (if available)
analyze: 
	@which cppcheck > /dev/null 2>&1 && \
		echo "$(GREEN)🔬 Running static analysis...$(NC)" && \
		cppcheck --enable=all --std=c99 $(SRCDIR)/*.c || \
		echo "$(RED)⚠️  cppcheck not available$(NC)"

# Generate documentation (if doxygen available)
docs:
	@which doxygen > /dev/null 2>&1 && \
		echo "$(GREEN)📚 Generating documentation...$(NC)" && \
		doxygen || \
		echo "$(RED)⚠️  Doxygen not available - install to generate docs$(NC)"

# Install to system (requires sudo)
install: release
	@echo "$(GREEN)📦 Installing to /usr/local/bin...$(NC)"
	@sudo cp $(TARGET) /usr/local/bin/
	@echo "$(GREEN)✓ Installation complete$(NC)"

# Uninstall from system
uninstall:
	@echo "$(GREEN)🗑️  Removing from /usr/local/bin...$(NC)"
	@sudo rm -f /usr/local/bin/$(TARGET)
	@echo "$(GREEN)✓ Uninstallation complete$(NC)"

# Clean build artifacts
clean:
	@echo "$(GREEN)🧹 Cleaning build artifacts...$(NC)"
	@rm -rf $(OBJDIR) $(TARGET)
	@echo "$(GREEN)✓ Clean completed$(NC)"

# Show project information
info:
	@echo "$(BLUE)════════════════════════════════════════$(NC)"
	@echo "$(BLUE)    Rectangle Manipulation System$(NC)"
	@echo "$(BLUE)════════════════════════════════════════$(NC)"
	@echo "Target: $(TARGET)"
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Sources: $(SOURCES)"
	@echo "Objects: $(OBJECTS)"
	@echo "$(BLUE)════════════════════════════════════════$(NC)"

# Help target
help:
	@echo "$(BLUE)Available targets:$(NC)"
	@echo "  $(GREEN)all$(NC)       - Build the project (default)"
	@echo "  $(GREEN)debug$(NC)     - Build with debug symbols"
	@echo "  $(GREEN)release$(NC)   - Build optimized release version"
	@echo "  $(GREEN)run$(NC)       - Build and run the program"
	@echo "  $(GREEN)test$(NC)      - Run automated unit tests"
	@echo "  $(GREEN)memcheck$(NC)  - Run with Valgrind memory checking"
	@echo "  $(GREEN)analyze$(NC)   - Run static code analysis"
	@echo "  $(GREEN)docs$(NC)      - Generate documentation"
	@echo "  $(GREEN)clean$(NC)     - Remove build artifacts"
	@echo "  $(GREEN)install$(NC)   - Install to system (requires sudo)"
	@echo "  $(GREEN)uninstall$(NC) - Remove from system"
	@echo "  $(GREEN)info$(NC)      - Show project information"
	@echo "  $(GREEN)help$(NC)      - Show this help message"

# Dependency tracking (advanced feature)
-include $(OBJECTS:.o=.d)

$(OBJDIR)/%.d: $(SRCDIR)/%.c | $(OBJDIR)
	@$(CC) -MM -MT $(@:.d=.o) $(CFLAGS) $< > $@