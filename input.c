#include "input.h"
#include <stdlib.h>
#include <math.h>

void input_init(InputState* state) {
    state->mouse_x = 0;
    state->mouse_y = 0;
    state->mouse_down_x = 0;
    state->mouse_down_y = 0;
    state->left_button_down = 0;
    state->dragging = 0;
    state->quit = 0;
    state->paused = 0;
    state->show_energy = 1;
    state->reset_requested = 0;
}

// Handle SDL events
void input_handle_events(InputState* state, RenderContext* render_ctx, Body** bodies, int* body_count, int* capacity) {
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                state->quit = 1;
                break;
                
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        state->quit = 1;
                        break;
                    case SDLK_SPACE:
                        state->paused = !state->paused;
                        break;
                    case SDLK_r:
                        state->reset_requested = 1;
                        break;
                    case SDLK_e:
                        state->show_energy = !state->show_energy;
                        break;
                    case SDLK_w:
                        render_ctx->camera_y -= 50.0 / render_ctx->zoom;
                        break;
                    case SDLK_s:
                        render_ctx->camera_y += 50.0 / render_ctx->zoom;
                        break;
                    case SDLK_a:
                        render_ctx->camera_x -= 50.0 / render_ctx->zoom;
                        break;
                    case SDLK_d:
                        render_ctx->camera_x += 50.0 / render_ctx->zoom;
                        break;
                }
                break;
                
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                    state->left_button_down = 1;
                    state->mouse_down_x = event.button.x;
                    state->mouse_down_y = event.button.y;
                    state->dragging = 0;
                } else if (event.button.button == SDL_BUTTON_RIGHT) {
                    // Delete nearest body
                    double wx, wy;
                    screen_to_world(render_ctx, event.button.x, event.button.y, &wx, &wy);
                    
                    int nearest = -1;
                    double min_dist = 1e9;
                    
                    for (int i = 0; i < *body_count; i++) {
                        double dx = (*bodies)[i].x - wx;
                        double dy = (*bodies)[i].y - wy;
                        double dist = sqrt(dx * dx + dy * dy);
                        
                        if (dist < min_dist) {
                            min_dist = dist;
                            nearest = i;
                        }
                    }
                    
                    if (nearest >= 0 && min_dist < 50.0) {
                        // Remove body by shifting array
                        for (int i = nearest; i < *body_count - 1; i++) {
                            (*bodies)[i] = (*bodies)[i + 1];
                        }
                        (*body_count)--;
                    }
                }
                break;
                
            case SDL_MOUSEBUTTONUP:
                if (event.button.button == SDL_BUTTON_LEFT && state->left_button_down) {
                    state->left_button_down = 0;
                    
                    // Spawn new body
                    if (*body_count >= *capacity) {
                        *capacity *= 2;
                        *bodies = realloc(*bodies, *capacity * sizeof(Body));
                    }
                    
                    double wx, wy;
                    screen_to_world(render_ctx, state->mouse_down_x, state->mouse_down_y, &wx, &wy);
                    
                    Body new_body;
                    new_body.x = wx;
                    new_body.y = wy;
                    
                    // Calculate velocity from drag
                    double vx_screen = (event.button.x - state->mouse_down_x) * 0.5;
                    double vy_screen = (event.button.y - state->mouse_down_y) * 0.5;
                    
                    new_body.vx = vx_screen / render_ctx->zoom;
                    new_body.vy = vy_screen / render_ctx->zoom;
                    
                    new_body.ax = 0.0;
                    new_body.ay = 0.0;
                    new_body.mass = 1e10;
                    new_body.merged = 0;
                    
                    // Random color
                    new_body.color.r = 100 + rand() % 156;
                    new_body.color.g = 100 + rand() % 156;
                    new_body.color.b = 100 + rand() % 156;
                    new_body.color.a = 255;
                    
                    (*bodies)[*body_count] = new_body;
                    (*body_count)++;
                }
                break;
                
            case SDL_MOUSEMOTION:
                state->mouse_x = event.motion.x;
                state->mouse_y = event.motion.y;
                
                if (state->left_button_down) {
                    int dx = state->mouse_x - state->mouse_down_x;
                    int dy = state->mouse_y - state->mouse_down_y;
                    if (dx * dx + dy * dy > 25) {
                        state->dragging = 1;
                    }
                }
                break;
                
            case SDL_MOUSEWHEEL:
                if (event.wheel.y > 0) {
                    render_ctx->target_zoom *= 1.1;
                } else if (event.wheel.y < 0) {
                    render_ctx->target_zoom /= 1.1;
                }
                
                // Clamp zoom
                if (render_ctx->target_zoom < 0.1) render_ctx->target_zoom = 0.1;
                if (render_ctx->target_zoom > 10.0) render_ctx->target_zoom = 10.0;
                break;
        }
    }
    
    // Smooth zoom interpolation
    render_ctx->zoom += (render_ctx->target_zoom - render_ctx->zoom) * 0.1;
}
