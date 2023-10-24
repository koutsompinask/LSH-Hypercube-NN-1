#include <iostream>
#include <vector>
#include <random>
#include <time.h>
#include <algorithm>
#include <math.h>
#include <unordered_set>
#include <chrono>
#include <fstream>
#include <sstream>
#include <iomanip> 
#include "helper.h"
#include "hashtable.h"
#include "hypercube.h"

using namespace std;

map<string, int> getClusterConf(string filename){//parse config file
    ifstream file(filename);
    string line;
    if (!file.is_open()) {
        cerr << "Failed to open file: " << filename << endl;
        exit(-1);
    }

    map<string,int> clusterConfMap;
    while (getline(file,line)){
        istringstream iss(line);//create string stream
        string key;
        int value;

        if (!(iss >> key >> value)) { //this line parses the line of the file with 2 tokens (1 string 1 int)
            cerr << "Failed to parse line: " << line << endl;
            exit(-1);
        }

        if (key == "number_of_clusters:") {
            clusterConfMap["K"]=value;
        } else if (key == "number_of_vector_hash_tables:") {
            clusterConfMap["L"]=value;
        } else if (key == "number_of_vector_hash_functions:") {
            clusterConfMap["K_LSH"]=value;
        } else if (key == "max_number_M_hypercube:") {
            clusterConfMap["M"]=value;
        } else if (key == "number_of_hypercube_dimensions:") {
            clusterConfMap["K_HCUBE"]=value;
        } else if (key == "number_of_probes:") {
            clusterConfMap["PROBES"]=value;
        }
    }
    return clusterConfMap;
}

void printCLuster(const vector<vector<double>> &centroids , vector<unordered_set<int>> &clusterAssignment , bool complete){
    streamsize c = cout.precision();
    cout.precision(3);
    for (int i=0; i < centroids.size() ; i++){
        cout << "CLUSTER-" << i+1 ;
        cout << ": size :" << clusterAssignment[i].size() << endl;
        cout << "centroid : " << endl;
        //print centroid
        for (int k=0 ; k<centroids[i].size() ; k++){
            cout << centroids[i][k] << " ";
            if ((k+1)%28==0) cout << endl;
        }
        if (complete) { //print image indexes in cluster
            cout << "Image numbers :\n{";
            int k=1;
            for (int index:clusterAssignment[i]){
                cout << index ;
                if (k==clusterAssignment[i].size()) cout << " }" << endl;
                else cout << " ,";
                k++;
            }
        }
        cout << endl;
    }
    cout.precision(c);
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
        int index = bSearch(ps, 0, ps.size()-1, x);//get corresponding index with binary search
        centroids.push_back(photos[index]);
        //erase data from vectors for the element selected(change reverted after init++ as the vector is not passed by reference)
        photos.erase(photos.begin()+index);
        d.erase(d.begin()+index);
        c++;
    }
    return centroids;
}

void removePointFromCentroid(const vector<int> &photo,vector<double> &centroid,unordered_set<int> &clusterSet,const int index){
    //remove the point from the cluster and subtract its value to the centroid (with percentage corresponding to cluster size)
    if (clusterSet.size()==1) {
        for (int i=0;i<photo.size();i++){
            centroid[i]=0;
        }
        clusterSet.erase(index);
    } else {
        for (int i=0;i<photo.size();i++){
            centroid[i]*=clusterSet.size();
        }
        clusterSet.erase(index);
        for (int i=0;i<photo.size();i++){
            centroid[i]-=photo[i];
            if (centroid[i]<0) centroid[i]=0;
            else centroid[i]/=clusterSet.size();
        }
    }
}

void addPointToCentroid(const vector<int> &photo,vector<double> &centroid,unordered_set<int> &clusterSet,const int index){
    //add the point to the cluster and add its value to the centroid (with percentage corresponding to cluster size)
    for (int i=0;i<photo.size();i++){
        centroid[i]*=clusterSet.size();
    }
    clusterSet.insert(index);
    for (int i=0;i<photo.size();i++){
        centroid[i]+=photo[i];
        centroid[i]/=clusterSet.size();
    }
}

