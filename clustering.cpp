#include <iostream>
#include <vector>
#include <time.h>
#include <bits/stdc++.h>
#include "helper.h"
#include "clusteringMethods.h"
#define K 10
#define L 5

using namespace std;

int main(int argc,char *argv[]){
    map<string,string> args=getArguments(argc,argv);
    string method = (args.count("m")==1) ? args["m"] : "LSH";
    transform(method.begin(), method.end(), method.begin(), ::toupper);
    const string inputFile = (args.count("i")==1) ? args["i"] : "input.dat";
    const string outputFile = (args.count("o")==1) ? args["o"] : "";
    const bool complete = args.count("complete")==1;
    srand(time(NULL));
    vector<vector<int>> photos=readInput(inputFile,5000);
    vector<vector<int>> intCentroids=init(photos,K);
    vector<vector<double>> centroids(intCentroids.size());
    //cast centroids to double numbers
    for (int i=0 ; i < intCentroids.size() ; i++){
        for (int j = 0 ; j < intCentroids[0].size() ; j++){
            centroids[i].push_back((double)intCentroids[i][j]);
        }
    }
    cout << "finished init++"<< endl;

    vector<double> s;
    if (method.compare("CLASSIC")==0) {
        vector<unordered_set<int>> loydsClusterAssignment(centroids.size());
        vector<int> loydsBelongsTo(photos.size(),-1);
        lloyds(photos,centroids,loydsBelongsTo,loydsClusterAssignment);
        s = silhouette(photos,centroids,loydsClusterAssignment,loydsBelongsTo);
    } else if (method.compare("LSH")==0) {
        vector<unordered_set<int>> lshClusterAssignment(centroids.size());
        vector<int> lshBelongsTo(photos.size(),-1);
        lshRange(photos,intCentroids,lshBelongsTo,lshClusterAssignment,L);
        s = silhouette(photos,centroids,lshClusterAssignment,lshBelongsTo);
    } else if (method.compare("HYPERCUBE")==0) {
        vector<unordered_set<int>> cubeClusterAssignment(centroids.size());
        vector<int> cubeBelongsTo(photos.size(),-1);
        cubeRange(photos,intCentroids,cubeBelongsTo,cubeClusterAssignment);
        s = silhouette(photos,centroids,cubeClusterAssignment,cubeBelongsTo);
    } else {
        cout << "please give parameter -m [lsh,hypercube or classic]\n";
    }
    return 0;
}