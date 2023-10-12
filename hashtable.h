#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <vector>
#include <random>
#define TABLESIZE 10
#define DIM 784
#define K_DIM 3
#define WIN 4
#define M_NUM 0xFFFFFFFA
using namespace std;

class HTObject{
    private:
        const int id;
        const vector<int> p;
    public:
        HTObject(int id,vector<int> p):id(id),p(p){};
        void print(){
            cout << " id : " << id << endl;
            for (int i=0;i<p.size();i++) {
                cout << p.at(i) << ",";
                if ((i+1)%28==0) cout << endl;
            }
        }
};

class HashTable{
    private:
        static bool seeded;
        vector<vector<HTObject>> table;
        vector<vector<double>> v_vects;
        vector<int> rs;
        double t;
    public:
        int g(vector<int> p);
        HashTable();
        ~HashTable();
        void place(vector<int> p);
        void print();
};

#endif