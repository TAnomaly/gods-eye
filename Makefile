export PKG_CONFIG_PATH := /usr/local/lib/pkgconfig:$(PKG_CONFIG_PATH)

CC := gcc
CFLAGS := -Wall -Wextra -O2 -std=c99 -I/usr/local/include/SDL3 `pkg-config --cflags sdl3`
LDFLAGS := `pkg-config --libs sdl3` -lm

# Original SDL3 game
TARGET1 := gods_eye_game_sdl3
SRC1 := gods_eye_game_sdl3.c

# Enhanced stunning version
TARGET2 := gods_eye_game_stunning
SRC2 := gods_eye_game_stunning.c

# ULTIMATE NEXT-GEN EDITION
TARGET3 := gods_eye_ultimate
SRC3 := gods_eye_ultimate.c

all: $(TARGET1) $(TARGET2) $(TARGET3)

$(TARGET1): $(SRC1)
	$(CC) $(CFLAGS) -o $(TARGET1) $(SRC1) $(LDFLAGS)

$(TARGET2): $(SRC2)
	$(CC) $(CFLAGS) -o $(TARGET2) $(SRC2) $(LDFLAGS)

$(TARGET3): $(SRC3)
	$(CC) $(CFLAGS) -o $(TARGET3) $(SRC3) $(LDFLAGS)

clean:
	rm -f $(TARGET1) $(TARGET2) $(TARGET3) gods_eye_game

install-deps:
	sudo apt-get install libsdl3-dev

run-ultimate: $(TARGET3)
	./$(TARGET3)

run: $(TARGET3)
	./$(TARGET3)

run-stunning: $(TARGET2)
	./$(TARGET2)

run-basic: $(TARGET1)
	./$(TARGET1)