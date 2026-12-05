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
    if(value > root->data){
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

int main(){
    Node* root = nullptr;
    int arr[] = {50, 30, 70, 20, 40, 60, 80};
    for(int i = 0; i < 7; i++){
        root = insert(root, arr[i]);
    }
    cout<<"Initial BST: ";
    inOrder(root);
    cout<<endl;
    int inp;
    cout<<"Enter new roll number: ";
    cin>>inp;
    root = insert(root, inp);
    cout<<"Updated BST: ";
    inOrder(root);
    cout<<endl;
    return 0;
}
