#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <vector>
#include <random>
#define TABLESIZE 3
#define DIM 3
#define K_DIM 3
#define WIN 4
#define M_NUM 0xFFFFFFFA
using namespace std;

class HTObject{
    private:
        const int id;
        const vector<double> p;
    public:
        HTObject(int id,vector<double> p):id(id),p(p){};
        void print(){cout << "{id :" << id <<", p :" << p[0] << p[1] << p[2] <<"} ";}
};

class HashTable{
    private:
        static bool seeded;
        vector<vector<HTObject>> table;
        vector<vector<double>> v_vects;
        vector<int> rs;
        double t;
        int hash(int x){ return (x) % TABLESIZE ;};
        int g(vector<double> p);
    public:
        HashTable();
        ~HashTable();
        void place(vector<double> p);
        void print();
};

#endif