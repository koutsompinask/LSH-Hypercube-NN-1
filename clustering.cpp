#include <iostream>
#include <vector>
#include <time.h>
#include <bits/stdc++.h>
#include "helper.h"
#include "clusteringMethods.h"
#define K_DEF 10
#define L_DEF 3
#define K_LSH_DEF 4
#define M_DEF 10
#define PROBES_DEF 2
#define K_HCUBE_DEF 3

using namespace std;

int main(int argc,char *argv[]){
    map<string,string> args=getArguments(argc,argv);
    string method = (args.count("m")==1) ? args["m"] : "CLASSIC";
    transform(method.begin(), method.end(), method.begin(), ::toupper);
    const string inputFile = (args.count("i")==1) ? args["i"] : "input.dat";
    const string outputFile = (args.count("o")==1) ? args["o"] : "";
    const string configFile = (args.count("c")==1) ? args["c"] : "cluster.conf";
    const bool complete = args.count("complete")==1;
    const bool full = args.count("full")==1;
    map<string,int> confMap = getClusterConf(configFile);
    const int K = (confMap.count("K")==1) ? confMap["K"] : K_DEF;
    const int L = (confMap.count("L")==1) ? confMap["L"] : L_DEF;
    const int K_LSH = (confMap.count("K_LSH")==1) ? confMap["K_LSH"] : K_LSH_DEF;
    const int K_HCUBE = (confMap.count("K_HCUBE")==1) ? confMap["K_HCUBE"] : K_HCUBE_DEF;
    const int M = (confMap.count("M")==1) ? confMap["M"] : M_DEF;
    const int PROBES = (confMap.count("PROBES")==1) ? confMap["PROBES"] : PROBES_DEF;

    ofstream output ;
    if (outputFile.compare("")!=0){
        output=ofstream(outputFile);
        if (output.is_open()) {
            cout.rdbuf(output.rdbuf());
        }
    }

    srand(time(NULL));
    vector<vector<int>> photos= full ? readInput(inputFile) : readInput(inputFile,1000);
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
        lloyds(photos,centroids,loydsBelongsTo,loydsClusterAssignment,complete);
        s = silhouette(photos,centroids,loydsClusterAssignment,loydsBelongsTo);
    } else if (method.compare("LSH")==0) {
        vector<unordered_set<int>> lshClusterAssignment(centroids.size());
        vector<int> lshBelongsTo(photos.size(),-1);
        lshRange(photos,centroids,lshBelongsTo,lshClusterAssignment,K_LSH,L,complete);
        s = silhouette(photos,centroids,lshClusterAssignment,lshBelongsTo);
    } else if (method.compare("HYPERCUBE")==0) {
        vector<unordered_set<int>> cubeClusterAssignment(centroids.size());
        vector<int> cubeBelongsTo(photos.size(),-1);
        cubeRange(photos,centroids,cubeBelongsTo,cubeClusterAssignment,K_HCUBE,M,PROBES,complete);
        s = silhouette(photos,centroids,cubeClusterAssignment,cubeBelongsTo);
    } else {
        cout << "please give parameter -m [lsh,hypercube or classic]\n";
    }
    if (output.is_open()) output.close();
    return 0;
}