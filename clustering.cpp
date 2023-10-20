#include <iostream>
#include <vector>
#include <random>
#include <time.h>
#include <algorithm>
#include <math.h>
#include <unordered_set>
#include <chrono>
#include "helper.h"
#include "hashtable.h"
#include "hypercube.h"
#define K 10
#define L 5

using namespace std;

vector<vector<int>> init(vector<vector<int>> photos,int k);
void lloyds(const vector<vector<int>> &photos , vector<vector<double>> &centroids , vector<int> &belongsTo , vector<vector<int>> &clusterAssignment);
void lshRange(const vector<vector<int>> &photos , vector<vector<int>> &centroids , vector<int> &belongsTo ,vector<vector<int>> &clusterAssignment);
vector<double> silhouette(const vector<vector<int>> &photos, const vector<vector<double>> &centroids , const vector<vector<int>> &clusterAssignment,const vector<int> &belongsTo);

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
    //keep copy for sillouette
    vector<vector<double>> lshcentroids(centroids);
    cout << "finished init++"<< endl;
    
    vector<vector<int>> loydsClusterAssignment(centroids.size());
    vector<vector<int>> lshClusterAssignment(centroids.size());
    vector<int> loydsBelongsTo(photos.size(),-1);
    vector<int> lshBelongsTo(photos.size(),-1);
    lloyds(photos,centroids,loydsBelongsTo,loydsClusterAssignment);
    vector<double> s = silhouette(photos,centroids,loydsClusterAssignment,loydsBelongsTo);
    cout << "sillouete [" ;
    for (int i=0; i<s.size()-1 ; i++) cout << s[i] << ", ";
    cout << "total: " << s[s.size()-1] << " ]" << endl;

    lshRange(photos,initCentroids,lshBelongsTo,lshClusterAssignment);
    
    vector<vector<double>> lshcentroids(initCentroids.size());
    //cast centroids to double numbers
    for (int i=0 ; i < initCentroids.size() ; i++){
        for (int j = 0 ; j < initCentroids[0].size() ; j++){
            lshcentroids[i].push_back((double)initCentroids[i][j]);
        }
    }
    s = silhouette(photos,lshcentroids,lshClusterAssignment,lshBelongsTo);
    cout << "sillouete [" ;
    for (int i=0; i<s.size()-1 ; i++) cout << s[i] << ", ";
    cout << "total: " << s[s.size()-1] << " ]" << endl;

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

void lloyds(const vector<vector<int>> &photos , vector<vector<double>> &centroids , vector<int> &belongsTo , vector<vector<int>> &clusterAssignment){
    int maxIters = 100;
    int iters=0;
    int changes=11;
    while(iters < maxIters && changes>0){
        //reset tables
        for (int i=0;i<centroids.size();i++){
            clusterAssignment[i].clear();
        }
        changes=0;
        auto start = chrono::high_resolution_clock::now();
        for (int i=0;i<photos.size();i++){//for each photo
            double mindist=dist(photos[i],centroids[0]);
            int cluster=0;
            for (int j=1; j<centroids.size() ; j++){ //find nearest centroid
                double d = dist(photos[i],centroids[j]);
                if (d < mindist) {
                    mindist=d;
                    cluster=j;
                }
            }
            //add element to cluster
            clusterAssignment[cluster].push_back(i);
            //keep both directions of relation
            if (belongsTo[i]!=cluster){
                belongsTo[i]=cluster;
                changes++;
            }
        }
        
        //update centroids
        for(int i=0;i<centroids.size();i++){ //for each centroid
            for (int k=0;k<centroids[i].size();k++) { //for each dimension
                double x=0.0;
                for (int index : clusterAssignment[i] ){ //for each element of cluster
                    x+=photos[index][k];
                }
                centroids[i][k] = x / (clusterAssignment[i].size());
            }
        }
        iters++;
        cout << "loop " << iters ;
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<std::chrono::microseconds>(end - start);
        cout << " changes " << changes ;
        cout << " time: " << double(duration.count()/1e6) << " seconds" << endl;
    }
}

