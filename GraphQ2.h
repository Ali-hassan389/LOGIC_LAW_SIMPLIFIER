#pragma once
#include <iostream>
#include <string>
using namespace std;
const int MAX_VERTICES = 20;
const int MAX_EDGES = 60;

struct Graph
{
    string name[MAX_VERTICES];
    int matrix[MAX_VERTICES][MAX_VERTICES];
    int weight[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;
};

void clearGraph(Graph& graph);
void addVertex(Graph& graph, string name);
void addEdge(Graph& graph, int first, int second);
int findVertex(Graph& graph, string name);

void printMatrix(Graph& graph);
void printSet(Graph& graph, int color[], int wantedColor);

void makeTestGraphOne(Graph& graph);
void makeTestGraphTwo(Graph& graph);
void readCustomGraph(Graph& graph);

void chooseGraph(Graph& graph);
void runGraphMenu();
