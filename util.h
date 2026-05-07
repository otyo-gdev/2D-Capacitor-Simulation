#ifndef UTIL_H_
#define UTIL_H_

#pragma once
#include <algorithm>
#include <cstdint>

inline double clamp(double x, double a, double b) {
    return std::max(a, std::min(b, x));
}

inline void voltage_to_rgb(double v, uint8_t& r, uint8_t& g, uint8_t& b) {
    v = clamp(v, 0.0, 1.0);
    r = static_cast<uint8_t>(255 * v);
    g = 0;
    b = static_cast<uint8_t>(255 * (1.0 - v));
}


#endif // UTIL_H_