vector<double> silhouette(const vector<vector<int>> &photos, const vector<vector<double>> &centroids , const vector<vector<int>> &clusterAssignment,const vector<int> &belongsTo){
    auto start = chrono::high_resolution_clock::now();
    double sil=0.0;
    vector<double> s(centroids.size(),0.0);
    // map<pair<int,int>,double> d;
    // pair<int,int> p(0,0);
    for (int i=0;i<photos.size();i++){
        //find second nearest
        double mindist = -1.0;
        int secNearest ;
        for(int j=0;j<centroids.size();j++){
            if (belongsTo[i]==j) continue;
            double d = dist(photos[i],centroids[j]);
            if (mindist==-1.0 || mindist > d ){
                mindist = d;
                secNearest = j;
            }
        }
        double avgA = 0.0;
        for(int index : clusterAssignment[belongsTo[i]]){
            if (index==i) continue;
            // if (index<i) {
            //     p.first=index;
            //     p.second=i;
            // }
            // else {
            //     p.first=i;
            //     p.first=index;
            // }
            // if (d.count(p)==0) d[p] = dist(photos[i],photos[index]);
            // avgA += d[p];
            avgA += dist(photos[i],photos[index]);
        }
        avgA/=(clusterAssignment[belongsTo[i]].size()-1);
        double avgB = 0.0;
        for(int index : clusterAssignment[secNearest]){
            // if (index<i) {
            //     p.first=index;
            //     p.second=i;
            // }
            // else {
            //     p.first=i;
            //     p.first=index;
            // }
            // if (d.count(p)==0) d[p] = dist(photos[i],photos[index]);
            // avgB += d[p];
            avgB += dist(photos[i],photos[index]);
        }
        avgB/=clusterAssignment[secNearest].size();
        double b = (avgA < avgB) ? 1 - avgA/avgB : avgB/avgA - 1;
        s[belongsTo[i]] += b;
        sil += b;
    }
    for (int i=0 ; i < s.size() ; i++ ) {
        cout << "clustersize: " << clusterAssignment[i].size() << endl;
        s[i]/=clusterAssignment[i].size();
    }
    s.push_back(sil/photos.size());
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<std::chrono::microseconds>(end - start);
    cout << "Compution time: " << double(duration.count()/1e6) << " seconds" << endl;
    return s;
}

void lshRange(const vector<vector<int>> &photos , vector<vector<int>> &centroids , vector<int> &belongsTo,vector<vector<int>> &clusterAssignment){
    // find the min dist between 2 centroids 
    double minDist = -1.0;
    double maxDist = -1.0;
    for (int i=0 ; i<centroids.size()-1 ; i++){
        for (int j=i+1 ; j<centroids.size() ; j++){
            double d = dist(centroids[i],centroids[j]);
            if ( minDist<0 || d<minDist ) minDist=d;
            if ( maxDist<0 || d>maxDist ) maxDist=d;
        }
    }
    
    double range = minDist/2;
    HashTable *ht[L];
    for (int i=0; i < L ; i++){
        ht[i] = new HashTable(L);
    }
    //populate hash tables
    for (int i=0; i<photos.size() ; i++){
        for (int j=0; j<L ;j++ ){
            ht[j]->place(photos[i],i);
        }
    }
    vector<double> dCl(photos.size(),-1.0); //init distances
    vector<vector<vector<HTObject>>> buckets(centroids.size(),vector<vector<HTObject>>(L)); //init and populate buckets
    
    for (int i=0; i < centroids.size() ; i++){
        for (int j=0; j<L ; j++){
            vector<HTObject> b = ht[j]->getBucket(centroids[i]);
            for (int k=0; k < b.size() ; k++){
                HTObject cop(b[k].id,b[k].p,b[k].index);
                buckets[i][j].push_back(cop);
            }
        }
    }
    cout << "finished populating bukcets\n";
    int changes = INT32_MAX;
    while (range < minDist || changes>0){
        auto start = chrono::high_resolution_clock::now();
        changes=0;
        for (int i=0 ; i<centroids.size() ; i++){ //for each cluster
            for (int j=0; j<L ; j++){ //for each hash func
                for (HTObject obj : (buckets[i][j])){ //for each object in it's bucket
                    if (belongsTo[obj.index]==i) continue; //check if it already is in cluster
                    double d = dist(obj.p,centroids[i]);
                    if (d > range) continue; //check range
                    if (d < dCl[obj.index] || dCl[obj.index]==-1.0){ //check if it belongs to other cluster
                        belongsTo[obj.index] = i;
                        dCl[obj.index]=d;
                        changes++;
                    }
                }
            }
        }
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<std::chrono::microseconds>(end - start);
        cout << "Compution time: " << double(duration.count()/1e6) << " seconds";
        cout << changes << endl;
        range*=2;
        if(range >= maxDist) break; //stop if range is getting too big
    }
    //assign the points and fill in those that dont have a class
    for (int i=0;i<belongsTo.size();i++){
        if(belongsTo[i]<0){//if its not assigned
            double minDist=dist(photos[i],centroids[0]);
            belongsTo[i]=0;
            for(int j=1;j<centroids.size();j++){
                double d = dist(photos[i],centroids[j]);
                if ( d < minDist ){
                    minDist = d;
                    belongsTo[i]=j;
                }
            }
        }
        clusterAssignment[belongsTo[i]].push_back(i);
    }
    //delete hash tables
    for (int i=0; i < L ; i++) {
        delete(ht[i]);
    }
}