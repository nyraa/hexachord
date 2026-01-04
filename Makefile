CC = g++
CFLAGS = -Wall

LDFLAGS = -L./lib -lbass -lGL -lGLU -lglut -lm -lGLEW

BINDIR = bin
TARGET = $(BINDIR)/hexachord

# Collect sources: top-level .cpp and all .cpp under src/
SRCS := $(wildcard *.cpp) $(wildcard src/**/*.cpp) $(wildcard src/*.cpp)
OBJS := $(patsubst %.cpp,%.o,$(SRCS))

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS) | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BINDIR):
	mkdir -p $(BINDIR)

# Generic rule: compile .cpp -> .o
CPPFLAGS := -Iinclude

%.o: %.cpp
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)