#include <iostream>
using namespace std;

class Node{
public:
	int data;
	Node* left;
	Node* right;
	
	Node(int val){
		data = val;
		left = right = nullptr;
	}	
};

Node* insert(Node* root, int val){
	if(root == nullptr) return new Node(val);
	
	if(val < root->data){
		root->left = insert(root->left, val);
	}
	if(val > root->data){
		root->right = insert(root->right, val);
	}
	
	return root;
}

void inOrder(Node* root){
	if(root == nullptr) return;
	
	inOrder(root->left);
	cout<<root->data<<" ";
	inOrder(root->right);
	
}

Node* buildTree(){
	Node* root = nullptr;
	root = insert(root, 50);
	root = insert(root, 30);
	root = insert(root, 70);
	root = insert(root, 20);
	root = insert(root, 40);
	root = insert(root, 60);
	root = insert(root, 80);
	
	inOrder(root);
	cout <<endl;
	int n;
	cout<<"Enter roll no to insert: ";
	cin>>n;
	insert(root, n);
	inOrder(root);
	
}

int main(){
	
	buildTree();
	return 0;
}