#ifndef PHYSICS_H
#define PHYSICS_H

#include "body.h"

#define G 6.67430e-11          // Gravitational constant (scaled for simulation)
#define EPSILON 50.0           // Softening factor to prevent singularities
#define COLLISION_THRESHOLD 5.0 // Distance threshold for merging

// Physics calculations
void compute_forces(Body* bodies, int count);
void integrate_motion(Body* bodies, int count, double dt);
void handle_collisions(Body** bodies, int* count);

// Energy calculations
double compute_kinetic_energy(Body* bodies, int count);
double compute_potential_energy(Body* bodies, int count);

#endif
