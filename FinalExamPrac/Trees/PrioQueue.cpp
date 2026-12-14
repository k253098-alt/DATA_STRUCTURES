#include <iostream>
using namespace std;

class PrQueue{
public:
	int p[100];
	int id[100];
	int n;
	
	PrQueue(){
		n = 0;
	}
	
	void swap(int a, int b){
		int temp = p[a];
		p[a] = p[b];
		p[b] = temp;
		
		temp = id[a];
		id[a] = id[b];
		id[b] = temp;
	}
	
	void heapifyUp(int i){
		while(i > 0){
			int parent = (i-1)/2;
		    if(p[i] >= p[parent]) break;
		    swap(i, parent);
		    i = parent;
		}
		
	}
	
	void insert(int priority, int Id){
		p[n] = priority;
		id[n] = Id;
		n++;
		
		heapifyUp(n-1);
	}
	
	void heapifyDown(int i){
		while(true){
			int left = i*2 +1;
			int right = i*2 +2;
			
			int largest = i;
			if(left < n && p[left] < p[largest]) largest = left;
			if(right < n && p[right] < p[largest]) largest = right;
			if(largest == i) break;
			
			swap(largest, i);
			i = largest;
		}
	}
	
	void remove(){
		
		id[0] = id[n-1];
		p[0] = p[n-1];
		n--;
		
		if(n>0) heapifyDown(0);
	}
	
	void display(){
		cout <<"Id       Priority" <<endl;
		for(int i =0; i<n; i++){
			cout<<id[i] <<"      " <<p[i] <<endl;
		}
	}
};

int main(){
		PrQueue PQ;
		PQ.insert(4, 301);
		PQ.insert(5, 302);
		PQ.insert(1, 303);
		PQ.insert(7, 304);
		PQ.insert(10, 305);
		PQ.insert(2, 306);
		PQ.insert(9, 307);
		
		cout<<"Queue:" <<endl;
		PQ.display();
		
		cout<<"Urgent patient: " <<endl;
		cout<<"Id : " <<PQ.id[0] <<endl;
		cout<<"Priority : " <<PQ.p[0] <<endl;
		PQ.remove();
		
		cout<<"The next most urgent patient: " <<endl;
		cout<<"Id : "<<PQ.id[0] <<endl;
		cout<<"Priority : "<<PQ.p[0] <<endl;
		
		PQ.remove();
		
		cout<<"Updated Queue:" <<endl;
		PQ.display();
    return 0;
    
}