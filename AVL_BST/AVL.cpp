#include <iostream>
#include <queue>
#include <string>
using namespace std;

class Node{
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value){
        data = value;
        left = right = nullptr;
        height = 1;
    }
};

int rotations = 0;
bool show = true;

void note(string msg){
    if(show){
        cout<<msg<<endl;
    }
}

int getHeight(Node* n){
    if(n == nullptr) return 0;
    return n->height;
}

int getBalance(Node* n){
    if(n == nullptr) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

void update(Node* n){
    n->height = 1 + max(getHeight(n->left), getHeight(n->right));
}

Node* rotateRight(Node* y){
    Node* x = y->left;
    Node* t = x->right;
    x->right = y;
    y->left = t;
    update(y);
    update(x);
    rotations++;
    return x;
}

Node* rotateLeft(Node* x){
    Node* y = x->right;
    Node* t = y->left;
    y->left = x;
    x->right = t;
    update(x);
    update(y);
    rotations++;
    return y;
}

Node* rebalance(Node* root){
    update(root);
    int bf = getBalance(root);
    note("Balance factor of " + to_string(root->data) + " = " + to_string(bf));
    if(bf > 1){
        if(getBalance(root->left) >= 0){
            note("LL case at " + to_string(root->data) + ", right rotation");
            return rotateRight(root);
        }
        note("LR case at " + to_string(root->data) + ", left rotation then right rotation");
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if(bf < -1){
        if(getBalance(root->right) <= 0){
            note("RR case at " + to_string(root->data) + ", left rotation");
            return rotateLeft(root);
        }
        note("RL case at " + to_string(root->data) + ", right rotation then left rotation");
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

Node* insert(Node* root, int value){
    if(root == nullptr) return new Node(value);

    if(value < root->data) root->left = insert(root->left, value);
    else if(value > root->data) root->right = insert(root->right, value);
    else return root;
    return rebalance(root);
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
        if(root->left == nullptr || root->right == nullptr){
            Node* temp = root->left ? root->left : root->right;
            delete root;
            return temp;
        }
        Node* succ = root->right;
        while(succ->left != nullptr){
            succ = succ->left;
        }
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data);
    }
    return rebalance(root);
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

Node* insertShow(Node* root, int value){
    cout<<"Inserting "<<value<<endl;
    int before = rotations;
    root = insert(root, value);
    if(rotations == before){
        cout<<"No rotation required"<<endl;
    }
    return root;
}

Node* deleteShow(Node* root, int value){
    cout<<"Deleting "<<value<<endl;
    int before = rotations;
    root = deleteNode(root, value);
    if(rotations == before){
        cout<<"No rebalancing required"<<endl;
    }
    return root;
}

int main(){
    Node* root = nullptr;
    int arr[] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};
    for(int i = 0; i < 12; i++){
        root = insertShow(root, arr[i]);
    }
    root = deleteShow(root, 75);
    root = deleteShow(root, 65);
    root = deleteShow(root, 55);
    cout<<"Final Inorder: ";
    inOrder(root);
    cout<<endl;
    cout<<"Final Level order: ";
    levelOrder(root);
    cout<<endl;
    return 0;
}
