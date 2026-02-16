#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "body.h"
#include "physics.h"
#include "render.h"
#include "input.h"
#include "util.h"

#define TARGET_FPS 60
#define FRAME_TIME (1000.0 / TARGET_FPS)
#define PHYSICS_DT 0.016  // Fixed timestep for physics

int main(int argc, char* argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }
    
    // Create window
    SDL_Window* window = SDL_CreateWindow(
        "N-Body Gravity Simulation",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (!window) {
        fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    // Initialize rendering
    RenderContext render_ctx;
    if (!render_init(&render_ctx, window)) {
        fprintf(stderr, "Renderer initialization failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    // Seed random number generator
    srand(time(NULL));
    
    // Initialize bodies
    Body* bodies = NULL;
    int body_count = 0;
    int capacity = 0;
    
    // Start with solar system
    init_solar_system(&bodies, &body_count, &capacity);
    
    // Initialize input state
    InputState input_state;
    input_init(&input_state);
    
    // Main loop variables
    Uint32 last_time = SDL_GetTicks();
    double accumulator = 0.0;
    int frame_count = 0;
    Uint32 fps_timer = SDL_GetTicks();
    
    double kinetic_energy = 0.0;
    double potential_energy = 0.0;
    
    // Main loop
    while (!input_state.quit) {
        Uint32 current_time = SDL_GetTicks();
        double frame_time = (current_time - last_time) / 1000.0;
        last_time = current_time;
        
        // Handle input
        input_handle_events(&input_state, &render_ctx, &bodies, &body_count, &capacity);
        
        // Reset simulation if requested
        if (input_state.reset_requested) {
            free(bodies);
            init_solar_system(&bodies, &body_count, &capacity);
            render_clear_trails(&render_ctx);
            input_state.reset_requested = 0;
        }
        
        // Physics update with fixed timestep
        if (!input_state.paused) {
            accumulator += frame_time;
            
            while (accumulator >= PHYSICS_DT) {
                compute_forces(bodies, body_count);
                integrate_motion(bodies, body_count, PHYSICS_DT);
                handle_collisions(&bodies, &body_count);
                accumulator -= PHYSICS_DT;
            }
            
            // Calculate energies
            if (input_state.show_energy) {
                kinetic_energy = compute_kinetic_energy(bodies, body_count);
                potential_energy = compute_potential_energy(bodies, body_count);
            }
        }
        
        // Render
        render_fade_trails(&render_ctx);
        render_bodies(&render_ctx, bodies, body_count);
        
        // Draw velocity line if dragging
        if (input_state.left_button_down && input_state.dragging) {
            render_velocity_line(&render_ctx, 
                input_state.mouse_down_x, input_state.mouse_down_y,
                input_state.mouse_x, input_state.mouse_y);
        }
        
        render_present(&render_ctx);
        
        // Update window title with stats
        frame_count++;
        if (current_time - fps_timer >= 1000) {
            char title[256];
            snprintf(title, sizeof(title),
                "N-Body Simulation | Bodies: %d | FPS: %d | KE: %.2e | PE: %.2e | Total: %.2e | %s",
                body_count, frame_count, kinetic_energy, potential_energy,
                kinetic_energy + potential_energy,
                input_state.paused ? "PAUSED" : "");
            SDL_SetWindowTitle(window, title);
            frame_count = 0;
            fps_timer = current_time;
        }
        
        // Frame rate limiting (VSync should handle this, but just in case)
        Uint32 frame_end = SDL_GetTicks();
        Uint32 elapsed = frame_end - current_time;
        if (elapsed < FRAME_TIME) {
            SDL_Delay((Uint32)(FRAME_TIME - elapsed));
        }
    }
    
    // Cleanup
    free(bodies);
    render_cleanup(&render_ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}