void lloyds(const vector<vector<int>> &photos , vector<vector<double>> &centroids , vector<int> &belongsTo , vector<unordered_set<int>> &clusterAssignment,bool complete){
    int maxIters = 100;
    int iters=0;
    int changes=INT32_MAX;
    auto startCluster = chrono::high_resolution_clock::now();
    while(changes>0){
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
            //keep both directions of relation
            if (belongsTo[i]!=cluster){
                if (belongsTo[i]!=-1) {
                    removePointFromCentroid(photos[i],centroids[belongsTo[i]],clusterAssignment[belongsTo[i]],i);
                }
                addPointToCentroid(photos[i],centroids[cluster],clusterAssignment[cluster],i);
                belongsTo[i]=cluster;
                changes++;
            }
        }
        iters++;
        cout << "loop " << iters ;
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<std::chrono::microseconds>(end - start);
        cout << " changes " << changes ;
        cout << " time: " << double(duration.count()/1e6) << " seconds" << endl;
    }
    auto endCluster = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<std::chrono::microseconds>(endCluster - startCluster);
    printCLuster(centroids,clusterAssignment,complete);
    cout << "clustering time: " << double(duration.count()/1e6) << " seconds" << endl;
}

void lshRange(const vector<vector<int>> &photos , vector<vector<double>> &centroids , vector<int> &belongsTo,
                vector<unordered_set<int>> &clusterAssignment,const int K_LSH,const int L,bool complete){
    auto startCluster = chrono::high_resolution_clock::now();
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
        ht[i] = new HashTable(K_LSH);
    }
    //populate hash tables
    for (int i=0; i<photos.size() ; i++){
        for (int j=0; j<L ;j++ ){
            ht[j]->place(photos[i],i);
        }
    }
    vector<double> dCl(photos.size(),-1.0); //init distances
    vector<vector<vector<HTObject>>> buckets(centroids.size(),vector<vector<HTObject>>(L)); //init buckets
    unordered_set<int> indexes;//dont store same objects multiple times in each bucket
    unordered_set<int> assigned;//store the assigned point to avoid rechecking them
    
    int changes = INT32_MAX;
    int iters=1;
    while (changes>0){
        auto start = chrono::high_resolution_clock::now();
        for (int i=0; i < centroids.size() ; i++){//populate buckets
            indexes.clear();
            for (int j=0; j<L ; j++){
                buckets[i][j].clear();
                vector<HTObject> b = ht[j]->getBucket(centroids[i]);
                for (int k=0; k < b.size() ; k++){
                    if(indexes.count(b[k].index)==0){
                        HTObject cop(b[k].id,b[k].p,b[k].index);
                        buckets[i][j].push_back(cop);
                    }
                }
            }
        }
        changes=0;
        for (int i=0 ; i<centroids.size() ; i++){ //for each cluster
            for (int j=0; j<L ; j++){ //for each hash func
                for (HTObject obj : (buckets[i][j])){ //for each object in it's bucket
                    if (assigned.count(obj.index)!=0) continue;//if already assigned
                    double d = dist(obj.p,centroids[i]);
                    if (d > range) continue; //check range
                    if (d < dCl[obj.index] || dCl[obj.index]==-1.0){ //check prev distance if it belongs to other cluster (before assignment)
                        belongsTo[obj.index] = i; //store centroid for point so far
                        dCl[obj.index]=d; //store min dist for point so far
                    }
                }
            }
        }
        for (int i=0; i < belongsTo.size() ; i++ ){
            //skip point if already assigned or not marked for assignment
            if (assigned.count(i)!=0 || belongsTo[i]<0) continue;
            addPointToCentroid(photos[i],centroids[belongsTo[i]],clusterAssignment[belongsTo[i]],i); //assign point
            assigned.insert(i);
            changes++;
        }
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<std::chrono::microseconds>(end - start);
        cout << "Loop " << iters << " Compution time: " << double(duration.count()/1e6) << " seconds ";
        cout << "Changes:" << changes << endl;
        iters++;
        range*=2;
        //avoid range becoming too big
        if(range > maxDist) break;
    }
    //assign the points that dont have a class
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
            addPointToCentroid(photos[i],centroids[belongsTo[i]],clusterAssignment[belongsTo[i]],i);
        }
    }
    auto endCluster = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<std::chrono::microseconds>(endCluster - startCluster);
    printCLuster(centroids,clusterAssignment,complete);
    cout << "clustering time: " << double(duration.count()/1e6) << " seconds" << endl;
    //delete hash tables
    for (int i=0; i < L ; i++) {
        delete(ht[i]);
    }
}

