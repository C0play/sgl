CC := gcc
CXX := g++
CPPFLAGS := -Isrc -Ilibs -DGLFW_INCLUDE_NONE -MMD -MP
CFLAGS :=
CXXFLAGS := -std=c++23 -std=c++2c
LDLIBS := -lGL -lglfw

RUN_GOAL := $(word 2,$(MAKECMDGOALS))
ENTRY := $(if $(and $(filter run,$(firstword $(MAKECMDGOALS))),$(RUN_GOAL)),$(patsubst ./%,%,$(RUN_GOAL)),example/main.cpp)
TARGET := build/$(basename $(ENTRY))

SRCS_CPP := $(shell find src libs -type f -name '*.cpp' 2>/dev/null)
SRCS_C   := $(shell find src libs -type f -name '*.c' 2>/dev/null)

OBJS := $(SRCS_CPP:%.cpp=build/%.o) $(SRCS_C:%.c=build/%.o)
ENTRY_OBJ := build/$(ENTRY:.cpp=.o)
DEPS := $(OBJS:.o=.d) $(ENTRY_OBJ:.o=.d)

$(TARGET): $(OBJS) $(ENTRY_OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $^ -o $@ $(LDLIBS)

build/%.o: $(CURDIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/%.o: $(CURDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

ifneq ($(and $(filter run,$(firstword $(MAKECMDGOALS))),$(RUN_GOAL)),)
.PHONY: $(RUN_GOAL)
$(RUN_GOAL):
	@:
endif

clean:
	rm -rf build

-include $(DEPS)

.PHONY: run clean
