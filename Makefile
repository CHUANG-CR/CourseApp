CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Isrc

BUILD_DIR := build
TARGET := $(BUILD_DIR)/CourseApp

SRCS := \
	src/main.cpp \
	src/person/Person.cpp \
	src/student/Student.cpp \
	src/teacher/Teacher.cpp \
	src/course/Course.cpp \
	src/record/Record.cpp \
	src/utils/Utility.cpp

OBJS := $(patsubst src/%.cpp,$(BUILD_DIR)/obj/%.o,$(SRCS))

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
