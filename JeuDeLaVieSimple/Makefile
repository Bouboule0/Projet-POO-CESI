CXX := clang++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS += -Iinclude $(shell pkg-config --cflags sfml-graphics 2>/dev/null)
SFML_LIBS ?= $(shell pkg-config --libs sfml-graphics 2>/dev/null || \
	echo "-lsfml-graphics -lsfml-window -lsfml-system")

SOURCES := $(shell find src -type f -name '*.cpp' -print)
HEADERS := $(shell find include -type f -name '*.hpp' -print)
TARGET := jeu-de-la-vie

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@ $(SFML_LIBS)

clean:
	rm -f $(TARGET)
