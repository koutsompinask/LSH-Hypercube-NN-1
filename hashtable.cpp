#include "hashtable.h"

void HashTable::print(){
    for (int i=0 ; i < TABLESIZE ; i++){
        cout << "bucket " << i << ": ";
        for (int j=0 ; j < table[i].size() ; j++){
            cout << table[i].at(j) << " ";
        }
        cout << "\n";
    }
}