#include <iostream>
#include <vector>
using namespace std;


vector<vector<int>> init(vector<vector<int>> photos,int k);
void lloyds(const vector<vector<int>> &photos , vector<vector<double>> &centroids , vector<int> &belongsTo , vector<vector<int>> &clusterAssignment);
void lshRange(const vector<vector<int>> &photos , vector<vector<int>> &centroids , vector<int> &belongsTo ,vector<vector<int>> &clusterAssignment,const int L);
void cubeRange(const vector<vector<int>> &photos , vector<vector<int>> &centroids , vector<int> &belongsTo ,vector<vector<int>> &clusterAssignment);
vector<double> silhouette(const vector<vector<int>> &photos, const vector<vector<double>> &centroids , const vector<vector<int>> &clusterAssignment,const vector<int> &belongsTo);
