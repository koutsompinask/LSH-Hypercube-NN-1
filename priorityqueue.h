#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class PQObject{
    private:
    const double distance;
    const vector<int> p;
    public:
    PQObject(double distance, vector<int> p): distance(distance), p(p){};
    void print(){
            cout << " distance of neighbor : " << distance << endl;
            for (int i=0; i<p.size(); i++) {
                cout << p.at(i) << ",";
                if ((i+1)%28==0) cout << endl;
            }
        }
    double getDistance(){return this->distance;};
};

class PriorityQueue{
    private:
    vector<PQObject> queue;
    public:
    PriorityQueue();
    ~PriorityQueue();
    void print();
    void insert(PQObject point);
};

#endif