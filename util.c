#include "util.h"
#include <stdlib.h>
#include <math.h>

// Initialize a solar system with sun and planets
void init_solar_system(Body** bodies, int* count, int* capacity) {
    *capacity = 10;
    *bodies = malloc(*capacity * sizeof(Body));
    *count = 0;
    
    // Central sun
    (*bodies)[*count].x = 960.0;
    (*bodies)[*count].y = 540.0;
    (*bodies)[*count].vx = 0.0;
    (*bodies)[*count].vy = 0.0;
    (*bodies)[*count].ax = 0.0;
    (*bodies)[*count].ay = 0.0;
    (*bodies)[*count].mass = 5e13;
    (*bodies)[*count].color = (SDL_Color){255, 255, 100, 255};
    (*bodies)[*count].merged = 0;
    (*count)++;
    
    // Planet 1 - close orbit
    double r1 = 200.0;
    double v1 = sqrt(6.67430e-11 * 5e13 / r1);
    (*bodies)[*count].x = 960.0 + r1;
    (*bodies)[*count].y = 540.0;
    (*bodies)[*count].vx = 0.0;
    (*bodies)[*count].vy = v1;
    (*bodies)[*count].ax = 0.0;
    (*bodies)[*count].ay = 0.0;
    (*bodies)[*count].mass = 1e11;
    (*bodies)[*count].color = (SDL_Color){100, 150, 255, 255};
    (*bodies)[*count].merged = 0;
    (*count)++;
    
    // Planet 2 - medium orbit
    double r2 = 350.0;
    double v2 = sqrt(6.67430e-11 * 5e13 / r2);
    (*bodies)[*count].x = 960.0 + r2;
    (*bodies)[*count].y = 540.0;
    (*bodies)[*count].vx = 0.0;
    (*bodies)[*count].vy = v2;
    (*bodies)[*count].ax = 0.0;
    (*bodies)[*count].ay = 0.0;
    (*bodies)[*count].mass = 8e10;
    (*bodies)[*count].color = (SDL_Color){255, 100, 100, 255};
    (*bodies)[*count].merged = 0;
    (*count)++;
    
    // Planet 3 - far orbit
    double r3 = 500.0;
    double v3 = sqrt(6.67430e-11 * 5e13 / r3);
    (*bodies)[*count].x = 960.0 + r3;
    (*bodies)[*count].y = 540.0;
    (*bodies)[*count].vx = 0.0;
    (*bodies)[*count].vy = v3;
    (*bodies)[*count].ax = 0.0;
    (*bodies)[*count].ay = 0.0;
    (*bodies)[*count].mass = 6e10;
    (*bodies)[*count].color = (SDL_Color){100, 255, 150, 255};
    (*bodies)[*count].merged = 0;
    (*count)++;
}

// Initialize random galaxy with N bodies orbiting center
void init_random_galaxy(Body** bodies, int* count, int* capacity, int num_bodies) {
    *capacity = num_bodies + 10;
    *bodies = malloc(*capacity * sizeof(Body));
    *count = 0;
    
    // Central massive body
    (*bodies)[*count].x = 960.0;
    (*bodies)[*count].y = 540.0;
    (*bodies)[*count].vx = 0.0;
    (*bodies)[*count].vy = 0.0;
    (*bodies)[*count].ax = 0.0;
    (*bodies)[*count].ay = 0.0;
    (*bodies)[*count].mass = 1e14;
    (*bodies)[*count].color = (SDL_Color){255, 255, 255, 255};
    (*bodies)[*count].merged = 0;
    (*count)++;
    
    // Random orbiting bodies
    for (int i = 1; i < num_bodies; i++) {
        double angle = ((double)rand() / RAND_MAX) * 2.0 * M_PI;
        double radius = 100.0 + ((double)rand() / RAND_MAX) * 600.0;
        
        (*bodies)[*count].x = 960.0 + radius * cos(angle);
        (*bodies)[*count].y = 540.0 + radius * sin(angle);
        
        // Orbital velocity with some randomness
        double v_orbital = sqrt(6.67430e-11 * 1e14 / radius);
        double v_factor = 0.8 + ((double)rand() / RAND_MAX) * 0.4;
        v_orbital *= v_factor;
        
        (*bodies)[*count].vx = -v_orbital * sin(angle);
        (*bodies)[*count].vy = v_orbital * cos(angle);
        (*bodies)[*count].ax = 0.0;
        (*bodies)[*count].ay = 0.0;
        (*bodies)[*count].mass = 5e9 + ((double)rand() / RAND_MAX) * 5e10;
        
        (*bodies)[*count].color.r = 100 + rand() % 156;
        (*bodies)[*count].color.g = 100 + rand() % 156;
        (*bodies)[*count].color.b = 100 + rand() % 156;
        (*bodies)[*count].color.a = 255;
        (*bodies)[*count].merged = 0;
        
        (*count)++;
    }
}
