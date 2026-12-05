CC := gcc
CXX := g++
CPPFLAGS := -Isrc -Ilibs -DGLFW_INCLUDE_NONE -MMD -MP
CFLAGS :=
CXXFLAGS := -std=c++23
LDLIBS := -lGL -lglfw

TARGET := build/engine

SRCS_CPP := $(shell find src example libs -type f -name '*.cpp' 2>/dev/null)
SRCS_C   := $(shell find src example libs -type f -name '*.c' 2>/dev/null)

OBJS := $(SRCS_CPP:%.cpp=build/%.o) $(SRCS_C:%.c=build/%.o)
DEPS := $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	$(CXX) $^ -o $@ $(LDLIBS)

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -rf build

-include $(DEPS)

.PHONY: run clean
