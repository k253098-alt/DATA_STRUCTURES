#include <iostream>
using namespace std;

class Node{
public:
	int num;
	string name;
	Node* next;
	
	Node(string nam, int n){
		name = nam;
		num = n;
		next = nullptr;
	}
};

class HashTable{
    Node* hashTable[10];
	
public:
	HashTable(){
		for(int i=0; i<10; i++){
		    hashTable[i] = nullptr;
	    }
	}
	
	int hashFun(int key){
	    return key%10;
	}
	
	void insert(string name, int num){
		int idx = hashFun(num);
		Node* temp = hashTable[idx];
		
		while(temp!= nullptr){
			if(temp->num == num){
				cout<<"Application number already exists!\n";
                return;
			}
			temp = temp->next;
		}
		
		Node* node = new Node(name, num);
		
		if(hashTable[idx] == nullptr){
			hashTable[idx] = node;
		} else {
			temp = hashTable[idx];
			hashTable[idx] = node;
			hashTable[idx]->next = temp;
		}
		cout<<"Record inserted,\n";
	}
	
	void deleteNode(int key){
		int idx = hashFun(key);
		if(hashTable[idx] == nullptr){
			cout<<"Application number does not exist!\n";
			return;
		} else {
			Node* pre = nullptr;
			Node* curr = hashTable[idx];
			while(curr != nullptr){
				if(curr->num == key){
					if(pre == nullptr){
						hashTable[idx] = curr->next;
						
					} else {
						pre->next = curr->next;
					}
					delete curr;
			        cout<<"Record deleted.\n";
				    return;
				}
				pre = curr;
				curr = curr->next;

			}
			
			cout<<"Application number does not exist!\n";
		}
	}
	
	Node* search(int key){
		int idx = hashFun(key);
		
		Node* temp = hashTable[idx];
			while(temp != nullptr){
				if(temp->num == key){
			        cout<<"Name: " << temp->name<<endl;
			        cout<<"App no:  " <<temp->num <<endl;
				    return temp;
				}
				temp = temp->next;
			}
			cout<<"Application number not found!\n";
			return nullptr;
	}
	
	void display(){
		for(int i=0; i<10; i++){
			cout<<i<<" -> ";
			Node* temp = hashTable[i];
			while(temp != nullptr){
				cout<<temp->num <<", " <<temp->name;
				temp = temp->next;
			}
		}
	}
	
};

int main(){
	HashTable h;
	
	h.insert("Ali", 27);
    h.insert("Sara", 37);
    h.insert("Ahmed", 17);
    h.insert("Hina", 42);
    h.insert("Zain", 52);
    h.insert("Ayesha", 62);
    h.insert("Usman", 34);
    h.insert("Fatima", 44);
    h.insert("Hamza", 54);
    h.insert("Maryam", 24);
    
    cout<<"\nSearching 62:\n";
    h.search(62);

    cout<<"Searching 72:\n";
    h.search(72);

    cout<<"Deleting 27:\n";
    h.deleteNode(27);

    cout<<"Deleting 54:\n";
    h.deleteNode(54);

    cout<<"Inserting 47:\n";
    h.insert("Daniyal", 47);

    cout<<"Trying duplicate application number 47:\n";
    h.insert("Another Student", 47);

    cout<<"Searching 37:\n";
    h.search(37);

    cout<<"Searching 54:\n";
    h.search(54);

    cout<<"Searching 47:\n";
    h.search(47);

    h.display();

    return 0;
}	