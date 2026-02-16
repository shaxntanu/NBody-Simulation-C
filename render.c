#include "render.h"
#include <math.h>
#include <stdio.h>

// Initialize rendering context
int render_init(RenderContext* ctx, SDL_Window* window) {
    ctx->renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ctx->renderer) {
        return 0;
    }
    
    // Create texture for motion trails
    ctx->trail_texture = SDL_CreateTexture(ctx->renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        WINDOW_WIDTH, WINDOW_HEIGHT);
    
    if (!ctx->trail_texture) {
        return 0;
    }
    
    SDL_SetTextureBlendMode(ctx->trail_texture, SDL_BLENDMODE_BLEND);
    
    ctx->camera_x = WINDOW_WIDTH / 2.0;
    ctx->camera_y = WINDOW_HEIGHT / 2.0;
    ctx->zoom = 1.0;
    ctx->target_zoom = 1.0;
    
    // Clear trail texture
    SDL_SetRenderTarget(ctx->renderer, ctx->trail_texture);
    SDL_SetRenderDrawColor(ctx->renderer, 0, 0, 0, 255);
    SDL_RenderClear(ctx->renderer);
    SDL_SetRenderTarget(ctx->renderer, NULL);
    
    return 1;
}

void render_cleanup(RenderContext* ctx) {
    if (ctx->trail_texture) {
        SDL_DestroyTexture(ctx->trail_texture);
    }
    if (ctx->renderer) {
        SDL_DestroyRenderer(ctx->renderer);
    }
}

void render_clear_trails(RenderContext* ctx) {
    SDL_SetRenderTarget(ctx->renderer, ctx->trail_texture);
    SDL_SetRenderDrawColor(ctx->renderer, 0, 0, 0, 255);
    SDL_RenderClear(ctx->renderer);
    SDL_SetRenderTarget(ctx->renderer, NULL);
}

// Fade trails by drawing semi-transparent black rectangle
void render_fade_trails(RenderContext* ctx) {
    SDL_SetRenderTarget(ctx->renderer, ctx->trail_texture);
    SDL_SetRenderDrawBlendMode(ctx->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ctx->renderer, 0, 0, 0, 15);  // Slow fade
    SDL_RenderFillRect(ctx->renderer, NULL);
    SDL_SetRenderTarget(ctx->renderer, NULL);
}

// Render subtle starfield background
void render_starfield(RenderContext* ctx) {
    SDL_SetRenderDrawBlendMode(ctx->renderer, SDL_BLENDMODE_BLEND);
    
    // Static stars based on camera position
    int seed_x = (int)(ctx->camera_x / 100.0);
    int seed_y = (int)(ctx->camera_y / 100.0);
    
    for (int i = 0; i < 200; i++) {
        // Pseudo-random star positions
        int star_x = ((seed_x + i * 73) % WINDOW_WIDTH + WINDOW_WIDTH) % WINDOW_WIDTH;
        int star_y = ((seed_y + i * 131) % WINDOW_HEIGHT + WINDOW_HEIGHT) % WINDOW_HEIGHT;
        int brightness = 50 + (i * 37) % 100;
        
        SDL_SetRenderDrawColor(ctx->renderer, brightness, brightness, brightness, 100);
        SDL_RenderDrawPoint(ctx->renderer, star_x, star_y);
    }
}

// Convert screen coordinates to world coordinates
void screen_to_world(RenderContext* ctx, int sx, int sy, double* wx, double* wy) {
    *wx = (sx - WINDOW_WIDTH / 2.0) / ctx->zoom + ctx->camera_x;
    *wy = (sy - WINDOW_HEIGHT / 2.0) / ctx->zoom + ctx->camera_y;
}

// Convert world coordinates to screen coordinates
void world_to_screen(RenderContext* ctx, double wx, double wy, int* sx, int* sy) {
    *sx = (int)((wx - ctx->camera_x) * ctx->zoom + WINDOW_WIDTH / 2.0);
    *sy = (int)((wy - ctx->camera_y) * ctx->zoom + WINDOW_HEIGHT / 2.0);
}

