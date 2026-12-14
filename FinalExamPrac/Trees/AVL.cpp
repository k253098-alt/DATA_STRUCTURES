
#include<iostream>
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

int hight(Node* root){
    if(root == nullptr) return 0;

    return root->height;
}

int getBalance(Node* root){
    if(root == nullptr) return 0;

    return hight(root->left) - hight(root->right);
}

Node* rightRotate(Node* y){
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(hight(y->left), hight(y->right)) + 1;
    x->height = max(hight(x->left), hight(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x){
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(hight(x->left), hight(x->right)) + 1;
    y->height = max(hight(y->left), hight(y->right)) + 1;

    return y;
}

Node* insert(Node* root, int value){
    if(root == nullptr){
        return new Node(value);
    }

    if(value < root->data){
        root->left = insert(root->left, value);
    }
    else if(value > root->data){
        root->right = insert(root->right, value);
    }

    root->height = max(hight(root->left), hight(root->right)) + 1;

    int balance = getBalance(root);

    cout<<"Balance Factor of "<<root->data<<" = "<<balance<<endl;

    if(balance > 1 && value < root->left->data){
        cout<<"LL Rotation at "<<root->data<<endl;
        return rightRotate(root);
    }

    if(balance < -1 && value > root->right->data){
        cout<<"RR Rotation at "<<root->data<<endl;
        return leftRotate(root);
    }

    if(balance > 1 && value > root->left->data){
        cout<<"LR Rotation at "<<root->data<<endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(balance < -1 && value < root->right->data){
        cout<<"RL Rotation at "<<root->data<<endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inOrder(Node* root){
    if(root == nullptr) return;

    inOrder(root->left);
    cout<<root->data<<" ";
    inOrder(root->right);
}

Node* inOrderSucc(Node* root){
    while(root != nullptr && root->left != nullptr){
        root = root->left;
    }

    return root;
}

Node* delNode(Node* root, int key){
    if(root == nullptr) return nullptr;

    if(key < root->data){
        root->left = delNode(root->left, key);
    }
    else if(key > root->data){
        root->right = delNode(root->right, key);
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

        Node* temp = inOrderSucc(root->right);

        root->data = temp->data;

        root->right = delNode(root->right, temp->data);
    }

    root->height = max(hight(root->left), hight(root->right)) + 1;

    int balance = getBalance(root);

    cout<<"Balance Factor of "<<root->data<<" = "<<balance<<endl;

    if(balance > 1 && getBalance(root->left) >= 0){
        cout<<"LL Rotation at "<<root->data<<endl;
        return rightRotate(root);
    }

    if(balance > 1 && getBalance(root->left) < 0){
        cout<<"LR Rotation at "<<root->data<<endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(balance < -1 && getBalance(root->right) <= 0){
        cout<<"RR Rotation at "<<root->data<<endl;
        return leftRotate(root);
    }

    if(balance < -1 && getBalance(root->right) > 0){
        cout<<"RL Rotation at "<<root->data<<endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void levelOrder(Node* root){
    if(root == nullptr) return;

    Node* arr[100];
    int front = 0, rear = 0;

    arr[rear++] = root;

    while(front < rear){
        Node* temp = arr[front++];

        cout<<temp->data<<" ";

        if(temp->left != nullptr){
            arr[rear++] = temp->left;
        }

        if(temp->right != nullptr){
            arr[rear++] = temp->right;
        }
    }
}

int main(){
    Node* root = nullptr;

    int arr[] = {45,25,65,15,35,55,75,10,20,30,40,5};

    cout<<"Insertion:"<<endl;

    for(int i=0; i<12; i++){
        cout<<"\nInserting "<<arr[i]<<endl;
        root = insert(root, arr[i]);
    }

    cout<<"\nInorder Before Deletion: ";
    inOrder(root);

    int del[] = {75,65,55};

    cout<<"\n\nDeletion:"<<endl;

    for(int i=0; i<3; i++){
        cout<<"\nDeleting "<<del[i]<<endl;
        root = delNode(root, del[i]);
    }

    cout<<"\n\nFinal Inorder Traversal: ";
    inOrder(root);

    cout<<"\n\nFinal Level Order Traversal: ";
    levelOrder(root);

    cout<<endl;

    return 0;
}
