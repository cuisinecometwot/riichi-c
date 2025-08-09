CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LIBS = -lncurses
TARGET = riichi_mahjong
SOURCES = src/main.c src/game.c src/tiles.c src/player.c src/ai.c src/ui.c src/rules.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

install-deps:
	sudo apt-get update
	sudo apt-get install -y libncurses5-dev libncursesw5-dev 