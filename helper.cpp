#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <map>
#define DIM 784
using namespace std;

map<string, string> getArguments(int argc, char*argv[]){
    map<string, string> clArguments;
    for (int i=1; i<argc; i+=2){
        if (i+1<argc){
            string key=argv[i];
            if (key[0]='-'){
                key.erase(key.begin());
            }
            string value=argv[i+1];
            clArguments[key]=value;
        }
    }
    return clArguments;
}


double dist(vector<int> p,vector<int> q){
    if(p.size() != q.size()) return -1;
    double dist=0.0;
    for (int i=0;i<p.size();i++){
        dist+=pow((p.at(i)-q.at(i)),2.0);
    }
    return pow(dist,0.5);
}

vector<vector<int>> readInput(){
    string filename="input.dat";
    FILE* file = fopen(filename.c_str(), "rb"); // Open the file in binary mode
    if (!file) {
        cerr << "Failed to open the file: " << filename << endl;
        exit(-1); // Return an empty vector if the file can't be opened
    }

    vector<vector<int>> bytes;
    unsigned char byte[DIM];
    int i=0,j=0;
    bool clear=true;
    int x=fread(&byte, sizeof(unsigned char), 16, file);
    if (x<16) exit(-1);//error
    while (!feof(file)) {
        //read photo
        x=fread(&byte, sizeof(unsigned char), DIM, file);
        if(x<0){
            cerr << "error in reading byte" << endl;
            exit(-1);
        }
        else if (x<DIM) break;
        i++;
        //have read first 16 bytes (not data)
        vector<int> v;
        for (int k=0;k<DIM;k++){
            v.push_back(int(byte[k]));
        }
        bytes.push_back(v);
    }
    fclose(file);
    return bytes;
}

vector<int> readQuery(string filename,int index){
    FILE* file = fopen(filename.c_str(), "rb"); // Open the file in binary mode
    if (!file) {
        cerr << "Failed to open the file: " << filename << endl;
        exit(-1); // Return an empty vector if the file can't be opened
    }
    unsigned char byte[DIM];
    bool clear=true;
    int x=fread(&byte, sizeof(unsigned char), 16, file);//read first 16 bytes , not data
    if (x<16) exit(-1);//error
    int i=0;
    while (i<index && !feof(file)) {
        //read photo
        x=fread(&byte, sizeof(unsigned char), DIM, file);
        if(x<0){
            cerr << "error in reading byte" << endl;
            exit(-1);
        }
        else if (x<DIM) break;
        i++;
    }
    //read first i photos
    x=fread(&byte, sizeof(unsigned char), DIM, file);
    if(x<0){
        cerr << "error in reading byte" << endl;
        exit(-1);
    }
    else if (x<DIM) exit(-1);

    vector<int> v;
    for (int k=0;k<DIM;k++){
        v.push_back(int(byte[k]));
    }
    fclose(file);
    return v;
}

void printImage(vector<int> query){
    for (int i=0; i<DIM ;i++){
        if (query[i]==0) cout << " ";
        else cout << "0" ;
        if ((i+1)%28==0) cout <<endl;
    }
}