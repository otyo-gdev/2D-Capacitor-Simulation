#ifndef CONFIG_H_
#define CONFIG_H_

#pragma once
#include <vector>

const int WIDTH = 400;
const int HEIGHT = 400;
const int MAX_ITER = 10000;
const double TOLERANCE = 1e-6;

using Grid = std::vector<std::vector<double>>;
using Mask = std::vector<std::vector<bool>>;


#endif // CONFIG_H_
