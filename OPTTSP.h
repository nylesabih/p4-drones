// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#ifndef OPTTSP_H
#define OPTTSP_H

#include "Vertex.h"
#include <vector>

// Run optimal TSP using branch and bound
void runOPTTSP(const std::vector<Vertex>& vertices);

#endif // OPTTSP_H