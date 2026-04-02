// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include "FASTTSP.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

// Calculate squared distance (faster - no sqrt)
static double squaredDistTSP(const Vertex& a, const Vertex& b) {
    double dx = static_cast<double>(a.x) - static_cast<double>(b.x);
    double dy = static_cast<double>(a.y) - static_cast<double>(b.y);
    return dx * dx + dy * dy;
}

// Build initial tour using nearest neighbor
static vector<size_t> nearestNeighbor(const vector<Vertex>& vertices) {
    size_t n = vertices.size();
    
    vector<size_t> tour;
    tour.reserve(n);
    vector<bool> visited(n, false);
    
    // Start at vertex 0
    tour.push_back(0);
    visited[0] = true;
    
    for (size_t count = 1; count < n; ++count) {
        size_t last = tour.back();
        double bestDist = numeric_limits<double>::infinity();
        size_t bestNext = 0;
        
        for (size_t i = 0; i < n; ++i) {
            if (!visited[i]) {
                double d = squaredDistTSP(vertices[last], vertices[i]);
                if (d < bestDist) {
                    bestDist = d;
                    bestNext = i;
                }
            }
        }
        
        tour.push_back(bestNext);
        visited[bestNext] = true;
    }
    
    return tour;
}

// Improve tour using 2-opt
static void twoOpt(const vector<Vertex>& vertices, vector<size_t>& tour) {
    size_t n = tour.size();
    bool improved = true;
    
    while (improved) {
        improved = false;
        
        for (size_t i = 0; i < n - 2; ++i) {
            for (size_t j = i + 2; j < n; ++j) {
                // Skip adjacent edges that wrap around
                if (i == 0 && j == n - 1) continue;
                
                size_t i1 = i + 1;
                size_t j1 = (j + 1) % n;
                
                // Use squared distances for comparison
                double oldDist = squaredDistTSP(vertices[tour[i]], vertices[tour[i1]])
                            + squaredDistTSP(vertices[tour[j]], vertices[tour[j1]]);
                double newDist = squaredDistTSP(vertices[tour[i]], vertices[tour[j]])
                            + squaredDistTSP(vertices[tour[i1]], vertices[tour[j1]]);
                
                if (newDist < oldDist - 1e-10) {
                    // Reverse segment from i+1 to j
                    size_t left = i1;
                    size_t right = j;
                    while (left < right) {
                        swap(tour[left], tour[right]);
                        ++left;
                        --right;
                    }
                    improved = true;
                }
            }
        }
    }
}

// Calculate total tour length
static double tourLength(const vector<Vertex>& vertices, const vector<size_t>& tour) {
    double total = 0;
    size_t n = tour.size();
    for (size_t i = 0; i < n; ++i) {
        total += sqrt(squaredDistTSP(vertices[tour[i]], vertices[tour[(i + 1) % n]]));
    }
    return total;
}

void runFASTTSP(const vector<Vertex>& vertices) {
    size_t n = vertices.size();
    
    // Handle edge cases
    if (n == 1) {
        cout << "0.00\n0 \n";
        return;
    }
    if (n == 2) {
        double d = 2 * sqrt(squaredDistTSP(vertices[0], vertices[1]));
        cout << fixed << setprecision(2) << d << "\n";
        cout << "0 1 \n";
        return;
    }
    
    // Build initial tour with nearest neighbor
    vector<size_t> tour = nearestNeighbor(vertices);
    
    // Improve with 2-opt
    twoOpt(vertices, tour);
    
    // Output results
    double total = tourLength(vertices, tour);
    cout << fixed << setprecision(2) << total << "\n";
    
    for (size_t i = 0; i < tour.size(); ++i) {
        cout << tour[i] << " ";
    }
    cout << "\n";
}