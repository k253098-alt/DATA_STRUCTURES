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

Node* minNode(Node* root){
    while(root->left != nullptr){
        root = root->left;
    }
    return root;
}

Node* deleteNode(Node* root, int value){
    if(root == nullptr) return nullptr;

    if(value < root->data){
        root->left = deleteNode(root->left, value);
    }
    else if(value > root->data){
        root->right = deleteNode(root->right, value);
    }
    else{
        if(root->left == nullptr){
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if(root->right == nullptr){
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* succ = minNode(root->right);
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data);
    }
    return root;
}

int main(){
    Node* root = nullptr;
    int arr[] = {50, 30, 70, 20, 40, 60, 80};
    for(int i = 0; i < 7; i++){
        root = insert(root, arr[i]);
    }
    cout<<"Before deletion: ";
    inOrder(root);
    cout<<endl;
    int inp;
    cout<<"Enter employee ID to delete: ";
    cin>>inp;
    root = deleteNode(root, inp);
    cout<<"After deletion: ";
    inOrder(root);
    cout<<endl;
    return 0;
}
