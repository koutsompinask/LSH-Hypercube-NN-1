#include <iostream>
#include <vector>
#include <fstream>
#define L 4
using namespace std;
#include "helper.h"
#include "hashtable.h"
#include "priorityqueue.h"

int main(void){
    HashTable *ht[L];
    for (int i=0; i < L ; i++){
        ht[i] = new HashTable();
    }
    vector<vector<int>> photos=readInput();  
    vector<int> query = readQuery("query.dat",1); 

    cout << "read" << photos.size() << endl;

    for (int i=0;i<photos.size();i++){
        for (int j=0; j<L ;j++ ){
            ht[j]->place(photos.at(i));
        }
    }

    printImage(query);

    for (int i=0;i<L;i++){
        ht[i]->g(query);
    }

    // for (int i=0; i < L ; i++) {
    //     cout << "HASHTABLE " << i << endl;
    //     ht[i]->print();
    //     delete(ht[i]);
    // }

    return 0;
}