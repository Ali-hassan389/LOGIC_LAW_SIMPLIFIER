#pragma once
#include "GraphQ2.h"

bool findHamiltonianPath(Graph& graph, int path[], int& pathSize);
bool findHamiltonianCircuit(Graph& graph, int circuit[], int& circuitSize);

void printRoute(Graph& graph, int route[], int routeSize);

void addHamiltonianEdge(Graph& graph);
void runHamiltonianPart(Graph& graph);
