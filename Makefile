# SPDX-License-Identifier: MIT
#
# Build configuration for [Naziv Projekta]
# Tested environment:
#   OS:       Fedora 45 (Linux)
#   Compiler: g++ (GCC) 16.2.1 20261029 (Red Hat 16.2.1-3)
#   Library:  wxWidgets 3.2
#
CXX = g++
CXXFLAGS = -std=c++17 -Wall -I$(INC_DIR) $(shell wx-config --cxxflags --static) \
			$(shell pkg-config --cflags gtk+-3.0 --static) -MMD -MP
LDFLAGS = $(shell wx-config --libs)

SRC_DIR = src
OBJ_DIR = obj
RES_DIR = res
INC_DIR = include

RESOURCES = $(INC_DIR)/ic_error_data.h \
			$(INC_DIR)/ic_exclamation_data.h \
			$(INC_DIR)/ic_info_data.h \
			$(INC_DIR)/ic_question_data.h \
			$(INC_DIR)/new_folder_data.h \
			$(INC_DIR)/tragac_data.h

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS_FROM_SRCS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))
DEPS = $(OBJS_FROM_SRCS:.o=.d)

all: directories $(RESOURCES) $(OBJS_FROM_SRCS)

directories:
	@mkdir -p $(OBJ_DIR) $(INC_DIR)

$(INC_DIR)/%_data.h: $(RES_DIR)/%.png | directories
	(cd $(RES_DIR) && xxd -i $(notdir $<)) | sed 's/^unsigned /static unsigned /' > $@

$(INC_DIR)/%_data.h: $(RES_DIR)/%.gif | directories
	(cd $(RES_DIR) && xxd -i $(notdir $<)) | sed 's/^unsigned /static unsigned /' > $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(RESOURCES) | directories
	$(CXX) $(CXXFLAGS) -O2 -c $< -o $@
	strip --strip-debug $@

clean:
	rm -f $(OBJS_FROM_SRCS) $(DEPS) $(RESOURCES)

-include $(DEPS)

.PHONY: all clean directories
