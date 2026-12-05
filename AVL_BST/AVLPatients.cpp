#include <iostream>
#include <queue>
#include <string>
using namespace std;

class Node{
public:
    int key;
    Node* lc;
    Node* rc;
    int ht;

    Node(int num){
        key = num;
        lc = rc = nullptr;
        ht = 1;
    }
};

int rotCount = 0;
bool logging = true;

void logMsg(string msg){
    if(logging){
        cout<<msg<<endl;
    }
}

int heightOf(Node* n){
    if(n == nullptr) return 0;
    return n->ht;
}

int bfOf(Node* n){
    if(n == nullptr) return 0;
    return heightOf(n->lc) - heightOf(n->rc);
}

void refresh(Node* n){
    n->ht = 1 + max(heightOf(n->lc), heightOf(n->rc));
}

Node* rightRotate(Node* y){
    Node* x = y->lc;
    Node* t = x->rc;
    x->rc = y;
    y->lc = t;
    refresh(y);
    refresh(x);
    rotCount++;
    return x;
}

Node* leftRotate(Node* x){
    Node* y = x->rc;
    Node* t = y->lc;
    y->lc = x;
    x->rc = t;
    refresh(x);
    refresh(y);
    rotCount++;
    return y;
}

Node* fixNode(Node* rt){
    refresh(rt);
    int bf = bfOf(rt);
    logMsg("Balance factor of " + to_string(rt->key) + " = " + to_string(bf));
    if(bf > 1 && bfOf(rt->lc) >= 0){
        logMsg("LL case at " + to_string(rt->key) + ", right rotation");
        return rightRotate(rt);
    }
    if(bf > 1){
        logMsg("LR case at " + to_string(rt->key) + ", left rotation then right rotation");
        rt->lc = leftRotate(rt->lc);
        return rightRotate(rt);
    }
    if(bf < -1 && bfOf(rt->rc) <= 0){
        logMsg("RR case at " + to_string(rt->key) + ", left rotation");
        return leftRotate(rt);
    }
    if(bf < -1){
        logMsg("RL case at " + to_string(rt->key) + ", right rotation then left rotation");
        rt->rc = rightRotate(rt->rc);
        return leftRotate(rt);
    }
    return rt;
}

Node* addNode(Node* rt, int num){
    if(rt == nullptr){
        return new Node(num);
    }
    if(num < rt->key){
        rt->lc = addNode(rt->lc, num);
    }
    else if(num > rt->key){
        rt->rc = addNode(rt->rc, num);
    }
    else{
        return rt;
    }
    return fixNode(rt);
}

Node* removeNode(Node* rt, int num){
    if(!rt) return nullptr;
    if(num < rt->key) rt->lc = removeNode(rt->lc, num);
    else if(num > rt->key) rt->rc = removeNode(rt->rc, num);
    else if(rt->lc && rt->rc){
        Node* succ = rt->rc;
        while(succ->lc) succ = succ->lc;
        rt->key = succ->key;
        rt->rc = removeNode(rt->rc, succ->key);
    }
    else{
        Node* tmp = rt->lc ? rt->lc : rt->rc;
        delete rt;
        return tmp;
    }
    return fixNode(rt);
}

void showInorder(Node* rt){
    if(rt != nullptr){
        showInorder(rt->lc);
        cout<<rt->key<<" ";
        showInorder(rt->rc);
    }
}

void bfsPrint(Node* rt){
    if(rt == nullptr) return;
    queue<Node*> q;
    q.push(rt);
    while(!q.empty()){
        Node* cur = q.front();
        q.pop();
        cout<<cur->key<<" ";
        if(cur->lc) q.push(cur->lc);
        if(cur->rc) q.push(cur->rc);
    }
}

Node* addVerbose(Node* rt, int num){
    cout<<"Inserting "<<num<<endl;
    int before = rotCount;
    rt = addNode(rt, num);
    if(rotCount == before){
        cout<<"No rotation required"<<endl;
    }
    return rt;
}

Node* removeVerbose(Node* rt, int num){
    cout<<"Deleting "<<num<<endl;
    int before = rotCount;
    rt = removeNode(rt, num);
    if(rotCount == before){
        cout<<"No rebalancing required"<<endl;
    }
    return rt;
}

int main(){
    Node* rt = nullptr;
    rt = addVerbose(rt, 45);
    rt = addVerbose(rt, 25);
    rt = addVerbose(rt, 65);
    rt = addVerbose(rt, 15);
    rt = addVerbose(rt, 35);
    rt = addVerbose(rt, 55);
    rt = addVerbose(rt, 75);
    rt = addVerbose(rt, 10);
    rt = addVerbose(rt, 20);
    rt = addVerbose(rt, 30);
    rt = addVerbose(rt, 40);
    rt = addVerbose(rt, 5);
    rt = removeVerbose(rt, 75);
    rt = removeVerbose(rt, 65);
    rt = removeVerbose(rt, 55);
    cout<<"Final Inorder: ";
    showInorder(rt);
    cout<<endl;
    cout<<"Final Level order: ";
    bfsPrint(rt);
    cout<<endl;
    return 0;
}
