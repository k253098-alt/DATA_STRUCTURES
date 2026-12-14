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

Node* deleteNode(Node* root, int val){
	if(root == nullptr){
	    cout<<"Id not found in then tree."<<endl;
	    return root;
	}
	
	if(val < root->data){
		root->left = deleteNode(root->left, val);
	}
	if(val > root->data){
		root->right = deleteNode(root->right, val);
	}
	
	if(root->left == nullptr && root->right != nullptr){
		Node* temp = root->right;
		delete root;
		return temp;
	}
	
	if(root->right == nullptr && root->left != nullptr){

	   Node* temp = root->left;
	   delete root;
	   return temp;
    }
	return root;
	
}

Node* BuildTree(){
	Node* root = nullptr;
	
	root = insert(root, 50);
	root = insert(root, 30);
	root = insert(root, 70);
	root = insert(root, 20);
	root = insert(root, 40);
	root = insert(root, 60);
	root = insert(root, 10);
	
	return root;
}

int main(){
    Node* root = nullptr;
    root = BuildTree();
    inOrder(root);
    deleteNode(root, 70);
    cout<<endl;
    inOrder(root);
    
    return 0;
}