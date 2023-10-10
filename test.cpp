#include <iostream>
#include <vector>
#include <fstream>
#define L 3
using namespace std;
#include "hashtable.h"

void readInput();

int main(void){
    HashTable *ht[L];
    for (int i=0; i < L ; i++){
        ht[i] = new HashTable();
    }

    for (int i = 0 ; i < L ; i++) {
        for (int j =0 ; j< 10 ; j++){
            vector<double> p = {j+0.0,j+1.0,j+2.0};
            ht[i]->place(p);
        }
    }
    for (int i=0; i < L ; i++) {
        cout << "HASHTABLE " << i << endl;
        ht[i]->print();
        delete(ht[i]);
    }
    
    readInput();

    return 0;
}

void readInput(){
    string filename="input.dat";
    vector<int> data; // Vector to store the integers
    FILE* file = fopen(filename.c_str(), "rb"); // Open the file in binary mode
    if (!file) {
        cerr << "Failed to open the file: " << filename << endl;
        exit(-1); // Return an empty vector if the file can't be opened
    }

    vector<int> bytes;
    unsigned char line[4];
    int i=0,j=0;
    bool t=true;
    
    while (!feof(file)) {
        //read 4 bytes
        int x=fread(&line, sizeof(unsigned char), 4, file);
        if (x<4) break;//eof or error
        
        i+=4;

        //have read first 4 lines (not data)
        if (i>16 && t) {
            bytes.push_back(int((unsigned char)line[2]));//convert 3rd byte of line to int 0-255
            j++;//for counting bytes per image
            if(j==784) {
                j=0;//reset and move to other image
                t=false;//testing
            }
        }
    }
    for (i=0;i<bytes.size();i++) {//test print
        cout << bytes.at(i) << ",";
        if ((i+1)%28==0) cout << endl;
    }
    fclose(file);
}