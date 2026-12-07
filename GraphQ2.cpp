#include "GraphQ2.h"
using namespace std;

void clearGraph(Graph& graph) {
    graph.vertexCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        graph.name[i] = "";
        for (int j = 0; j < MAX_VERTICES; j++) {
            graph.matrix[i][j] = 0;
            graph.weight[i][j] = 0;
        }
    }
}

void addVertex(Graph& graph, string name) {
    if (graph.vertexCount < MAX_VERTICES)
        graph.name[graph.vertexCount++] = name;
}

void addEdge(Graph& graph, int first, int second) {
    if (first >= 0 && second >= 0 &&
        first < graph.vertexCount && second < graph.vertexCount && first != second) {
        graph.matrix[first][second] = graph.matrix[second][first] = 1;
    }
}

int findVertex(Graph& graph, string name) {
    for (int i = 0; i < graph.vertexCount; i++)
        if (graph.name[i] == name) return i;
    return -1;
}

void printMatrix(Graph& graph) {
    cout << "\nAdjacency Matrix\n     ";
    for (int i = 0; i < graph.vertexCount; i++) cout << graph.name[i] << " ";
    cout << endl;

    for (int i = 0; i < graph.vertexCount; i++) {
        cout << graph.name[i] << "    ";
        for (int j = 0; j < graph.vertexCount; j++)
            cout << graph.matrix[i][j] << " ";
        cout << endl;
    }
}
void printSet(Graph& graph, int color[], int wantedColor) {
    cout << "{";
    bool first = true;
    for (int i = 0; i < graph.vertexCount; i++) {
        if (color[i] == wantedColor) {
            if (!first) cout << ", ";
            cout << graph.name[i];
            first = false;
        }
    }
    cout << "}";
}

void makeTestGraphOne(Graph& graph) {
    clearGraph(graph);
    const string names[] = { "A", "B", "C", "D", "E", "F", "G" };
    const int edges[][2] = { {0,1}, {0,2}, {1,3}, {2,3},
                            {3,4}, {4,5}, {4,6}, {5,6} };

    for (int i = 0; i < 7; i++) addVertex(graph, names[i]);
    for (int i = 0; i < 8; i++) addEdge(graph, edges[i][0], edges[i][1]);
}

void makeTestGraphTwo(Graph& graph) {
    clearGraph(graph);
    const string names[] = { "S1", "S2", "S3", "C1", "C2", "C3", "C4" };
    const int edges[][2] = { {0,3}, {0,4}, {1,4}, {2,5}, {2,6} };

    for (int i = 0; i < 7; i++) addVertex(graph, names[i]);
    for (int i = 0; i < 5; i++) addEdge(graph, edges[i][0], edges[i][1]);
}

void readCustomGraph(Graph& graph) {
    clearGraph(graph);
    int vertexCount, edgeCount;
    cout << "Enter number of vertices (maximum 20): ";
    cin >> vertexCount;
    if (vertexCount < 1 || vertexCount > MAX_VERTICES) {
        cout << "Invalid number of vertices." << endl;
        return;
    }
    for (int i = 0; i < vertexCount; i++) {
        string name;
        cout << "Enter name of vertex " << i + 1 << ": ";
        cin >> name;
        addVertex(graph, name);
    }
    cout << "Enter number of edges: ";
    cin >> edgeCount;
    for (int i = 0; i < edgeCount; i++) {
        string firstName, secondName;
        cout << "Enter edge " << i + 1 << " endpoints: ";
        cin >> firstName >> secondName;
        int first = findVertex(graph, firstName);
        int second = findVertex(graph, secondName);
        if (first == -1 || second == -1)
            cout << "One endpoint was not found. Edge skipped." << endl;
        else
            addEdge(graph, first, second);
    }
}
void chooseGraph(Graph& graph) {
    int choice;
    cout << "Choose the graph\n"
        << "1. Test Graph 1\n"
        << "2. Test Graph 2\n"
        << "3. Enter a custom graph\n"
        << "Enter your choice: ";
    cin >> choice;
    if (choice == 1) makeTestGraphOne(graph);
    else if (choice == 2) makeTestGraphTwo(graph);
    else if (choice == 3) readCustomGraph(graph);
    else {
        cout << "Invalid choice. Test Graph 1 will be loaded." << endl;
        makeTestGraphOne(graph);
    }
}
