#include <iostream>
using namespace std;
class HashTable{
    int hashTable[11];
    int status[11];
    
public:
    HashTable(){
        for(int i=0;i<11;i++){
            hashTable[i]=-1;
            status[i]=0;
        }
    }
    
    int hashFun(int key,int i){
        return (key%11+i*i)%11;
    }
    
    void insert(int key){
        int deletedIdx=-1;
        for(int i=0;i<11;i++){
            int idx=hashFun(key,i);
            if(status[idx]==1){
                if(hashTable[idx]==key){
                    cout<<"Transaction already exists!\n";
                    return;
                }
            }else if(status[idx]==2){
                if(deletedIdx==-1){
                    deletedIdx=idx;
                }
            }else{
                if(deletedIdx!=-1){
                    idx=deletedIdx;
                }
                hashTable[idx]=key;
                status[idx]=1;
                cout<<"Transaction inserted.\n";
                return;
            }
        }
        if(deletedIdx!=-1){
            hashTable[deletedIdx]=key;
            status[deletedIdx]=1;
            cout<<"Transaction inserted.\n";
            return;
        }
        cout<<"Hash table is full!\n";
    }
    
    void search(int key){
        for(int i=0;i<11;i++){
            int idx=hashFun(key,i);
            if(status[idx]==0){
                break;
            }
            if(status[idx]==1 && hashTable[idx]==key){
                cout<<"Transaction found: "<<hashTable[idx]<<endl;
                return;
            }
        }
        cout<<"Transaction not found!\n";
    }
    
    void deleteNode(int key){
        for(int i=0;i<11;i++){
            int idx=hashFun(key,i);
            if(status[idx]==0){
                break;
            }
            if(status[idx]==1 && hashTable[idx]==key){
                status[idx]=2;
                cout<<"Transaction deleted.\n";
                return;
            }
        }
        cout<<"Transaction does not exist!\n";
    }
    
    void display(){
        for(int i=0;i<11;i++){
            cout<<i<<" -> ";
            if(status[i]==0){
                cout<<"EMPTY";
            }else if(status[i]==1){
                cout<<hashTable[i]<<" (OCCUPIED)";
            }else{
                cout<<"DELETED";
            }
            cout<<endl;
        }
    }
};

int main(){
    HashTable h;
    
    h.insert(22);
    h.insert(33);
    h.insert(44);
    h.insert(55);
    h.insert(66);
    h.insert(77);
    
    cout<<"Searching 55:\n";
    h.search(55);
    
    cout<<"Searching 77:\n";
    h.search(77);
    
	cout<<"Deleting 33:\n";
    h.deleteNode(33);
    
	cout<<"Searching 66:\n";
    h.search(66);
    
	cout<<"Inserting 88:\n";
    h.insert(88);
    
	cout<<"Inserting 55 again:\n";
    h.insert(55);
    
	cout<<"Deleting 44:\n";
    h.deleteNode(44);
    
	cout<<"Inserting 99:\n";
    h.insert(99);
    
	h.display();
    return 0;
}