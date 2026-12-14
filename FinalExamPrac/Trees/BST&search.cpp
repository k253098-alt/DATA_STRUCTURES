#include <iostream>
using namespace std;

class Node{
public:
	int data;
	Node* left;
	Node* right;
	
	Node(int value){
		data = value;
		left = right = nullptr;
	}
};

Node* insert(Node* root, int value){
	if(root == nullptr){
		return new Node(value);
	}
	
	if(value < root->data){
		root->left = insert(root->left, value);
	}
	if(value>root->data){
		root->right = insert(root->right, value);
		
	}
	return root;
}

void inOrder(Node* root){
	if(root == nullptr) return;
	
	inOrder(root->left);
	cout<<root->data <<" ";
	inOrder(root->right);
	
}

bool search(Node* root, int val){
	if(root == nullptr) return false;
	
	if(val == root->data) return true;
	if(val< root->data) return search(root->left, val);
	
	if(val > root->data) return search(root->right, val);
	
}

Node* BuildTree(){
	Node* root = nullptr;
	
	root = insert(root, 45);
	root = insert(root, 25);
	root = insert(root, 65);
	root = insert(root, 15);
	root = insert(root, 35);
	root = insert(root, 55);
	root = insert(root, 75);
	
	return root;
}

int main(){
	Node* root = BuildTree();
	int val;
	cout<<"Enter value to search: ";
	cin>>val;
	if(search(root, val)){
		cout<<"Value exist in the tree.";
	} else {
		cout<<"Value doesn't exist in the tree";
	}
	cout<<endl;
	
	inOrder(root);
}