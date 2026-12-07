#include "GraphQ2.h"
#include "BipartiteQ2.h"
#include "HamiltonianQ2.h"
#include "KruskalQ2.h"
using namespace std;

void runGraphMenu()
{
    Graph graph;
    clearGraph(graph);
    chooseGraph(graph);
    int choice;
    do
    {
        cout << endl;
        cout << "========================================" << endl;
        cout << "Ali and Abdur Rehman Graph Menu" << endl;
        cout << "========================================" << endl;
        cout << "1. Check and fix bipartite graph" << endl;
        cout << "2. Check and make Hamiltonian graph" << endl;
        cout << "3. Prepare graph and find MST with Kruskal" << endl;
        cout << "4. Show current adjacency matrix" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1)
        {
            runBipartitePart(graph);
        }
        else if (choice == 2)
        {
            runHamiltonianPart(graph);
        }
        else if (choice == 3)
        {
            runKruskalPart(graph);
        }
        else if (choice == 4)
        {
            printMatrix(graph);
        }
        else if (choice != 0)
        {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

int main()
{
    cout << "Discrete Structures Semester Project" << endl;
    runGraphMenu();
    cout << "Program ended." << endl;
    system("pause>0");
    return 0;
}
