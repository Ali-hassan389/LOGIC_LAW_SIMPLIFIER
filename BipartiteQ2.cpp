#include "BipartiteQ2.h"
using namespace std;

bool checkBipartite(Graph& graph, int color[], int& badFirst, int& badSecond) {
    int queue[MAX_VERTICES];
    badFirst = badSecond = -1;
    for (int i = 0; i < graph.vertexCount; i++) color[i] = -1;
    for (int start = 0; start < graph.vertexCount; start++) {
        if (color[start] != -1) continue;
        int front = 0, back = 0;
        color[start] = 0;
        queue[back++] = start;
        while (front < back) {
            int current = queue[front++];
            for (int next = 0; next < graph.vertexCount; next++) {
                if (graph.matrix[current][next] == 0) continue;
                if (color[next] == -1) {
                    color[next] = 1 - color[current];
                    queue[back++] = next;
                }
                else if (color[next] == color[current]) {
                    badFirst = current;
                    badSecond = next;
                    return false;
                }
            }
        }
    }
    return true;
}
void showBipartiteSets(Graph& graph, int color[]) {
    cout << "Set 1: ";
    printSet(graph, color, 0);
    cout << "\nSet 2: ";
    printSet(graph, color, 1);
    cout << endl;
}

void showOddCycle(Graph& graph, int badFirst, int badSecond) {
    for (int middle = 0; middle < graph.vertexCount; middle++) {
        bool connected = graph.matrix[badFirst][middle] == 1 && graph.matrix[middle][badSecond] == 1;
        if (middle != badFirst && middle != badSecond && connected) {
            cout << "Odd cycle: {" << graph.name[badFirst] << ", "<< graph.name[middle] << ", " << graph.name[badSecond]
                << ", " << graph.name[badFirst] << "}" << endl;
            return;
        }
    }
    cout << "Odd cycle could not be listed as a triangle, but the conflicting edge is "<< graph.name[badFirst] << "-" << graph.name[badSecond] << "." << endl;
}
void subdivideEdge(Graph& graph, int first, int second) {
    if (graph.vertexCount >= MAX_VERTICES) {
        cout << "There is no space for a new vertex." << endl;
        return;
    }
    string newName = "H";
    int number = 1;
    while (findVertex(graph, newName) != -1)
        newName = "H" + to_string(number++);
    string firstName = graph.name[first];
    string secondName = graph.name[second];
    graph.matrix[first][second] = graph.matrix[second][first] = 0;
    int newVertex = graph.vertexCount;
    addVertex(graph, newName);
    addEdge(graph, first, newVertex);
    addEdge(graph, newVertex, second);
    cout << "Removed edge " << firstName << "-" << secondName << "." << endl;
    cout << "Added edges " << firstName << "-" << graph.name[newVertex]<< " and " << graph.name[newVertex] << "-" << secondName << "." << endl;
}

void fixBipartiteGraph(Graph& graph, int badFirst, int badSecond) {
    int first = badFirst, second = badSecond;
    int e = findVertex(graph, "E");
    int g = findVertex(graph, "G");
    if (e != -1 && g != -1 && graph.matrix[e][g] == 1) {
        first = e;
        second = g;
    }
    if (first != -1 && second != -1)
        subdivideEdge(graph, first, second);
}
void runBipartitePart(Graph& graph) {
    cout << "\nBipartite Graph" << endl;
    printMatrix(graph);
    int color[MAX_VERTICES], badFirst, badSecond;
    bool bipartite = checkBipartite(graph, color, badFirst, badSecond);
    if (bipartite) {
        cout << "The graph is bipartite." << endl;
        showBipartiteSets(graph, color);
        return;
    }
    cout << "The graph is not bipartite." << endl;
    cout << "An odd cycle is present because " << graph.name[badFirst]<< " and " << graph.name[badSecond] << " have the same color." << endl;
    showOddCycle(graph, badFirst, badSecond);
    cout << "The odd cycle is fixed by subdividing one edge." << endl;
    fixBipartiteGraph(graph, badFirst, badSecond);
    printMatrix(graph);
    if (checkBipartite(graph, color, badFirst, badSecond)) {
        cout << "After the modification, the graph is bipartite." << endl;
        showBipartiteSets(graph, color);
    }
    else {
        cout << "The graph is still not bipartite." << endl;
    }
}
