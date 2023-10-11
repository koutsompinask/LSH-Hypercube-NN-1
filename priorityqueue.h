#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class PQObject{
    private:
    const int distance;
    const vector<int> p;
    public:
    PQObject(int distance, vector<int> p): distance(distance), p(p){};
    void print(){
            cout << " distance of neighbor : " << distance << endl;
            for (int i=0;i<p.size();i++) {
                cout << p.at(i) << ",";
                if ((i+1)%28==0) cout << endl;
            }
        }
};

class PriorityQueue{
    private:
    
    public:
    PriorityQueue();
    ~PriorityQueue();
    void print();
    void insert(vector<int>, int);
};

#endif