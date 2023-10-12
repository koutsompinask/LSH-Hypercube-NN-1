#ifndef HELPER_H
#define HELPER_H
#include <vector>
using namespace std;

double dist(vector<double> p,vector<double> q);
vector<vector<int>> readInput();
vector<int> readQuery(string filename,int index);
void printImage(vector<int> image);

#endif