#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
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

int rotations = 0;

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

void levelOrder(Node* root){
    if(root == nullptr) return;
    queue<Node*> q;
    q.push(root);
    while(!q.empty()){
        Node* cur = q.front();
        q.pop();
        cout<<cur->data<<" ";
        if(cur->left) q.push(cur->left);
        if(cur->right) q.push(cur->right);
    }
}

int height(Node* root){
    if(root == nullptr) return 0;
    return 1 + max(height(root->left), height(root->right));
}

int balanceFactor(Node* root){
    if(root == nullptr) return 0;
    return height(root->left) - height(root->right);
}

void showBalance(Node* root){
    if(root == nullptr) return;
    showBalance(root->left);
    cout<<root->data<<"("<<balanceFactor(root)<<") ";
    showBalance(root->right);
}

Node* rotateRight(Node* y){
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    rotations++;
    return x;
}

Node* rotateLeft(Node* x){
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    rotations++;
    return y;
}

Node* balanceTree(Node* root){
    if(root == nullptr) return nullptr;

    root->left = balanceTree(root->left);
    root->right = balanceTree(root->right);
    int bf = balanceFactor(root);
    if(bf > 1){
        if(balanceFactor(root->left) < 0){
            root->left = rotateLeft(root->left);
        }
        root = rotateRight(root);
        return balanceTree(root);
    }
    if(bf < -1){
        if(balanceFactor(root->right) > 0){
            root->right = rotateRight(root->right);
        }
        root = rotateLeft(root);
        return balanceTree(root);
    }
    return root;
}

void collectNodes(Node* root, vector<Node*>& out){
    if(root == nullptr) return;
    collectNodes(root->left, out);
    out.push_back(root);
    collectNodes(root->right, out);
}

bool allBalanced(Node* root){
    if(root == nullptr) return true;
    int bf = balanceFactor(root);
    if(bf < -1 || bf > 1) return false;
    return allBalanced(root->left) && allBalanced(root->right);
}

int main(){
    Node* root = nullptr;
    int arr[] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};
    for(int i = 0; i < 10; i++){
        root = insert(root, arr[i]);
    }
    vector<Node*> before;
    collectNodes(root, before);
    cout<<"BST Inorder: ";
    inOrder(root);
    cout<<endl;
    cout<<"BST Height: "<<height(root)<<endl;
    cout<<"BST Balance factors: ";
    showBalance(root);
    cout<<endl;
    root = balanceTree(root);
    cout<<"AVL Inorder: ";
    inOrder(root);
    cout<<endl;
    cout<<"AVL Level order: ";
    levelOrder(root);
    cout<<endl;
    cout<<"AVL Height: "<<height(root)<<endl;
    cout<<"AVL Balance factors: ";
    showBalance(root);
    cout<<endl;
    cout<<"Rotations performed: "<<rotations<<endl;
    vector<Node*> after;
    collectNodes(root, after);
    bool sorted = true;
    for(int i = 1; i < (int)after.size(); i++){
        if(after[i - 1]->data >= after[i]->data){
            sorted = false;
        }
    }
    sort(before.begin(), before.end());
    vector<Node*> check = after;
    sort(check.begin(), check.end());
    cout<<"Inorder sorted: "<<(sorted ? "Yes" : "No")<<endl;
    cout<<"All balance factors in -1, 0, 1: "<<(allBalanced(root) ? "Yes" : "No")<<endl;
    cout<<"All original nodes preserved: "<<(before == check ? "Yes" : "No")<<endl;
    return 0;
}
