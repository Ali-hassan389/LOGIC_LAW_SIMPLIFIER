#include "HamiltonianQ2.h"
#include "BipartiteQ2.h"
using namespace std;

bool canAddVertex(Graph& graph, int route[], int size, int vertex) {
    if (size > 0 && graph.matrix[route[size - 1]][vertex] == 0)
        return false;

    for (int i = 0; i < size; i++)
        if (route[i] == vertex) return false;

    return true;
}

bool searchRoute(Graph& graph, int route[], int size, bool needCircuit) {
    if (size == graph.vertexCount) {
        return !needCircuit || graph.matrix[route[size - 1]][route[0]] == 1;
    }
    for (int vertex = 0; vertex < graph.vertexCount; vertex++) {
        if (!canAddVertex(graph, route, size, vertex)) continue;
        route[size] = vertex;
        if (searchRoute(graph, route, size + 1, needCircuit)) return true;
        route[size] = -1;
    }
    return false;
}

bool findHamiltonianPath(Graph& graph, int path[], int& pathSize) {
    for (int start = 0; start < graph.vertexCount; start++) {
        for (int i = 0; i < MAX_VERTICES; i++) path[i] = -1;
        path[0] = start;
        if (searchRoute(graph, path, 1, false)) {
            pathSize = graph.vertexCount;
            return true;
        }
    }
    pathSize = 0;
    return false;
}

bool findHamiltonianCircuit(Graph& graph, int circuit[], int& circuitSize) {
    for (int start = 0; start < graph.vertexCount; start++) {
        for (int i = 0; i < MAX_VERTICES; i++) circuit[i] = -1;
        circuit[0] = start;
        if (searchRoute(graph, circuit, 1, true)) {
            circuitSize = graph.vertexCount + 1;
            circuit[graph.vertexCount] = circuit[0];
            return true;
        }
    }
    circuitSize = 0;
    return false;
}

void printRoute(Graph& graph, int route[], int size) {
    cout << "{";
    for (int i = 0; i < size; i++) {
        if (i > 0) cout << ", ";
        cout << graph.name[route[i]];
    }
    cout << "}" << endl;
}

void addHamiltonianEdge(Graph& graph) {
    int f = findVertex(graph, "F");
    int c = findVertex(graph, "C");
    if (f != -1 && c != -1) {
        addEdge(graph, f, c);
        cout << "Added edge F-C." << endl;
    }
    else {
        cout << "The required F-C edge is not available for this graph." << endl;
    }
}
void runHamiltonianPart(Graph& graph) {
    cout << "\nHamiltonian Graph" << endl;
    int path[MAX_VERTICES], circuit[MAX_VERTICES];
    int pathSize, circuitSize;
    bool hasPath = findHamiltonianPath(graph, path, pathSize);
    bool hasCircuit = findHamiltonianCircuit(graph, circuit, circuitSize);
    cout << "Before modification:\nHamiltonian path: ";
    if (hasPath) printRoute(graph, path, pathSize);
    else cout << "Not found" << endl;
    cout << "Hamiltonian circuit: ";
    if (hasCircuit) printRoute(graph, circuit, circuitSize);
    else cout << "Not found. The bridge D-E prevents a circuit." << endl;
    addHamiltonianEdge(graph);
    bool fixedCircuit = findHamiltonianCircuit(graph, circuit, circuitSize);
    cout << "After modification:\nHamiltonian circuit: ";
    if (fixedCircuit) printRoute(graph, circuit, circuitSize);
    else cout << "Not found" << endl;
    int color[MAX_VERTICES], badFirst, badSecond;
    if (checkBipartite(graph, color, badFirst, badSecond)) {
        cout << "The modified graph is still bipartite." << endl;
        showBipartiteSets(graph, color);
    }
    else {
        cout << "The modified graph is not bipartite." << endl;
    }
}
