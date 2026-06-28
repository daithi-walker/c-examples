CC      = clang
CFLAGS  = -Wall -Wextra -std=c11 -g
UNITY   = ../lib/unity

SDL_INC = -I/opt/homebrew/Cellar/sdl2-compat/2.32.70/include
SDL_LIB = -L/opt/homebrew/Cellar/sdl2-compat/2.32.70/lib -lSDL2 -Wl,-framework,Cocoa

TARGET  = bounce
TEST    = test/test_bounce

.PHONY: all test clean

all: $(TARGET)

$(TARGET): main.c physics.c physics.h
	$(CC) $(CFLAGS) $(SDL_INC) main.c physics.c -o $(TARGET) $(SDL_LIB) -lm

# Tests compile without SDL2 — physics logic is isolated in physics.c
test: $(TEST)
	./$(TEST)

$(TEST): test/test_bounce.c physics.c physics.h $(UNITY)/unity.c
	$(CC) $(CFLAGS) -I$(UNITY) test/test_bounce.c physics.c $(UNITY)/unity.c -o $(TEST) -lm

clean:
	rm -f $(TARGET) $(TEST)
