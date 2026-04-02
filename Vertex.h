// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#ifndef VERTEX_H
#define VERTEX_H

#include <vector>
#include <cmath>
#include <limits>

// Enum for zone classification
enum class Zone {
    MEDICAL,  // Quadrant III: x < 0 AND y < 0
    MAIN,     // Quadrants I, II, IV
    BORDER    // Negative x-axis, negative y-axis, or origin
};

// Struct to hold a vertex
struct Vertex {
    int x, y;
    Zone zone;
};

// Classify which zone a point belongs to
inline Zone classifyZone(int x, int y) {
    // Border
    if ((x <= 0 && y == 0) || (x == 0 && y <= 0)) {
        return Zone::BORDER;
    }
    // Medical campus
    if (x < 0 && y < 0) {
        return Zone::MEDICAL;
    }
    // Everything else is main campus
    return Zone::MAIN;
}

// Calculate squared Euclidean distance (avoids sqrt for comparisons)
inline double squaredDist(const Vertex& a, const Vertex& b) {
    double dx = static_cast<double>(a.x) - static_cast<double>(b.x);
    double dy = static_cast<double>(a.y) - static_cast<double>(b.y);
    return dx * dx + dy * dy;
}

// Calculate actual Euclidean distance
inline double euclideanDist(const Vertex& a, const Vertex& b) {
    return std::sqrt(squaredDist(a, b));
}

// Check if two zones can connect directly
inline bool canConnect(Zone z1, Zone z2) {
    // Connect if either is on border
    if (z1 == Zone::BORDER || z2 == Zone::BORDER) {
        return true;
    }
    // Connect if both in same zone
    return z1 == z2;
}

#endif // VERTEX_H