#include <iostream>
#include <queue>
#include <string>
#include <vector>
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

Node* search(Node* root, int key){
    if(root == nullptr || root->data == key) return root;
    if(key < root->data) return search(root->left, key);
    return search(root->right, key);
}

void getLeaves(Node* root, vector<int>& out){
    if(root == nullptr) return;
    getLeaves(root->left, out);
    if(root->left == nullptr && root->right == nullptr){
        out.push_back(root->data);
    }
    getLeaves(root->right, out);
}

void printBF(Node* root){
    if(root == nullptr) return;
    printBF(root->left);
    cout<<root->data<<"("<<getBalance(root)<<") ";
    printBF(root->right);
}

int main(){
    Node* root = nullptr;
    show = false;
    int arr[] = {40, 20, 60, 10, 30, 50, 70, 25, 35};
    for(int i = 0; i < 9; i++){
        root = insert(root, arr[i]);
    }
    cout<<"Initial Inorder: ";
    inOrder(root);
    cout<<endl;
    int keys[] = {25, 55, 70};
    for(int i = 0; i < 3; i++){
        Node* res = search(root, keys[i]);
        if(res != nullptr){
            cout<<keys[i]<<" found"<<endl;
        }
        else{
            cout<<keys[i]<<" not found"<<endl;
        }
    }
    cout<<"Deleting root "<<root->data<<endl;
    root = deleteNode(root, root->data);
    cout<<"New root: "<<root->data<<endl;
    root = insert(root, 15);
    root = insert(root, 5);
    root = insert(root, 65);
    root = insert(root, 75);
    root = insert(root, 80);
    vector<int> leaves;
    getLeaves(root, leaves);
    cout<<"Leaves before deletion: ";
    for(int i = 0; i < (int)leaves.size(); i++){
        cout<<leaves[i]<<" ";
    }
    cout<<endl;
    for(int i = 0; i < (int)leaves.size(); i++){
        if(leaves[i] > 60){
            cout<<"Deleting leaf "<<leaves[i]<<endl;
            root = deleteNode(root, leaves[i]);
        }
    }
    cout<<"Final Inorder: ";
    inOrder(root);
    cout<<endl;
    cout<<"Final Level order: ";
    levelOrder(root);
    cout<<endl;
    cout<<"Balance factors: ";
    printBF(root);
    cout<<endl;
    cout<<"Height: "<<getHeight(root)<<endl;
    vector<int> finalLeaves;
    getLeaves(root, finalLeaves);
    cout<<"Leaf nodes in ascending order: ";
    for(int i = 0; i < (int)finalLeaves.size(); i++){
        cout<<finalLeaves[i]<<" ";
    }
    cout<<endl;
    return 0;
}
