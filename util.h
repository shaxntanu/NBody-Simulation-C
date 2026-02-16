#ifndef UTIL_H
#define UTIL_H

#include "body.h"

// Scene initialization
void init_solar_system(Body** bodies, int* count, int* capacity);
void init_random_galaxy(Body** bodies, int* count, int* capacity, int num_bodies);

#endif
