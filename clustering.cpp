#include <iostream>
#include <vector>
#include <random>
#include <time.h>
#include <algorithm>
#include "helper.h"
#include <math.h>
#define K=10

using namespace std;

void init(vector<vector<int>> p){
    srand(time(NULL));
    // initialize first centroid at random
    vector<vector<int>> centroids;
    int myRandom= rand() % p.size()+1;
    vector<int> firstCentroid=p[myRandom];
    // do i need to remove this from p?
    p.erase(p.begin()+myRandom);
    centroids.push_back(firstCentroid);
    while(centroids.size() < 10){
        vector<double> d;
        for (int i=0; i < p.size(); i++ ){
            double minDist = NULL;
            for(int j=0; j<centroids.size(); j++){
                double distance = dist(p[i], centroids[j]);
                if(j==0){
                    minDist=distance;
                }
                minDist = min(minDist, distance);
            }
            d.push_back(minDist);
        }
        double m = *max_element(d.begin(), d.end());
        vector<double> totalSums;
        // calculate p(r)
        for(int r=0; r<p.size(); r++ ){
            double sum=0.0;
            for(int j=0; j<centroids.size(); j++){
                double distance = dist(p[r], centroids[j]);
                sum+= pow( ( (distance)/m), 2.0);
            }
            totalSums.push_back(sum);
        }
        double x = (rand()/(p.size()));
        // we need to sort totalSums to do a binary search so copy the vector
        vector<double> copySums = totalSums;
        sort(copySums.begin(), copySums.end());
        int index = bSearch(copySums, 0.0, p.size()-1, x);
        // we found in a sorted vector of sums the index we want. 
        // we have to find the index in the totalSums vector now
        int r;
        for(r=0; r<p.size(); r++){
            if(totalSums[r]==copySums[index]){
                break;
            }
        }
        centroids.push_back(p[r]);
        p.erase(p.begin()+r);
}
