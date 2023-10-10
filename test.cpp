#include <iostream>
#include <vector>
#define L 3
using namespace std;
#include "hashtable.h"

int main(void){
    HashTable *ht[L];
    for (int i=0; i < L ; i++){
        ht[i] = new HashTable();
    }

    for (int i = 0 ; i < L ; i++) {
        for (int j =0 ; j< 10 ; j++){
            vector<double> p = {j+0.0,j+1.0,j+2.0};
            ht[i]->place(p);
        }
    }
    for (int i=0; i < L ; i++) {
        cout << "HASHTABLE " << i << endl;
        ht[i]->print();
        delete(ht[i]);
    }
    return 0;
}