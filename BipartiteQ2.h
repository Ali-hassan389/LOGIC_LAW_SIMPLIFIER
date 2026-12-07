#pragma once
#include "GraphQ2.h"

bool checkBipartite(Graph& graph, int color[], int& badFirst, int& badSecond);
void showBipartiteSets(Graph& graph, int color[]);

void showOddCycle(Graph& graph, int badFirst, int badSecond);
void subdivideEdge(Graph& graph, int first, int second);

void fixBipartiteGraph(Graph& graph, int badFirst, int badSecond);
void runBipartitePart(Graph& graph);
