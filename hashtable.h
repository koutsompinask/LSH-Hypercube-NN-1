#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <vector>
#define TABLESIZE 10
using namespace std;

typedef struct HashTableObject{
    const int id;
    const int p;
} HTObject;

class HashTable{
    private:
        vector<HTObject> table[TABLESIZE];
        int hash(int x){ return x % TABLESIZE ;};
    public:
        HashTable() {};
        void place(int x){table[hash(x)].push_back({x,x});}
        void print();
};

#endif