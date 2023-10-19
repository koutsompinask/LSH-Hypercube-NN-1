#include <iostream>
#include <vector>
#include <random>
#include <time.h>
#include <algorithm>
#include <math.h>
#include <unordered_set>
#include <chrono>
#include "helper.h"
#define K 10

using namespace std;


vector<vector<int>> init(vector<vector<int>> photos,int k);
void lloyds(vector<vector<int>> photos , vector<vector<double>> &centroids , vector<int> &belongsTo , vector<unordered_set<vector<int>*>> &clusterAssignment);
double silhouette(vector<vector<int>> photos, vector<vector<double>> centroids , vector<vector<int>> clusterAssignment,vector<int> belongsTo);

int main(int argc,char *argv[]){
    map<string,string> args=getArguments(argc,argv);
    // const int D = (args.count("k")==1) ? stoi(args["k"]) : D_DEF;
    // const int M = (args.count("M")==1) ? stoi(args["M"]) : M_DEF;
    // const int K_N = (args.count("N")==1) ? stoi(args["N"]) : K_N_DEF;
    // const int R = (args.count("R")==1) ? stoi(args["R"]) : R_DEF;
    // const int PROBES = (args.count("PROBES")==1) ? stoi(args["PROBES"]) : PROBES_DEF;
    const string inputFile = (args.count("d")==1) ? args["d"] : "input.dat";
    const string outputFile = (args.count("o")==1) ? args["o"] : "";
    srand(time(NULL));
    vector<vector<int>> photos=readInput(inputFile,1000);
    vector<vector<int>> initCentroids=init(photos,K);
    vector<vector<double>> centroids(initCentroids.size());
    //cast centroids to double numbers
    for (int i=0 ; i < initCentroids.size() ; i++){
        for (int j = 0 ; j < initCentroids[0].size() ; j++){
            centroids[i].push_back((double)initCentroids[i][j]);
        }
    }
    cout << "finished init++"<< endl;
    vector<unordered_set<vector<int>*>> clusterAssignment(centroids.size());
    vector<int> belongsTo(photos.size());
    lloyds(photos,centroids,belongsTo,clusterAssignment);
    //cout << "sillouete " << silhouette(photos,centroids,clusterAssignment,belongsTo);
    return 0;
}

vector<vector<int>> init(vector<vector<int>> photos,int k){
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
                d[i]=dist(photos[i],centroids[c-1]); 
                //min distance to centroid is equal to distance to unique centroid
            } else { //every other loop
                d[i]=min(d[i],dist(photos[i],centroids[c-1]));
                //min distance to centroid is equal to prev min dist , or dist to new centroid
            }
        }
        double m = *max_element(d.begin(), d.end()); //get dMax for normalisation of ps
        vector<double> ps;
        // calculate p(r)
        for(int r=0; r<photos.size(); r++ ){
            double sum=pow((d[r]/m),2);
            if (r!=0) sum += ps[r-1];
            ps.push_back(sum);
        }
        double x = double(rand()) / RAND_MAX * ps[ps.size()-1];//get a random number in (0,totalsums(n-t))
        int index = bSearch(ps, 0, ps.size()-1, x);//get corresponding index
        centroids.push_back(photos[index]);
        //erase data from vectors for the element selected
        photos.erase(photos.begin()+index);
        d.erase(d.begin()+index);
        c++;
    }
    return centroids;
}

void lloyds(vector<vector<int>> photos , vector<vector<double>> &centroids , vector<int> &belongsTo , vector<unordered_set<vector<int>*>> &clusterAssignment){
    int maxIters = 100;
    int iters=0;
    bool stop=false;
    while(iters < maxIters && !stop){
        //reset tables
        for (int i=0;i<centroids.size();i++){
            clusterAssignment[i].clear();
        }
        int changes=0;
        auto startLsh = chrono::high_resolution_clock::now();
        stop = true;
        for (int i=0;i<photos.size();i++){
            int cluster=0;
            vector<int> *element=&(photos[i]);
            double mindist=dist(*element,centroids[0]);
            for (int j=1; j<centroids.size() ; j++){
                double d = dist(*element,centroids[j]);
                if (d < mindist) {
                    mindist=d;
                    cluster=j;
                }
            }
            //add element to cluster
            clusterAssignment[cluster].insert(element);
            //keep indexes too
            if (belongsTo[i]!=cluster){
                stop=false;
                belongsTo[i]=cluster;
                changes++;
            }
        }
        
        auto endLsh = chrono::high_resolution_clock::now();
        //update centroids
        for(int i=0;i<centroids.size();i++){
            for (int k=0;k<centroids[i].size();k++) {
                double x=0.0;
                for (vector<int> *e : clusterAssignment[i] ){
                    x+=(*e)[k];
                }
                centroids[i][k]=x/clusterAssignment[i].size();
            }
        }
        iters++;
        cout << iters << endl;
        auto durationLsh = chrono::duration_cast<std::chrono::microseconds>(endLsh - startLsh);
        cout << "changes " << changes << endl;
        cout << "tLsh: " << double(durationLsh.count()/1e6) << " seconds" << endl;
    }
}

double silhouette(vector<vector<int>> photos, vector<vector<double>> centroids , vector<vector<int>> clusterAssignment,vector<int> belongsTo){
    double sil=0.0;
    double d[photos.size()][photos.size()];
    cout << "entered0\n";
    for (int i=0;i<photos.size();i++){
        cout << "entered1\n";
        //find second nearest
        double mindist = -1.0;
        int secNearest ;
        for(int j=0;j<centroids.size();j++){
            if (belongsTo[i]==j) continue;
            double d = dist(photos[i],centroids[j]);
            if (mindist==-1.0 || mindist > d ){
                d = mindist;
                secNearest = j;
            }
        }
        cout << "entered2\n";
        double avgA = 0.0;
        for(int index : clusterAssignment[belongsTo[i]]){
            cout << "A" << i << " " << index <<endl;
            if (index==i) continue;
            if (d[i][index]!=0) avgA+=d[i][index];
            else {
                d[i][index]=dist(photos[i],photos[index]);
                d[index][i]=d[i][index];
                avgA += d[i][index]; 
            }
        }
        avgA/=(clusterAssignment[belongsTo[i]].size()-1);
        double avgB = 0.0;
        for(int index : clusterAssignment[secNearest]){
            cout << "B" << i << " " << index <<endl;
            if (d[i][index]!=0) avgA+=d[i][index];
            else {
                d[i][index]=dist(photos[i],photos[index]);
                d[index][i]=d[i][index];
                avgA += d[i][index]; 
            }
        }
        avgB/=clusterAssignment[secNearest].size();
        if (avgA < avgB) sil += 1 - avgA/avgB;
        else if (avgB < avgA) sil += avgB/avgA - 1;
        // else sil += 0
    }
    return sil/photos.size();
}