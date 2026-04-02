// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include "OPTTSP.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <limits>
#include <algorithm>
#include <numeric>

using namespace std;

class OPTTSPSolver {
private:
    size_t n;
    
    // Distance matrix
    vector<double> distMatrix;
    
    // Best tour found
    vector<size_t> bestTour;
    double bestCost;
    
    // Current path
    vector<size_t> path;
    
    // Reusable arrays for MST
    mutable vector<double> mstMinDist;
    mutable vector<bool> mstInTree;
    
    inline double dist(size_t i, size_t j) const {
        return distMatrix[i * n + j];
    }
    
    // MST for small unvisited sets
    double mstCost(size_t permLength) const {
        size_t numUnvisited = n - permLength;
        if (numUnvisited <= 1) return 0;
        
        // Reset arrays
        for (size_t i = 0; i < numUnvisited; ++i) {
            mstMinDist[i] = numeric_limits<double>::infinity();
            mstInTree[i] = false;
        }
        mstMinDist[0] = 0;
        
        double totalMST = 0;
        
        for (size_t count = 0; count < numUnvisited; ++count) {
            // Find minimum among unvisited
            double minVal = numeric_limits<double>::infinity();
            size_t minIdx = 0;
            
            for (size_t i = 0; i < numUnvisited; ++i) {
                if (!mstInTree[i] && mstMinDist[i] < minVal) {
                    minVal = mstMinDist[i];
                    minIdx = i;
                }
            }
            
            mstInTree[minIdx] = true;
            totalMST += minVal;
            
            // Update distances from newly added vertex
            size_t u = path[permLength + minIdx];
            for (size_t i = 0; i < numUnvisited; ++i) {
                if (!mstInTree[i]) {
                    double d = dist(u, path[permLength + i]);
                    if (d < mstMinDist[i]) {
                        mstMinDist[i] = d;
                    }
                }
            }
        }
        
        return totalMST;
    }
    
    bool promising(size_t permLength, double currentCost) const {
        if (currentCost >= bestCost) return false;
        if (permLength >= n) return true;
        
        size_t numUnvisited = n - permLength;
        
        // Single vertex remaining
        if (numUnvisited == 1) {
            return currentCost + dist(path[permLength - 1], path[permLength]) 
                            + dist(path[permLength], path[0]) < bestCost;
        }
        
        // Two vertices remaining
        if (numUnvisited == 2) {
            size_t v1 = path[permLength];
            size_t v2 = path[permLength + 1];
            size_t lastVisited = path[permLength - 1];
            
            // Try both orderings
            double opt1 = dist(lastVisited, v1) + dist(v1, v2) + dist(v2, path[0]);
            double opt2 = dist(lastVisited, v2) + dist(v2, v1) + dist(v1, path[0]);
            double best = min(opt1, opt2);
            
            return currentCost + best < bestCost;
        }
        
        // Calculate minimum connecting edges
        size_t lastVisited = path[permLength - 1];
        size_t startVertex = path[0];
        
        double arm1 = numeric_limits<double>::infinity();
        double arm2 = numeric_limits<double>::infinity();
        
        // Find minimum edges connecting to unvisited vertices
        for (size_t i = permLength; i < n; ++i) {
            size_t v = path[i];
            double d1 = dist(lastVisited, v);
            double d2 = dist(startVertex, v);
            if (d1 < arm1) arm1 = d1;
            if (d2 < arm2) arm2 = d2;
        }
        
        // Quick bound check before expensive MST
        if (currentCost + arm1 + arm2 >= bestCost) return false;
        
        // Compute MST lower bound
        double mst = mstCost(permLength);
        
        return currentCost + arm1 + arm2 + mst < bestCost;
    }
    
    void genPerms(size_t permLength, double currentCost) {
        if (permLength == n) {
            double totalCost = currentCost + dist(path[n - 1], path[0]);
            if (totalCost < bestCost) {
                bestCost = totalCost;
                bestTour = path;
            }
            return;
        }
        
        if (!promising(permLength, currentCost)) {
            return;
        }
        
        for (size_t i = permLength; i < n; ++i) {
            swap(path[permLength], path[i]);
            double newCost = currentCost + dist(path[permLength - 1], path[permLength]);
            genPerms(permLength + 1, newCost);
            swap(path[permLength], path[i]);
        }
    }
    
    double getInitialBound() {
        vector<bool> visited(n, false);
        vector<size_t> tour;
        tour.reserve(n);
        
        // Nearest neighbor starting from vertex 0
        tour.push_back(0);
        visited[0] = true;
        
        for (size_t count = 1; count < n; ++count) {
            size_t last = tour.back();
            double minD = numeric_limits<double>::infinity();
            size_t nearest = 0;
            
            for (size_t i = 0; i < n; ++i) {
                if (!visited[i] && dist(last, i) < minD) {
                    minD = dist(last, i);
                    nearest = i;
                }
            }
            
            tour.push_back(nearest);
            visited[nearest] = true;
        }
        
        // 2-opt
        bool improved = true;
        while (improved) {
            improved = false;
            for (size_t i = 0; i < n - 2; ++i) {
                for (size_t j = i + 2; j < n; ++j) {
                    if (i == 0 && j == n - 1) continue;
                    
                    size_t i1 = i + 1;
                    size_t j1 = (j + 1) % n;
                    
                    double oldD = dist(tour[i], tour[i1]) + dist(tour[j], tour[j1]);
                    double newD = dist(tour[i], tour[j]) + dist(tour[i1], tour[j1]);
                    
                    if (newD < oldD - 1e-10) {
                        size_t left = i1, right = j;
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
        
        double total = 0;
        for (size_t i = 0; i < n; ++i) {
            total += dist(tour[i], tour[(i + 1) % n]);
        }
        
        bestTour = tour;
        return total;
    }
    
public:
    explicit OPTTSPSolver(const vector<Vertex>& vertices) : n(vertices.size()) {
        // Precompute flat distance matrix
        distMatrix.resize(n * n, 0);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = i + 1; j < n; ++j) {
                double d = euclideanDist(vertices[i], vertices[j]);
                distMatrix[i * n + j] = d;
                distMatrix[j * n + i] = d;
            }
        }
        
        // Pre-allocate MST helper arrays
        mstMinDist.resize(n);
        mstInTree.resize(n);
        
        // Initialize path
        path.resize(n);
        iota(path.begin(), path.end(), 0);
        
        // Get initial upper bound via heuristic
        bestCost = getInitialBound();
        
        // Reset path for branch-and-bound
        iota(path.begin(), path.end(), 0);
    }
    
    void solve() {
        genPerms(1, 0);
    }
    
    void printResult() const {
        cout << fixed << setprecision(2) << bestCost << "\n";
        for (size_t i = 0; i < n; ++i) {
            cout << bestTour[i] << " ";
        }
        cout << "\n";
    }
};

void runOPTTSP(const vector<Vertex>& vertices) {
    size_t n = vertices.size();
    
    if (n == 1) {
        cout << "0.00\n0 \n";
        return;
    }
    if (n == 2) {
        double d = 2 * euclideanDist(vertices[0], vertices[1]);
        cout << fixed << setprecision(2) << d << "\n";
        cout << "0 1 \n";
        return;
    }
    
    OPTTSPSolver solver(vertices);
    solver.solve();
    solver.printResult();
}