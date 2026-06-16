CC := cc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Iinclude
SRC := src/main.c src/arena.c
OUT := bin/arena_demo

.PHONY: all run clean

all: $(OUT)

$(OUT): $(SRC)
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run: $(OUT)
	./$(OUT)

clean:
	rm -rf bin
