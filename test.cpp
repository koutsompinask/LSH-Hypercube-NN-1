#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <unordered_set>
#define L 5
#define K_N 10
using namespace std;
#include "helper.h"
#include "hashtable.h"
#include "pqobject.h"

int main(void){
    HashTable *ht[L];
    for (int i=0; i < L ; i++){
        ht[i] = new HashTable();
    }
    vector<vector<int>> photos=readInput();  
    vector<int> query = readQuery("query.dat",0); 

    for (int i=0;i<photos.size();i++){
        for (int j=0; j<L ;j++ ){
            ht[j]->place(photos.at(i),i);
        }
    }

    priority_queue<PQObject> pq;
    unordered_set<int> indexes;//set for not storing same items multiple times

    for(int i=0;i<L;i++){
        vector<HTObject> bucket = ht[i]->getBucket(query);
        cout << bucket.size() << endl;
        uint id = ht[i]->id(query);
        for (int j=0;j<bucket.size();j++){
            HTObject obj=bucket.at(j);
            if (indexes.find(obj.index)==indexes.end()) {
                PQObject pqo(dist(query,obj.p),obj.p,obj.index);
                pq.push(pqo);
                indexes.insert(obj.index);
            }
        }
    }

    int i =0;
    while (!pq.empty() && i< K_N ){
        PQObject pqo = pq.top();
        printImage(pqo.getVector());
        cout << i <<" distance " << pqo.getDistance() << " index " << pqo.getIndex() << endl;
        pq.pop();
        i++;
    }
    cout << pq.empty();

    // for (int i=0;i<L;i++){
    //     ht[i]->getBucket(query);
    // }

    // double mindist=100000;
    // int mini;
    // for (int i=0;i<photos.size();i++){
    //     double d=dist(query,photos.at(i));
    //     if (d<mindist){
    //         mindist=d;
    //         mini=i;
    //     }
    // }

    // cout << "min i" << mini << " mindist " << mindist << endl;
    // for (int i=0 ; i < L ; i++){
    //     cout << "hash : " << ht[i]->hash(query) << " " << ht[i]->hash(photos.at(i))<< endl;
    // }

    for (int i=0; i < L ; i++) {
        delete(ht[i]);
    }
    return 0;
}