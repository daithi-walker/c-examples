/**
 * @file   main.c
 * @brief  SDL2 bouncing ball — a minimal interactive graphics program.
 *
 * Opens an 800×600 window and animates a filled red circle bouncing off
 * the walls at a fixed velocity. The window is closed by pressing the
 * OS close button or Cmd+Q.
 *
 * This example demonstrates the fundamental structure of a real-time
 * graphics/game program:
 *   1. Initialisation — create window and GPU-accelerated renderer.
 *   2. Game loop      — poll events, update state, draw, sleep.
 *   3. Teardown       — destroy resources and quit cleanly.
 *
 * @section concepts Concepts Demonstrated
 * - SDL2 window and renderer lifecycle.
 * - Event-driven quit handling via SDL_PollEvent.
 * - Frame-rate control with SDL_Delay (~60 fps at 16 ms/frame).
 * - Drawing a filled circle without a built-in primitive (scanline fill).
 * - AABB (axis-aligned bounding box) wall collision via velocity negation.
 *
 * @section physics Ball Physics
 * Position is updated each frame: x += vx, y += vy.
 * When the ball edge hits a wall the corresponding velocity component
 * is negated (elastic reflection, no energy loss).
 *
 * @section deps Dependencies
 * - SDL2: `brew install sdl2`
 *
 * @section compile Compile
 * @code
 *   make
 *   # or manually:
 *   clang -Wall -std=c11 main.c -o bounce \
 *     -I/opt/homebrew/Cellar/sdl2-compat/2.32.70/include \
 *     -L/opt/homebrew/Cellar/sdl2-compat/2.32.70/lib -lSDL2 -lm \
 *     -Wl,-framework,Cocoa
 * @endcode
 *
 * @section nextsteps Next Steps
 * - Add gravity (vy += gravity each frame, dampen on floor bounce).
 * - Add multiple balls with ball-ball collision detection.
 * - Add keyboard controls to spawn or drag balls.
 */

#include <SDL2/SDL.h>
#include <math.h>
#include "physics.h"

#define WIDTH  800
#define HEIGHT 600
#define RADIUS 30

/**
 * @brief  Draw a filled circle using horizontal scanlines.
 *
 * SDL2 has no built-in filled-circle primitive. For each row dy from
 * -RADIUS to +RADIUS we compute the half-width dx from the Pythagorean
 * theorem and draw a horizontal line spanning the full chord.
 *
 * @param renderer  Active SDL renderer to draw into.
 * @param cx        Centre x position (pixels).
 * @param cy        Centre y position (pixels).
 * @param r         Radius in pixels (must be > 0).
 */
static void draw_filled_circle(SDL_Renderer *renderer, int cx, int cy, int r) {
    for (int dy = -r; dy <= r; dy++) {
        int dx = (int)sqrt((double)(r * r - dy * dy));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}


/**
 * @brief  Program entry point.
 * @return 0 on clean exit, 1 if SDL2 initialisation fails.
 */
int main(void) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;

    SDL_Window   *window   = SDL_CreateWindow("Bounce",
                                SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    float x = WIDTH / 2.0f, y = HEIGHT / 2.0f;
    float vx = 4.0f, vy = 3.0f;

    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event))
            if (event.type == SDL_QUIT) running = 0;

        update_ball(&x, &y, &vx, &vy, RADIUS, WIDTH, HEIGHT);

        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);
        draw_filled_circle(renderer, (int)x, (int)y, RADIUS);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
