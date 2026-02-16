#ifndef BODY_H
#define BODY_H

#include <SDL.h>

typedef struct {
    double x, y;           // Position
    double vx, vy;         // Velocity
    double ax, ay;         // Acceleration
    double mass;           // Mass
    SDL_Color color;       // Visual color
    int merged;            // Flag for collision detection
} Body;

#endif
