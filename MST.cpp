// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include "MST.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>

using namespace std;

// Get distance for MST (returns infinity if zones can't connect)
static double distMST(const vector<Vertex>& vertices, size_t i, size_t j) {
    if (!canConnect(vertices[i].zone, vertices[j].zone)) {
        return numeric_limits<double>::infinity();
    }
    return squaredDist(vertices[i], vertices[j]);  // Squared for comparisons
}

void runMST(const vector<Vertex>& vertices) {
    size_t n = vertices.size();
    
    // Prim's algorithm
    vector<bool> inTree(n, false);
    vector<double> minDist(n, numeric_limits<double>::infinity());
    vector<size_t> parent(n, 0);
    
    // Start with vertex 0
    minDist[0] = 0;
    
    double totalWeight = 0;
    
    for (size_t count = 0; count < n; ++count) {
        // Find unvisited vertex with minimum distance to tree
        size_t u = 0;
        double minVal = numeric_limits<double>::infinity();
        
        for (size_t i = 0; i < n; ++i) {
            if (!inTree[i] && minDist[i] < minVal) {
                minVal = minDist[i];
                u = i;
            }
        }
        
        // Check if MST is possible
        if (minVal == numeric_limits<double>::infinity() && count > 0) {
            cerr << "Cannot construct MST\n";
            exit(1);
        }
        
        // Add vertex u to the tree
        inTree[u] = true;
        totalWeight += sqrt(minVal);  // Convert squared to actual distance
        
        // Update distances for all unvisited vertices
        for (size_t v = 0; v < n; ++v) {
            if (!inTree[v]) {
                double d = distMST(vertices, u, v);
                if (d < minDist[v]) {
                    minDist[v] = d;
                    parent[v] = u;
                }
            }
        }
    }
    
    // Output results
    cout << fixed << setprecision(2) << totalWeight << "\n";
    
    // Print edges (skip vertex 0, it has no parent edge)
    for (size_t i = 1; i < n; ++i) {
        size_t p = parent[i];
        // Always print smaller index first
        if (p < i) {
            cout << p << " " << i << "\n";
        } else {
            cout << i << " " << p << "\n";
        }
    }
}