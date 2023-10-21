#include <iostream>
#include <vector>
using namespace std;


vector<vector<int>> init(vector<vector<int>> photos,int k);
void lloyds(const vector<vector<int>> &photos , vector<vector<double>> &centroids , vector<int> &belongsTo , vector<unordered_set<int>> &clusterAssignment);
void lshRange(const vector<vector<int>> &photos , vector<vector<int>> &centroids , vector<int> &belongsTo ,vector<unordered_set<int>> &clusterAssignment,const int L);
void cubeRange(const vector<vector<int>> &photos , vector<vector<int>> &centroids , vector<int> &belongsTo ,vector<unordered_set<int>> &clusterAssignment);
vector<double> silhouette(const vector<vector<int>> &photos, const vector<vector<double>> &centroids , const vector<unordered_set<int>> &clusterAssignment,const vector<int> &belongsTo);
