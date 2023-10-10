#include <iostream>
#include <vector>
#include <fstream>
#define L 3
using namespace std;
#include "hashtable.h"

vector<int> readInput();

int main(void){
    HashTable *ht[L];
    for (int i=0; i < L ; i++){
        ht[i] = new HashTable();
    }

    // for (int i = 0 ; i < L ; i++) {
    //     for (int j =0 ; j< 10 ; j++){
    //         vector<double> p = {j+0.0,j+1.0,j+2.0};
    //         ht[i]->place(p);
    //     }
    // }
    ht[0]->place(readInput());

    for (int i=0; i < L ; i++) {
        cout << "HASHTABLE " << i << endl;
        ht[i]->print();
        delete(ht[i]);
    }
    

    return 0;
}

vector<int> readInput(){
    string filename="input.dat";
    vector<int> data; // Vector to store the integers
    FILE* file = fopen(filename.c_str(), "rb"); // Open the file in binary mode
    if (!file) {
        cerr << "Failed to open the file: " << filename << endl;
        exit(-1); // Return an empty vector if the file can't be opened
    }

    vector<int> bytes;
    unsigned char byte;
    int i=0,j=0;
    bool t=true;
    while (!feof(file)) {
        //read byte
        if(fread(&byte, sizeof(unsigned char), 1, file)<0){
            cerr << "error in reading byte" << endl;
            exit(-1);
        }
        i++;
        //have read first 16 bytes (not data)
        if (i>=16 && t) {
            bytes.push_back(int(byte));//convert byte to int 0-255
            j++;//for counting bytes per image
            if(j==DIM) {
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
    return bytes;
}