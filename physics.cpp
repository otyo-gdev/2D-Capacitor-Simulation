#include "physics.h"
#include <cmath>
#include <omp.h>

void add_circle(Grid& phi, Mask& fixed, int cx, int cy, int radius, double voltage) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx + dy * dy <= radius * radius) {
                phi[y][x] = voltage;
                fixed[y][x] = true;
            }
        }
    }
}

void add_rectangle(Grid& phi, Mask& fixed, int x0, int x1, int y0, int y1, double voltage) {
    for (int y = y0; y <= y1; ++y) {
        for (int x = x0; x <= x1; ++x) {
            phi[y][x] = voltage;
            fixed[y][x] = true;
        }
    }
}

void solve_laplace(Grid& phi, const Mask& fixed) {
    Grid phi_new = phi;
    for (int iter = 0; iter < MAX_ITER; ++iter) {
        double max_diff = 0.0;
#pragma omp parallel for reduction(max:max_diff)
        for (int y = 1; y < HEIGHT - 1; ++y) {
            for (int x = 1; x < WIDTH - 1; ++x) {
                if (!fixed[y][x]) {
                    double new_val = 0.25 * (phi[y+1][x] + phi[y-1][x] + phi[y][x+1] + phi[y][x-1]);
                    double diff = std::abs(new_val - phi[y][x]);
                    phi_new[y][x] = new_val;
                    if (diff > max_diff) max_diff = diff;
                } else {
                    phi_new[y][x] = phi[y][x];
                }
            }
        }
        std::swap(phi, phi_new);
        if (max_diff < TOLERANCE) break;
    }
}
