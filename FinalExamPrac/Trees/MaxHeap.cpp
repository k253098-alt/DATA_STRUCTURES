#include <iostream>
using namespace std;

class MaxHeap{
	int heap[100];
	int count;
	
public:
    MaxHeap(){
    	count = 0;
	}
	
	void swap(int a, int b){
		int temp  = heap[a];
		heap[a] = heap[b];
		heap[b] = temp;
	}
	
	
	void insert(int priority){
		heap[count] = priority;
		count++;
	}
	
	void heapifyDown(int i, int size){
		while(true){
			int largest = i;
			int left = 2*i +1;
			int right = 2*i +2;
			
			if(left < size && heap[left] > heap[largest]) largest = left;
			if(right < size && heap[right] > heap[largest]) largest = right;
			if(largest == i)  break;
			swap(largest, i);
			i = largest;
			
		}
	}
	
	void heapSort(){
		for(int i=count/2 -1; i>= 0; i--){
			heapifyDown(i, count);
		}
		
		for(int i= count-1; i>0; i--){
			swap(0, i);
			heapifyDown(0, i);
		}
	}
	
	void display(){
		for(int i=0; i< count; i++){
			cout<<heap[i] <<" ";
		}
		cout<<endl;
	}
};

int main(){
	MaxHeap h;
	h.insert(40);
	h.insert(15);
	h.insert(30);
	h.insert(50);
	h.insert(60);
	h.insert(10);
	
	cout <<"Before Heap Sort: ";
	h.display();
	
	h.heapSort();
	
	cout<<"After heap Sort: ";
	h.display();
	
	return 0;
}