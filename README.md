# Autonomous Drone Delivery & Path Optimization

A high-performance C++ system designed to solve complex logistics and routing problems for autonomous drones. This project implements advanced graph theory algorithms to optimize delivery routes across various terrains and provides map-based navigation.

## 🚀 Project Overview

The system is built to handle three primary tasks required for drone-based logistics: calculating infrastructure connectivity, finding efficient delivery loops, and navigating 2D grid maps.

### 1. Territory Mapping (Minimum Spanning Tree)
Uses **Prim's Algorithm** to find the most efficient way to connect a set of coordinates.
* **Terrain Constraints**: Includes logic for different zones (Land, Water, Coast). Drones can only move between land/land or water/water, unless they are at a "Coast" coordinate (the border).
* **Efficiency**: Optimized to $O(V^2)$ for dense graphs, ensuring fast calculation of the MST for large territory maps.

### 2. Route Optimization (Traveling Salesperson Problem)
Calculates the most efficient loop to visit every delivery point exactly once and return to the start.
* **Fast TSP**: A heuristic approach that uses a "nearest neighbor" and "insertion" logic to provide a highly efficient route for large datasets in a fraction of a second.
* **Optimal TSP**: An exact solver using **Branch and Bound**. 
    * **Pruning**: Uses a dynamically generated MST of the remaining unvisited nodes as a lower-bound cost estimate.
    * **State Space Search**: Prunes paths that cannot possibly beat the current best distance, allowing the solver to find the absolute mathematical optimum even for complex routes.

### 3. Navigation & Search (Drone Routing)
A search engine to navigate from a starting point to a destination on a map.
* **Search Strategies**: Supports both **Breadth-First Search (BFS)** for shortest-path discovery and **Depth-First Search (DFS)**.
* **Path Reconstruction**: Tracks predecessors to output a clear step-by-step coordinate path from start to finish.

## 🛠 Technical Stack
* **Language**: C++11
* **Algorithms**: Prim's Algorithm, Branch and Bound (with MST pruning), BFS/DFS, Heuristics.
* **Optimization**: Distance pre-calculation and squared-distance comparisons to avoid expensive square root operations where possible.

## 💻 Usage

Compile the project using the included `Makefile`:
```bash
make
