#ifndef PHYSICS_H_
#define PHYSICS_H_

#pragma once
#include "config.h"
#include <vector>

using Grid = std::vector<std::vector<double>>;
using Mask = std::vector<std::vector<bool>>;

void add_circle(Grid& phi, Mask& fixed, int cx, int cy, int radius, double voltage);
void add_rectangle(Grid& phi, Mask& fixed, int x0, int x1, int y0, int y1, double voltage);
void solve_laplace(Grid& phi, const Mask& fixed);


#endif // PHYSICS_H_
