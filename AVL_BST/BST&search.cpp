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

bool search(Node* root, int val){
    if(root == nullptr) return false;

    if(val == root->data) return true;
    if(val < root->data) return search(root->left, val);
    return search(root->right, val);
}

int main(){
    Node* root = nullptr;
    int arr[] = {45, 25, 65, 15, 35, 55, 75};
    for(int i = 0; i < 7; i++){
        root = insert(root, arr[i]);
    }
    int inp;
    for(int t = 0; t < 2; t++){
        cout<<"Enter book ID to search: ";
        cin>>inp;
        if(search(root, inp)){
            cout<<"Book "<<inp<<" exists in the library"<<endl;
        }
        else{
            cout<<"Book "<<inp<<" does not exist in the library"<<endl;
        }
    }
    return 0;
}
