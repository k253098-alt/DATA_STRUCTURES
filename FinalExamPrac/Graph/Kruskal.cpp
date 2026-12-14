
#include<iostream>
using namespace std;

class Graph{
    int edges[20][3];
    int vertices;
    int edgeCount;

public:

    Graph(int v){
        vertices = v;
        edgeCount = 0;
    }

    void addEdge(int u, int v, int wt){
        edges[edgeCount][0] = u;
        edges[edgeCount][1] = v;
        edges[edgeCount][2] = wt;
        edgeCount++;
    }

    void sortEdges(){
        for(int i=0; i<edgeCount-1; i++){
            for(int j=0; j<edgeCount-i-1; j++){

                if(edges[j][2] > edges[j+1][2]){

                    for(int k=0; k<3; k++){
                        int temp = edges[j][k];
                        edges[j][k] = edges[j+1][k];
                        edges[j+1][k] = temp;
                    }
                }
            }
        }
    }

    int find(int parent[], int i){
        while(parent[i] != i){
            i = parent[i];
        }
        return i;
    }

    void unite(int parent[], int u, int v){
        int a = find(parent, u);
        int b = find(parent, v);

        parent[a] = b;
    }

    void kruskal(){

        int parent[10];

        for(int i=0; i<vertices; i++){
            parent[i] = i;
        }

        sortEdges();

        int total = 0;
        int count = 0;

        cout << "Minimum Spanning Tree:\n";

        for(int i=0; i<edgeCount && count<vertices-1; i++){

            int u = edges[i][0];
            int v = edges[i][1];
            int wt = edges[i][2];

            int a = find(parent, u);
            int b = find(parent, v);

            if(a != b){

                cout << u << " - " << v << " = " << wt << endl;

                total += wt;
                count++;

                unite(parent, u, v);
            }
        }

        if(count != vertices-1){
            cout << "Graph is disconnected";
            return;
        }

        cout << "Total MST Weight = " << total;
    }
};

int main(){

    Graph g(5);

    g.addEdge(0, 1, 2);
    g.addEdge(0, 3, 6);
    g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 8);
    g.addEdge(1, 4, 5);
    g.addEdge(2, 4, 7);
    g.addEdge(3, 4, 9);

    g.kruskal();

    return 0;
}
