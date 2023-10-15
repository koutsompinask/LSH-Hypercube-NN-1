#ifndef HELPER_H
#define HELPER_H
#include <vector>
#include <map>
using namespace std;

map<string, string> getArguments(int argc, char* argv[]);
double dist(vector<int> p,vector<int> q);
vector<vector<int>> readInput();
vector<int> readQuery(string filename,int index);
void printImage(vector<int> image);

#endif