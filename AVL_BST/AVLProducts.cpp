#include <iostream>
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

void printBF(Node* root){
    if(root == nullptr) return;
    printBF(root->left);
    cout<<root->data<<"("<<getBalance(root)<<") ";
    printBF(root->right);
}

void report(Node* root, int done){
    if(root == nullptr){
        cout<<"Tree is empty"<<endl;
        return;
    }
    cout<<"Root: "<<root->data<<endl;
    cout<<"Height: "<<getHeight(root)<<endl;
    cout<<"Balance factors: ";
    printBF(root);
    cout<<endl;
    cout<<"Rotations in this operation: "<<done<<", total: "<<rotations<<endl;
}

Node* opInsert(Node* root, int value){
    cout<<"Insert "<<value<<endl;
    int before = rotations;
    root = insert(root, value);
    report(root, rotations - before);
    return root;
}

Node* opDelete(Node* root, int value){
    cout<<"Delete "<<value<<endl;
    int before = rotations;
    root = deleteNode(root, value);
    report(root, rotations - before);
    return root;
}

int main(){
    Node* root = nullptr;
    show = false;
    int arr[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    for(int i = 0; i < 11; i++){
        root = insert(root, arr[i]);
    }
    cout<<"Initial tree"<<endl;
    report(root, rotations);
    root = opInsert(root, 5);
    root = opInsert(root, 15);
    root = opInsert(root, 22);
    root = opInsert(root, 27);
    root = opDelete(root, 80);
    root = opInsert(root, 90);
    root = opInsert(root, 100);
    root = opDelete(root, 70);
    root = opDelete(root, 60);
    return 0;
}
