#include <iostream>
#include "priorityqueue.h"
#include <algorithm>
#include <vector>

using namespace std;

// create a struct to compare the distance of two objects in the make heap function
struct compareObjects{
    bool operator() (PQObject& firstObject, PQObject& secondObject) const{   
    return firstObject.getDistance() > secondObject.getDistance();
}
};

void PriorityQueue::insert(PQObject object){
    if (this->queue.size() < 5){
        this->queue.push_back({object});
        make_heap(this->queue.begin(), this->queue.end(), compareObjects());
        // we use make_heap function of library algorithm and we compare
        // every pair with the struct that we made above
    }
    else if( object.getDistance() < this->queue.back().getDistance() ){
        // if the distance of object we want to add is smaller than the bigger
        // distance we have in our queue that is in front
        this->queue.pop_back();
        this->queue.push_back(object);
        make_heap(this->queue.begin(), this->queue.end(), compareObjects());
    }
};

void PriorityQueue::print(){
    for(int i=0; i<this->queue.size(); i++){
        this->queue[i].print();
    }
};