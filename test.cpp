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
    ifstream file(filename, ios::binary); // Open the file in binary mode

    if (!file.is_open()) {
        cerr << "Failed to open the file: " << filename << endl;
        exit(-1);
    }

    vector<int> bytes(784);
    int i=0,j=0;
    while (!file.eof()) {
        unsigned char byte;

        file >> byte;

        if (file.fail()) {
            cerr << "Failed to open the file: " << filename << endl;
            exit(-1);
        }

        if (i>=18 && (i-18)%4==0) {
            //cout << i << "byte:" << int(byte)<< endl;
            bytes.push_back(int(byte));
            j++;
            if(j==784) {
                j=0;
                break;
            }
        }
        // Read an integer (4 bytes) from the file and append it to the vector
        i++;
    }

    for (i=0;i<bytes.size();i++) {
        cout << bytes.at(i) << ",";
        if ((i+1)%28==0) cout << endl;
    }

    file.close();

}