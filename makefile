TARGET = aphelion
SOURCE = Aphelion.c

CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2
LIBS = -lraylib -llua -lm -ldl -lpthread

UNAME := $(shell uname -s)
ifeq ($(UNAME),Linux)
    LIBS += -lGL -lX11
endif
ifeq ($(UNAME),Darwin)
    LIBS += -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
endif

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET) $(LIBS)

debug: CFLAGS += -g -DDEBUG -O0
debug: $(TARGET)

clean:
	rm -f $(TARGET)

install: $(TARGET)
	sudo cp $(TARGET) /usr/local/bin/

uninstall:
	sudo rm -f /usr/local/bin/$(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all debug clean install uninstall run