void cubeRange(const vector<vector<int>> &photos , vector<vector<double>> &centroids , vector<int> &belongsTo,
                vector<unordered_set<int>> &clusterAssignment,const int K_HCUBE,const int M,const int PROBES,bool complete){
    auto startCluster = chrono::high_resolution_clock::now();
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
    HyperCube hc(K_HCUBE);
    for (int i=0;i<photos.size();i++){
        hc.place(photos[i],i);
    }
    vector<double> dCl(photos.size(),-1.0); //init distances
    vector<vector<HCObject>> buckets(centroids.size()); //init buckets
    unordered_set<int> assigned;//store the assigned point to avoid rechecking them
    
    int changes = INT32_MAX;
    int iters=1;
    while (changes>0){
        auto start = chrono::high_resolution_clock::now();
        changes=0;
        for (int i=0 ; i<centroids.size() ; i++){ //for each cluster
            buckets[i]=hc.getBucket(centroids[i],PROBES,M); //init its bucket
            for (HCObject obj : (buckets[i])){ //for each object in it's bucket
                if (assigned.count(obj.index)!=0) continue;//if already assigned
                double d = dist(obj.p,centroids[i]);
                if (d > range) continue; //check range
                if (d < dCl[obj.index] || dCl[obj.index]==-1.0){ //check if it belongs to other cluster
                    // if(belongsTo[obj.index]>=0) removePointFromCentroid(photos[obj.index],centroids[belongsTo[obj.index]],clusterAssignment[belongsTo[obj.index]],obj.index);
                    // addPointToCentroid(photos[obj.index],centroids[i],clusterAssignment[i],obj.index);
                    // changes++;
                    belongsTo[obj.index] = i;
                    dCl[obj.index]=d;
                }
            }
        }
        for (int i=0; i < belongsTo.size() ; i++ ){
            if (assigned.count(i)!=0 || belongsTo[i]<0) continue;//if already assigned or not marked for assignment
            addPointToCentroid(photos[i],centroids[belongsTo[i]],clusterAssignment[belongsTo[i]],i); //assign point
            assigned.insert(i);
            changes++;
        }
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<std::chrono::microseconds>(end - start);
        cout << "Loop " << iters << " Compution time: " << double(duration.count()/1e6) << " seconds ";
        cout << "Changes:" << changes << endl;
        iters++;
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
            //clusterAssignment[belongsTo[i]].insert(i);
            addPointToCentroid(photos[i],centroids[belongsTo[i]],clusterAssignment[belongsTo[i]],i);
        }
    }
    auto endCluster = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<std::chrono::microseconds>(endCluster - startCluster);
    printCLuster(centroids,clusterAssignment,complete);
    cout << "clustering time: " << double(duration.count()/1e6) << " seconds" << endl;
}

vector<double> silhouette(const vector<vector<int>> &photos, const vector<vector<double>> &centroids , const vector<unordered_set<int>> &clusterAssignment,const vector<int> &belongsTo){
    auto start = chrono::high_resolution_clock::now();
    double sil=0.0;
    vector<double> s(centroids.size(),0.0);
    map<pair<int,int>,double> d; // we use a map to try and reduce calculations (avoid recalculation of distance between 2 points)
    pair<int,int> p(0,0);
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
            p.first = min(i,index);
            p.second = max(i,index);
            if (d.count(p)==0) d[p] = dist(photos[i],photos[index]);
            avgA += d[p];
        }
        avgA/=(clusterAssignment[belongsTo[i]].size());
        double avgB = 0.0;
        for(int index : clusterAssignment[secNearest]){
            p.first = min(i,index);
            p.second = max(i,index);
            if (d.count(p)==0) d[p] = dist(photos[i],photos[index]);
            avgB += d[p];
        }
        avgB/=clusterAssignment[secNearest].size();
        double b = (avgA < avgB) ? 1 - avgA/avgB : avgB/avgA - 1;
        s[belongsTo[i]] += b;
        sil += b;
    }
    cout << "sillouete [" ;
    for (int i=0; i<s.size() ; i++) {
        s[i]/=clusterAssignment[i].size();
        cout << s[i] << ", ";
    }
    s.push_back(sil/photos.size());
    cout << "total : " << s[s.size()-1] << "]" << endl;
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<std::chrono::microseconds>(end - start);
    cout << "Compution time: " << double(duration.count()/1e6) << " seconds" << endl;
    return s;
}