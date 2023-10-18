#ifndef HELPER_H
#define HELPER_H
#include <vector>
#include <string>
#include <map>
using namespace std;

map<string, string> getArguments(int argc, char* argv[]);
double dist(vector<int> p,vector<int> q);
vector<vector<int>> readInput(string filename);
vector<vector<int>> readQuery(string filename,int index);
void printImage(vector<int> image);
int bSearch(vector<double>, double, double, double);

#endif