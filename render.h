#ifndef RENDER_H
#define RENDER_H

#include <SDL.h>
#include "body.h"

#define WINDOW_WIDTH 1920
#define WINDOW_HEIGHT 1080
#define TRAIL_FADE 240  // Alpha fade for trails (higher = slower fade)

typedef struct {
    SDL_Renderer* renderer;
    SDL_Texture* trail_texture;
    double camera_x, camera_y;
    double zoom;
    double target_zoom;
} RenderContext;

// Initialization and cleanup
int render_init(RenderContext* ctx, SDL_Window* window);
void render_cleanup(RenderContext* ctx);

// Rendering functions
void render_clear_trails(RenderContext* ctx);
void render_fade_trails(RenderContext* ctx);
void render_starfield(RenderContext* ctx);
void render_body(RenderContext* ctx, Body* body);
void render_bodies(RenderContext* ctx, Body* bodies, int count);
void render_ui(RenderContext* ctx, double ke, double pe, int body_count, int paused);
void render_velocity_line(RenderContext* ctx, int x1, int y1, int x2, int y2);
void render_present(RenderContext* ctx);

// Camera functions
void screen_to_world(RenderContext* ctx, int sx, int sy, double* wx, double* wy);
void world_to_screen(RenderContext* ctx, double wx, double wy, int* sx, int* sy);

#endif
