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
	
	void prims(){
		int key[10];
		bool visited[10];
		int parent[10];
		
		for(int i=0; i<vertices; i++){
			key[i] = 99999;
			visited[i] = false;
			parent[i] = -1;
		}
		
		key[0] = 0;
		int totalCost = 0;
		
		for(int i=0; i<vertices; i++){
			int min = 99999;
			int u=-1;
			
			for(int j=0; j<vertices; j++){
				if(!visited[j] && key[j] < min){
					min = key[j];
					u = j;
				}
			}
			
			if(u == -1){
				cout<<"Graph is disconnected!"<<endl;
			}
			
			visited[u] = true;
			
			for(int v=0; v<vertices; v++){
				if(matrix[u][v] != 0 && !visited[v] && matrix[u][v] < key[v]){
					key[v] = matrix[u][v];
					parent[v] = u;
				}
			}
		}
		
		
		cout<<"\nPrim's MST:\n";
		for(int i=1; i<vertices; i++){
			cout << parent[i] << " - " <<i <<" : " 
			<<matrix[i][parent[i]] <<endl;
			
			totalCost += matrix[i][parent[i]];
		}
		cout <<"Total MST cost: " << totalCost << endl;
		
	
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

    g.prims();
    
	return 0;
}