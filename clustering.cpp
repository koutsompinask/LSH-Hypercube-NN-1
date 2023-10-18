#include <iostream>
#include <vector>
#include <random>
#include <time.h>
#include <algorithm>
#include <math.h>
#include <unordered_set>
#include "helper.h"
#define K 10

using namespace std;

vector<vector<int>> init(vector<vector<int>> photos,int k){
    srand(time(NULL));
    // initialize first centroid at random
    vector<vector<int>> centroids;
    int myRandom= rand() % photos.size();
    vector<int> firstCentroid=photos[myRandom];
    centroids.push_back(firstCentroid);
    photos.erase(photos.begin()+myRandom);//remove centroid from photo set
    vector<double> d(photos.size());
    int c=1;//count centroids
    while(c < k){
        //find dist to nearest centroid for each non-centroid
        for (int i=0; i < photos.size(); i++ ){
            if (c==1){//first loop
                d.at(i)=dist(photos.at(i),centroids.at(c-1)); 
                //min distance to centroid is equal to distance to unique centroid
            } else { //every other loop
                d.at(i)=min(d.at(i),dist(photos.at(i),centroids.at(c-1)));
                //min distance to centroid is equal to prev min dist , or dist to new centroid
            }
        }
        double m = *max_element(d.begin(), d.end()); //get dMax for normalisation of ps
        vector<double> ps;
        // calculate p(r)
        for(int r=0; r<photos.size(); r++ ){
            double sum=pow((d.at(r)/m),2);
            if (r!=0) sum += ps.at(r-1);
            ps.push_back(sum);
        }
<<<<<<< HEAD
        double x = double(rand()) / RAND_MAX * ps.at(ps.size()-1);//get a random number in (0,totalsums(n-t))
        int index = bSearch(ps, 0, ps.size()-1, x);//get corresponding index
        centroids.push_back(photos.at(index));
        //erase data from vectors for the element selected
        photos.erase(photos.begin()+index);
        d.erase(d.begin()+index);
        c++;
    }
    return centroids;
=======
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
>>>>>>> ac6d3012e2911e492cdcdcb885df0a1aa06cf834
}

int main(int argc,char *argv[]){
    map<string,string> args=getArguments(argc,argv);
    // const int D = (args.count("k")==1) ? stoi(args["k"]) : D_DEF;
    // const int M = (args.count("M")==1) ? stoi(args["M"]) : M_DEF;
    // const int K_N = (args.count("N")==1) ? stoi(args["N"]) : K_N_DEF;
    // const int R = (args.count("R")==1) ? stoi(args["R"]) : R_DEF;
    // const int PROBES = (args.count("PROBES")==1) ? stoi(args["PROBES"]) : PROBES_DEF;
    const string inputFile = (args.count("d")==1) ? args["d"] : "input.dat";
    const string queryFile = (args.count("q")==1) ? args["q"] : "query.dat";
    const string outputFile = (args.count("o")==1) ? args["o"] : "";
    srand(time(NULL));
    vector<vector<int>> photos=readInput(inputFile);
    vector<vector<int>> centroids=init(photos,K);
    cout << "finished init++"<< endl;
    return 0;
}