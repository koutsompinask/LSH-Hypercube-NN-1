#include <iostream>
#include <vector>
using namespace std;
#define TABLESIZE 10

class HashTable{
    private:
        
        vector<int> table[TABLESIZE];
        
        int hash(int x){ return x % TABLESIZE ;};
    
    public:

        HashTable() {};

        void place(int x){
            table[hash(x)].push_back(x);
        }

        void print(){
            for (int i=0 ; i < TABLESIZE ; i++){
                cout << "bucket " << i << ": ";
                for (int j=0 ; j < table[i].size() ; j++){
                    cout << table[i].at(j) << " ";
                }
                cout << "\n";
            }
        }
};

int main(void){
    HashTable ht;
    for (int i = 0 ; i < 20 ; i++) ht.place(i);
    ht.print();
    return 0;
}