#include "hypercube.h"
#include <cstdlib>
#include <cmath>
#include <bitset>

HyperCube::HyperCube(int D_DIM) :D_DIM(D_DIM),v_vects(D_DIM, vector<double>(DIM)),rs(D_DIM),ts(D_DIM),table(pow(2,D_DIM)){
    //init distributions
    random_device rd;
    mt19937 generator(rd());
    normal_distribution<double> dist(0.0, 1.0);
    uniform_int_distribution<uint> r_dist(0.0,UINT32_MAX);
    uniform_int_distribution<uint> t_dist(0.0,WIN*10);

    for (int i = 0 ; i < D_DIM ; i++){
        rs[i]=r_dist(generator); //generate r per h function
        ts[i]=double(t_dist(generator)/10.0); //generate t per h function 
        for (int j = 0 ; j < DIM ; j++){
            v_vects[i][j] = abs(dist(generator)); //create K vectors v (dimension d) for each h function as a K*D array
        }
    }
}

int HyperCube::hash(vector<int> p){
    char val[D_DIM+1];
    for (int i=0;i<D_DIM;i++){ //for K h functions
        double res=0.0;
        //find p*v
        for (int j=0;j<DIM;j++){ 
            res+=(v_vects[i][j])*(p[j]);
        }
        //+t div w
        uint h=unsigned(floor((res+ts[i])/WIN));
        val[i]='0'+(h%2);
    }
    val[D_DIM]='\0';
    int decimalValue = strtol(val, NULL, 2);
    //cout << val << " " << decimalValue;
    return decimalValue;
}

void HyperCube::place(vector<int> p,int index){
    vector<int> p_place = p;
    HCObject ht(p_place,index);
    this->table[hash(p)].push_back(ht);
}

void HyperCube::print(){
    for (int i=0 ; i < table.size() ; i++){
        cout << "bucket " << i << ": (" << table[i].size() << "points) ";
        // for (int j=0 ; j < table[i].size() ; j++){
        //     table[i][j].print();
        // }
        cout << "\n";
    }
}