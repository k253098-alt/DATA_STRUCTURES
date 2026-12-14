#include <iostream>
using namespace std;

class MaxHeap{
public:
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
	
	void heapifyUp(int i){
		while(i > 0){
			int parentIdx = (i-1)/2;
			if(heap[parentIdx] >= heap[i]) break;
			swap(parentIdx, i);
			i = parentIdx;
		}
	}
	
	void insert(int priority){
		heap[count] = priority;
		heapifyUp(count);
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
	
	int extractMax(){
		if(count == 0) return -1;
		
		int max = heap[0];
		heap[0] = heap[count -1];
		count--;
		if(count > 0) heapifyDown(0, count);
		
		return max;
	}
	
	void display(){
		for(int i=0; i< count; i++){
			cout<<heap[i] <<" ";
		}
		cout<<endl;
	}
	
	void heapSort(){
		for(int i=count/2 -1; i>= 0; i--){
			heapifyDown(i, count);
		}
		
		for(int i=count-1; i>=0; i--){
			swap(0, i);
			heapifyDown(0, i);
		}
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
	
	cout <<"Max Heap: ";
	h.display();
	
	cout<<"Removed highest priority:" <<h.extractMax() <<endl;
	cout<<"Updates Heap: ";
	h.display();
	
	for(int i=0; i<6; i++){
		cout<<h.heap[i] << " ";
	}
	
	return 0;
}