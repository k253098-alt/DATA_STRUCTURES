
#include <iostream>
using namespace std;

class Graph {
    int matrix[10][10];
    int vertices;
    bool visited[10];

    // Manual Queue
    int queue[100];
    int front, rear;

public:

    Graph(int v) {
        vertices = v;

        front = 0;
        rear = -1;

        for(int i = 0; i < vertices; i++) {
            visited[i] = false;

            for(int j = 0; j < vertices; j++) {
                matrix[i][j] = 0;
            }
        }
    }

    // Add Undirected Edge
    void addEdge(int u, int v) {
        matrix[u][v] = 1;
        matrix[v][u] = 1;
    }

    // Enqueue
    void enqueue(int value) {
        queue[++rear] = value;
    }

    // Dequeue
    int dequeue() {
        return queue[front++];
    }

    // BFS Traversal
    void BFS(int src) {

        for(int i = 0; i < vertices; i++) {
            visited[i] = false;
        }

        front = 0;
        rear = -1;

        visited[src] = true;
        enqueue(src);

        cout << "BFS Traversal: ";

        while(front <= rear) {

            int u = dequeue();

            cout << u << " ";

            for(int v = 0; v < vertices; v++) {

                if(matrix[u][v] != 0 && !visited[v]) {

                    visited[v] = true;
                    enqueue(v);
                }
            }
        }

        cout << endl;
    }
};

int main() {

    Graph g(6);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);

    g.BFS(0);

    return 0;
}


class Graph {
    int matrix[10][10];
    int vertices;
    bool visited[10];

public:

    Graph(int v) {
        vertices = v;

        for(int i = 0; i < vertices; i++) {
            visited[i] = false;

            for(int j = 0; j < vertices; j++) {
                matrix[i][j] = 0;
            }
        }
    }

    // Add Undirected Edge
    void addEdge(int u, int v) {
        matrix[u][v] = 1;
        matrix[v][u] = 1;
    }

    // DFS using Recursion
    void DFS(int u) {

        visited[u] = true;

        cout << u << " ";

        for(int v = 0; v < vertices; v++) {

            if(matrix[u][v] != 0 && !visited[v]) {
                DFS(v);
            }
        }
    }

    // Start DFS
    void startDFS(int src) {

        for(int i = 0; i < vertices; i++) {
            visited[i] = false;
        }

        cout << "DFS Traversal: ";

        DFS(src);

        cout << endl;
    }
};


