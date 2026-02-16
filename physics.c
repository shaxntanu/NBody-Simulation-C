#include "physics.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Compute gravitational forces between all bodies
void compute_forces(Body* bodies, int count) {
    // Reset accelerations
    for (int i = 0; i < count; i++) {
        bodies[i].ax = 0.0;
        bodies[i].ay = 0.0;
    }
    
    // O(N^2) force calculation with optimization
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            
            // Use squared distance to avoid sqrt where possible
            double dist_sq = dx * dx + dy * dy + EPSILON * EPSILON;
            double dist = sqrt(dist_sq);
            
            // F = G * m1 * m2 / r^2, but we need a = F/m
            // So a1 = G * m2 / r^2, a2 = G * m1 / r^2
            double force_mag = G / dist_sq;
            
            // Normalize direction vector
            double fx = (dx / dist) * force_mag;
            double fy = (dy / dist) * force_mag;
            
            // Apply forces (Newton's third law)
            bodies[i].ax += fx * bodies[j].mass;
            bodies[i].ay += fy * bodies[j].mass;
            bodies[j].ax -= fx * bodies[i].mass;
            bodies[j].ay -= fy * bodies[i].mass;
        }
    }
}

// Semi-implicit Euler integration (symplectic)
void integrate_motion(Body* bodies, int count, double dt) {
    for (int i = 0; i < count; i++) {
        // Update velocity first
        bodies[i].vx += bodies[i].ax * dt;
        bodies[i].vy += bodies[i].ay * dt;
        
        // Then update position using new velocity
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

// Handle collisions with momentum conservation
void handle_collisions(Body** bodies, int* count) {
    Body* arr = *bodies;
    int n = *count;
    
    // Mark all as not merged
    for (int i = 0; i < n; i++) {
        arr[i].merged = 0;
    }
    
    // Check for collisions
    for (int i = 0; i < n; i++) {
        if (arr[i].merged) continue;
        
        for (int j = i + 1; j < n; j++) {
            if (arr[j].merged) continue;
            
            double dx = arr[j].x - arr[i].x;
            double dy = arr[j].y - arr[i].y;
            double dist = sqrt(dx * dx + dy * dy);
            
            if (dist < COLLISION_THRESHOLD) {
                // Merge j into i, conserve momentum
                double total_mass = arr[i].mass + arr[j].mass;
                
                arr[i].vx = (arr[i].vx * arr[i].mass + arr[j].vx * arr[j].mass) / total_mass;
                arr[i].vy = (arr[i].vy * arr[i].mass + arr[j].vy * arr[j].mass) / total_mass;
                
                arr[i].x = (arr[i].x * arr[i].mass + arr[j].x * arr[j].mass) / total_mass;
                arr[i].y = (arr[i].y * arr[i].mass + arr[j].y * arr[j].mass) / total_mass;
                
                arr[i].mass = total_mass;
                arr[j].merged = 1;
            }
        }
    }
    
    // Compact array by removing merged bodies
    int write_idx = 0;
    for (int read_idx = 0; read_idx < n; read_idx++) {
        if (!arr[read_idx].merged) {
            if (write_idx != read_idx) {
                arr[write_idx] = arr[read_idx];
            }
            write_idx++;
        }
    }
    
    *count = write_idx;
}

// Calculate total kinetic energy
double compute_kinetic_energy(Body* bodies, int count) {
    double ke = 0.0;
    for (int i = 0; i < count; i++) {
        double v_sq = bodies[i].vx * bodies[i].vx + bodies[i].vy * bodies[i].vy;
        ke += 0.5 * bodies[i].mass * v_sq;
    }
    return ke;
}

// Calculate total gravitational potential energy
double compute_potential_energy(Body* bodies, int count) {
    double pe = 0.0;
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dist = sqrt(dx * dx + dy * dy + EPSILON * EPSILON);
            
            pe -= G * bodies[i].mass * bodies[j].mass / dist;
        }
    }
    return pe;
}