// Render a body with glow effect
void render_body(RenderContext* ctx, Body* body) {
    int sx, sy;
    world_to_screen(ctx, body->x, body->y, &sx, &sy);
    
    // Calculate radius based on mass
    int radius = (int)(3.0 + log(body->mass + 1.0) * 2.0);
    if (radius < 2) radius = 2;
    if (radius > 30) radius = 30;
    
    // Draw glow layers (outer to inner)
    SDL_SetRenderDrawBlendMode(ctx->renderer, SDL_BLENDMODE_BLEND);
    
    for (int layer = 3; layer >= 0; layer--) {
        int r = radius + layer * 2;
        int alpha = 40 / (layer + 1);
        
        for (int y = -r; y <= r; y++) {
            for (int x = -r; x <= r; x++) {
                if (x * x + y * y <= r * r) {
                    SDL_SetRenderDrawColor(ctx->renderer,
                        body->color.r, body->color.g, body->color.b, alpha);
                    SDL_RenderDrawPoint(ctx->renderer, sx + x, sy + y);
                }
            }
        }
    }
    
    // Draw core
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                SDL_SetRenderDrawColor(ctx->renderer,
                    body->color.r, body->color.g, body->color.b, 255);
                SDL_RenderDrawPoint(ctx->renderer, sx + x, sy + y);
            }
        }
    }
}

// Render all bodies
void render_bodies(RenderContext* ctx, Body* bodies, int count) {
    // Render to trail texture first
    SDL_SetRenderTarget(ctx->renderer, ctx->trail_texture);
    
    for (int i = 0; i < count; i++) {
        render_body(ctx, &bodies[i]);
    }
    
    SDL_SetRenderTarget(ctx->renderer, NULL);
}

// Render UI overlay
void render_ui(RenderContext* ctx, double ke, double pe, int body_count, int paused) {
    // Simple text rendering using rectangles (SDL2 doesn't have built-in text)
    // In production, you'd use SDL_ttf
    
    char buffer[256];
    snprintf(buffer, sizeof(buffer), 
        "Bodies: %d | KE: %.2e | PE: %.2e | Total: %.2e | %s",
        body_count, ke, pe, ke + pe, paused ? "PAUSED" : "");
    
    // Draw semi-transparent background for text
    SDL_Rect bg_rect = {10, 10, 800, 30};
    SDL_SetRenderDrawBlendMode(ctx->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ctx->renderer, 0, 0, 0, 180);
    SDL_RenderFillRect(ctx->renderer, &bg_rect);
    
    // Note: For production quality, integrate SDL_ttf here
    // For now, the info is in the window title
}

// Render velocity vector line
void render_velocity_line(RenderContext* ctx, int x1, int y1, int x2, int y2) {
    SDL_SetRenderDrawColor(ctx->renderer, 255, 255, 0, 255);
    SDL_RenderDrawLine(ctx->renderer, x1, y1, x2, y2);
    
    // Draw arrowhead
    double angle = atan2(y2 - y1, x2 - x1);
    int arrow_len = 10;
    int ax1 = x2 - arrow_len * cos(angle - 0.5);
    int ay1 = y2 - arrow_len * sin(angle - 0.5);
    int ax2 = x2 - arrow_len * cos(angle + 0.5);
    int ay2 = y2 - arrow_len * sin(angle + 0.5);
    
    SDL_RenderDrawLine(ctx->renderer, x2, y2, ax1, ay1);
    SDL_RenderDrawLine(ctx->renderer, x2, y2, ax2, ay2);
}

// Present final frame
void render_present(RenderContext* ctx) {
    // Draw black background
    SDL_SetRenderDrawColor(ctx->renderer, 0, 0, 0, 255);
    SDL_RenderClear(ctx->renderer);
    
    // Draw starfield
    render_starfield(ctx);
    
    // Draw trails
    SDL_RenderCopy(ctx->renderer, ctx->trail_texture, NULL, NULL);
    
    SDL_RenderPresent(ctx->renderer);
}
