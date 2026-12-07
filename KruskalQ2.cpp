#include "KruskalQ2.h"
#include "BipartiteQ2.h"
#include "HamiltonianQ2.h"
using namespace std;

struct KruskalEdge { int first, second, weight; };

void setWeight(Graph& graph, string firstName, string secondName, int value) {
    int first = findVertex(graph, firstName);
    int second = findVertex(graph, secondName);
    if (first != -1 && second != -1)
        graph.weight[first][second] = graph.weight[second][first] = value;
}

void assignRequiredWeights(Graph& graph) {
    for (int i = 0; i < graph.vertexCount; i++)
        for (int j = 0; j < graph.vertexCount; j++)
            graph.weight[i][j] = 0;
    const string first[] = { "A","A","B","C","D","E","F","E","H","F","S1","S1","S2","S3","S3","S2" };
    const string second[] = { "B","C","D","D","E","F","G","H","G","C","C1","C2","C2","C3","C4","C3" };
    const int weight[] = { 4,6,5,3,8,2,7,3,4,9,2,4,1,3,5,6 };
    for (int i = 0; i < 16; i++)
        setWeight(graph, first[i], second[i], weight[i]);
}

void printWeightedMatrix(Graph& graph) {
    cout << "\nWeighted Matrix\n     ";
    for (int i = 0; i < graph.vertexCount; i++) cout << graph.name[i] << " ";
    cout << endl;

    for (int i = 0; i < graph.vertexCount; i++) {
        cout << graph.name[i] << "    ";
        for (int j = 0; j < graph.vertexCount; j++) cout << graph.weight[i][j] << " ";
        cout << endl;
    }
}

int findRoot(int parent[], int vertex) {
    while (parent[vertex] != vertex) {
        parent[vertex] = parent[parent[vertex]];
        vertex = parent[vertex];
    }
    return vertex;
}
bool joinSets(int parent[], int first, int second) {
    first = findRoot(parent, first);
    second = findRoot(parent, second);
    if (first == second) return false;
    parent[first] = second;
    return true;
}

void makeConnected(Graph& graph) {
    int component[MAX_VERTICES];
    for (int i = 0; i < graph.vertexCount; i++) component[i] = -1;
    int components = 0;
    for (int start = 0; start < graph.vertexCount; start++) {
        if (component[start] != -1) continue;
        int queue[MAX_VERTICES], front = 0, back = 0;
        queue[back++] = start;
        component[start] = components;
        while (front < back) {
            int current = queue[front++];
            for (int next = 0; next < graph.vertexCount; next++) {
                if (graph.matrix[current][next] == 1 && component[next] == -1) {
                    component[next] = components;
                    queue[back++] = next;
                }
            }
        }
        components++;
    }

    if (components <= 1) {
        cout << "The graph is already connected." << endl;
        return;
    }
    int first = -1, second = -1;
    int s2 = findVertex(graph, "S2"), c3 = findVertex(graph, "C3");
    if (s2 != -1 && c3 != -1 && graph.matrix[s2][c3] == 0) {
        first = s2;
        second = c3;
    }
    for (int i = 0; i < graph.vertexCount && first == -1; i++)
        for (int j = i + 1; j < graph.vertexCount; j++)
            if (component[i] != component[j]) {
                first = i;
                second = j;
                break;
            }
    if (first != -1) {
        addEdge(graph, first, second);
        graph.weight[first][second] = graph.weight[second][first] = 6;
        cout << "The graph was disconnected." << endl;
        cout << "Added connecting edge " << graph.name[first] << "-"
            << graph.name[second] << " with weight 6." << endl;
    }
}

void sortEdges(KruskalEdge edges[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < count; j++)
            if (edges[j].weight < edges[smallest].weight) smallest = j;
        KruskalEdge temp = edges[i];
        edges[i] = edges[smallest];
        edges[smallest] = temp;
    }
}

void runKruskal(Graph& graph) {
    KruskalEdge edges[MAX_EDGES], mst[MAX_VERTICES];
    int edgeCount = 0;
    for (int i = 0; i < graph.vertexCount; i++)
        for (int j = i + 1; j < graph.vertexCount; j++)
            if (graph.matrix[i][j] == 1 && graph.weight[i][j] > 0) {
                edges[edgeCount].first = i;
                edges[edgeCount].second = j;
                edges[edgeCount].weight = graph.weight[i][j];
                edgeCount++;
            }
    sortEdges(edges, edgeCount);
    int parent[MAX_VERTICES];
    for (int i = 0; i < graph.vertexCount; i++) parent[i] = i;
    int chosen = 0, total = 0;
    cout << "\nKruskal edge decisions" << endl;
    for (int i = 0; i < edgeCount; i++) {
        bool accepted = joinSets(parent, edges[i].first, edges[i].second);
        cout << graph.name[edges[i].first] << "-" << graph.name[edges[i].second]<< " weight " << edges[i].weight;
        if (accepted) {
            cout << " accepted" << endl;
            total += edges[i].weight;
            mst[chosen++] = edges[i];
        }
        else cout << " rejected because it makes a cycle" << endl;
    }
    cout << "\nMST edges:" << endl;
    for (int i = 0; i < chosen; i++)
        cout << graph.name[mst[i].first] << "-" << graph.name[mst[i].second]<< " weight " << mst[i].weight << endl;
    cout << "Total weight = " << total << endl;
    cout << "Number of MST edges = " << chosen << endl;
}
void runKruskalPart(Graph& graph) {
    cout << "\nKruskal and MST" << endl;
    int e = findVertex(graph, "E");
    int g = findVertex(graph, "G");
    int h = findVertex(graph, "H");
    if (e != -1 && g != -1 && h == -1 && graph.matrix[e][g] == 1) {
        cout << "Preparing Graph 1 " << endl;
        subdivideEdge(graph, e, g);
        addHamiltonianEdge(graph);
    }
    assignRequiredWeights(graph);
    makeConnected(graph);
    assignRequiredWeights(graph);
    printWeightedMatrix(graph);
    runKruskal(graph);
}
