CC = g++
CFLAGS = -Wall

LDFLAGS = -L./lib/linux64 -lbass -lGL -lGLU -lglut -lm -lGLEW


# Cross-compile (MinGW) settings for Windows .exe
CROSS_CC = x86_64-w64-mingw32-g++
CROSS_INCLUDES = -I/usr/local/x86_64-w64-mingw32/include
CROSS_LIBDIR = -L/usr/local/x86_64-w64-mingw32/lib -L./lib/win64
CROSS_CFLAGS = -DFREEGLUT_STATIC -DGLEW_STATIC
CROSS_LDFLAGS = -Wl,-Bstatic -lfreeglut_static -Wl,-Bdynamic -lbass -lopengl32 -lglu32 -lglew32 -lgdi32 -luser32 -lkernel32 -lwinmm -static-libgcc -static-libstdc++

# Output settings
BINDIR = bin
TARGET = $(BINDIR)/hexachord
WIN_TARGET = $(BINDIR)/hexachord.exe

# Collect sources: top-level .cpp and all .cpp under src/
SRCS := $(wildcard *.cpp) $(wildcard src/**/*.cpp) $(wildcard src/*.cpp)
OBJS := $(patsubst %.cpp,%.o,$(SRCS))

# Windows src and objects
WIN_OBJ = $(patsubst %.cpp,%_win.o,$(wildcard src/**/*.cpp) $(wildcard src/*.cpp))

.PHONY: all win clean run

all: $(TARGET)
win: $(WIN_TARGET)

$(TARGET): $(OBJS) | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BINDIR):
	mkdir -p $(BINDIR)

# Generic rule: compile .cpp -> .o
CPPFLAGS := -Iinclude

%.o: %.cpp
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# Pattern rule to produce Windows object filenames with _win.o suffix
%_win.o: %.cpp
	$(CROSS_CC) $(CFLAGS) $(CPPFLAGS) $(CROSS_CFLAGS) $(CROSS_INCLUDES) -mcmodel=large -c $< -o $@

$(WIN_TARGET): $(WIN_OBJ) | $(BINDIR)
	$(CROSS_CC) $(CFLAGS) $(CPPFLAGS) $(CROSS_CFLAGS) $(CROSS_INCLUDES) -mcmodel=large -o $@ $(WIN_OBJ) $(CROSS_LIBDIR) $(CROSS_LDFLAGS)

clean:
	rm -f $(OBJS) $(WIN_OBJ) $(TARGET) $(WIN_TARGET)

run: $(TARGET)
	./$(TARGET)