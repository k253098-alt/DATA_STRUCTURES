#include <iostream>
using namespace std;

class Graph{
	int matrix[10][10];
	int vertices;
	
public:
    
	Graph(int v){
		vertices = v;
		
		for(int i=0; i<vertices; i++){
			for(int j=0; j<vertices; j++){
				matrix[i][j] = 0;
			}
		}
	}
	
	void addEdge(int u, int v, int wt){
		matrix[u][v] = wt;
		matrix[v][u] = wt;
	}
	
	void dijkstra(int src){
		int dist[10];
		bool visited[10];
		
		for(int i=0; i<vertices; i++){
			dist[i] = 99999;
			visited[i] = false;
		}
		
		dist[src] = 0;
		
		for(int i=0; i<vertices; i++){
			int minDist = 99999;
			int u=-1;
			
			for(int j=0; j<vertices; j++){
				if(!visited[j] && dist[j] < minDist){
					minDist = dist[j];
					u = j;
				}
			}
			
			if(u==-1) break;
			
			visited[u] = true;
			
			for(int v=0; v<vertices; v++){
				if(matrix[u][v] != 0 && !visited[v]){
					if(dist[u] + matrix[u][v] < dist[v]){
						dist[v] = dist[u] + matrix[u][v];
					} 
				}
			}
		}
		
		cout<<"\nShortest Distances from vertex " <<src <<":\n";
		
		for(int i=0; i<vertices; i++){
			cout <<src <<" -> " << i << " = ";
			
			if(dist[i] == 99999){
			    cout<<"Unreachable";	
			} else {
				cout<<dist[i];
			}
			cout <<endl;
		}
	}
};

int main() {

    Graph g(5);

    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 2);
    g.addEdge(2, 3, 8);
    g.addEdge(2, 4, 2);
    g.addEdge(3, 4, 7);

    g.dijkstra(0);

    return 0;
}