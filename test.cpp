#include <iostream>
#include <vector>
#include <fstream>
#define L 3
using namespace std;
#include "helper.h"
#include "hashtable.h"

int main(void){
    HashTable *ht[L];
    for (int i=0; i < L ; i++){
        ht[i] = new HashTable();
    }

    // for (int i = 0 ; i < L ; i++) {
    //     for (int j =0 ; j< 10 ; j++){
    //         vector<double> p = {j+0.0,j+1.0,j+2.0};
    //         ht[i]->place(p);
    //     }
    // }
    vector<vector<int>> photos=readInput();

    for (int i=0;i<photos[2].size();i++) {//test print
        cout << photos[2].at(i) << ",";
        if ((i+1)%28==0) cout << endl;
    }    

    cout << "read" << photos.size() << endl;

    for (int i=0;i<photos.size();i++){
        for (int j=0; j<L ;j++ ){
            ht[j]->place(photos.at(i));
        }
    }

    for (int i=0; i < L ; i++) {
        cout << "HASHTABLE " << i << endl;
        ht[i]->print();
        delete(ht[i]);
    }

    return 0;
}