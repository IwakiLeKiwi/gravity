CC = g++
CFLAGS = -I./include -L./lib

TARGET = build/gravity.exe
LIB = -lGLEW32 -lopengl32 -lglfw3 -lgdi32

SOURCES = src/main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) ${LIB} -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all

.PHONY: all clean rebuild