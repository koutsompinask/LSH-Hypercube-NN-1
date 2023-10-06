#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <vector>
#define TABLESIZE 10
using namespace std;

class HashTable{
    private:
        vector<int> table[TABLESIZE];
        int hash(int x){ return x % TABLESIZE ;};
    public:
        HashTable() {};
        void place(int x){table[hash(x)].push_back(x);}
        void print();
};

#endif