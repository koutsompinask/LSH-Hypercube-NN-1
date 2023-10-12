#ifndef PQOBJECT_H
#define PQOBJECT_H

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class PQObject{
    private:
        double distance;
        vector<int> p;
    public:
        PQObject(double distance, vector<int> p):distance(distance), p(p){};
        vector<int> getVector(){return this->p;};
        double getDistance(){return this->distance;};
        bool operator<(const PQObject& point) const{
            return distance > point.distance;
        }
};

#endif