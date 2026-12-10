#include <iostream>
using namespace std;

class HashTable{
    int hashTable[13];
    int status[13];
    int collisions;

public:
    HashTable(){
        collisions=0;
        for(int i=0;i<13;i++){
            hashTable[i]=-1;
            status[i]=0;
        }
    }

    int hashFun1(int key){
        return key%13;
    }

    int hashFun2(int key){
        return 7-(key%7);
    }

    int hashFun(int key,int i){
        return (hashFun1(key)+i*hashFun2(key))%13;
    }

    void insert(int key){
        int deletedIdx=-1;
        
        for(int i=0;i<13;i++){
            int idx=hashFun(key,i);
            if(status[idx]==1){
                if(hashTable[idx]==key){
                    cout<<"Patient ID already exists!\n";
                    return;
                }
                collisions++;
                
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
                cout<<"Patient inserted.\n";
                return;
            }
        }
        
        if(deletedIdx!=-1){
            hashTable[deletedIdx]=key;
            status[deletedIdx]=1;
            cout<<"Patient inserted.\n";
            return;
        }
        
        cout<<"Hash table is full!\n";
    }

    void search(int key){
        for(int i=0;i<13;i++){
            int idx=hashFun(key,i);
            
            if(status[idx]==0){
                break;
            }
            if(status[idx]==1 && hashTable[idx]==key){
                cout<<"Patient ID found: "<<hashTable[idx]<<endl;
                return;
            }
        }
        cout<<"Patient ID not found!\n";
    }

    void deleteNode(int key){
        for(int i=0;i<13;i++){
        	
            int idx=hashFun(key,i);
            if(status[idx]==0){
                break;
            }
            
            if(status[idx]==1 && hashTable[idx]==key){
                status[idx]=2;
                cout<<"Patient record deleted.\n";
                return;
            }
        }
        cout<<"Patient ID does not exist!\n";
    }

    void display(){
        for(int i=0;i<13;i++){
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
        cout<<"\nTotal Collisions: "<<collisions<<endl;
    }

};


int main(){
    HashTable h;
    
    h.insert(18);
    h.insert(31);
    h.insert(44);
    h.insert(57);
    h.insert(70);
    h.insert(83);
    h.insert(96);
    h.insert(109);
    
    cout<<"Searching 83:\n";
    h.search(83);
    
	cout<<"Searching 120:\n";
    h.search(120);
    
	cout<<"Deleting 44:\n";
    h.deleteNode(44);
    
	cout<<"Inserting 135:\n";
    h.insert(135);
    
	cout<<"Searching 135:\n";
    h.search(135);
    
	cout<<"Searching 44:\n";
    h.search(44);
    
	cout<<"Inserting 148:\n";
    h.insert(148);
    
	cout<<"Inserting 83 again:\n";
    h.insert(83);
    
	cout<<"Deleting 57:\n";
    h.deleteNode(57);
    
	h.display();
    return 0;
}
