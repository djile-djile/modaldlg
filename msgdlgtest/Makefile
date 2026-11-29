# SPDX-License-Identifier: MIT
#
# Build configuration for [Naziv Projekta]
# Tested environment:
#   OS:       Fedora 45 (Linux)
#   Compiler: g++ (GCC) 16.2.1 20261029 (Red Hat 16.2.1-3)
#   Library:  wxWidgets 3.2
#
CXX		= g++
INC_DIR = include
SRC_DIR = src
BIN_DIR = bin
OBJ_DIR = obj
RES_DIR = res
TARGET	= $(BIN_DIR)/msgdlgtest

RESOURCES = $(INC_DIR)/create_new_data.h \
			$(INC_DIR)/create_new_h_data.h \
			$(INC_DIR)/error_data.h \
			$(INC_DIR)/error_h_data.h \
			$(INC_DIR)/exclamation_mark_data.h \
			$(INC_DIR)/exclamation_mark_h_data.h \
			$(INC_DIR)/info_with_a_checkbox_data.h \
			$(INC_DIR)/info_with_a_checkbox_h_data.h \
			$(INC_DIR)/info_data.h \
			$(INC_DIR)/info_h_data.h \
			$(INC_DIR)/question_mark_with_a_checkbox_data.h \
			$(INC_DIR)/question_mark_with_a_checkbox_h_data.h \
			$(INC_DIR)/question_mark_data.h \
			$(INC_DIR)/question_mark_h_data.h \
			$(INC_DIR)/search_data.h \
			$(INC_DIR)/search_h_data.h

# Automatic detection of all .cpp files in src/
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
# Creates a list of .o files that should be created from those .cpp files
OBJS_FROM_SRCS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))
# Manual definition of external (portable) objects brought from the side
# This ensures that Makefile knows about them even if the folder is empty before starting
EXISTING_OBJS = $(OBJ_DIR)/msgdlg.o
# It merges them all into one link list
OBJS = $(sort $(OBJS_FROM_SRCS) $(EXISTING_OBJS))
DEPS = $(OBJS_FROM_SRCS:.o=.d)

# --static ensures that the application does not depend on the version of the wx library on another system
CXXFLAGS = $(shell wx-config --cxxflags --static) -I$(INC_DIR) -MMD -MP
LDFLAGS  = $(shell wx-config --libs --static)
OPT      = -O2 -s

all: directories $(TARGET)

# Creating necessary folders if they have not been created
directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR) $(INC_DIR)

# Linking - LDFLAGS always at the end for static linking
$(TARGET): $(RESOURCES) $(OBJS)
	@echo "🔗 Linking: $@"
	$(CXX) $(OBJS) $(OPT) -o $(TARGET) $(LDFLAGS)

# Compiling objects
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | directories
	@echo "🔨 Compiling: $<"
	$(CXX) $(CXXFLAGS) $(OPT) -c $< -o $@

# Template rule to automatically generate all .h files from .png images
$(INC_DIR)/%_data.h: $(RES_DIR)/%.png | directories
	@echo "📦 Resource packaging (png): $<"
	xxd -i $< | sed 's/^unsigned /static unsigned /' > $@

# Explicit resource links (in case the names differ)
$(INC_DIR)/create_new_data.h: $(RES_DIR)/create_new.png
$(INC_DIR)/create_new_h_data.h: $(RES_DIR)/create_new_h.png
$(INC_DIR)/error_data.h: $(RES_DIR)/error.png
$(INC_DIR)/error_h_data.h: $(RES_DIR)/error_h.png
$(INC_DIR)/exclamation_mark_data.h: $(RES_DIR)/exclamation_mark.png
$(INC_DIR)/exclamation_mark_h_data.h: $(RES_DIR)/exclamation_mark_h.png
$(INC_DIR)/info_with_a_checkbox_data.h: $(RES_DIR)/info_with_a_checkbox.png
$(INC_DIR)/info_with_a_checkbox_h_data.h: $(RES_DIR)/info_with_a_checkbox_h.png
$(INC_DIR)/info_data.h: $(RES_DIR)/info.png
$(INC_DIR)/info_h_data.h: $(RES_DIR)/info_h.png
$(INC_DIR)/question_mark_with_a_checkbox_data.h: $(RES_DIR)/question_mark_with_a_checkbox.png
$(INC_DIR)/question_mark_with_a_checkbox_h_data.h: $(RES_DIR)/question_mark_with_a_checkbox_h.png
$(INC_DIR)/question_mark_data.h: $(RES_DIR)/question_mark.png
$(INC_DIR)/question_mark_h_data.h: $(RES_DIR)/question_mark_h.png
$(INC_DIR)/search_data.h: $(RES_DIR)/search.png
$(INC_DIR)/search_h_data.h: $(RES_DIR)/search_h.png

-include $(DEPS)

clean:
	@echo "🧹 Cleaning generated files..."
	# 1. It only deletes .o files that are created from .cpp files
	rm -f $(OBJS_FROM_SRCS)
	# 2. Deletes .d dependency files belonging to .cpp files
	rm -f $(OBJS_FROM_SRCS:.o=.d)
	# 3. Deletes only the generated .h files from the resource
	rm -f $(RESOURCES)
	# 4. Deletes only the final executable
	rm -f $(TARGET)
	@echo "✨ Cleaned up. External objects and source headers are preserved."

.PHONY: all clean directories