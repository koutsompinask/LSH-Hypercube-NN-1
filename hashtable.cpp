#include "hashtable.h"
#include <cstdlib>
#include <time.h>

bool HashTable::seeded = false;

HashTable::HashTable() : v_vects(K_DIM, vector<double>(DIM)),rs(K_DIM),table(TABLESIZE){
    //generate t
    if (!seeded) {
        srand(time(0));
        seeded=true;
    }
    t = double(rand()%(WIN*10))/10.0;

    //for normal dist
    random_device rd;
    mt19937 gen(rd());
    normal_distribution<double> dist(0.0, 1.0); 

    for (int i = 0 ; i < K_DIM ; i++){
        //generate r per h function
        rs[i]=rand()%100+1;
        for (int j = 0 ; j < DIM ; j++){
            v_vects[i][j] = abs(dist(gen));
            //cout << v_vects[i][j] << " ";
        }
        //cout << endl;
    }
    //create K vectors v (dimension d) for each h function as a K*D array
}

HashTable::~HashTable(){
    
}

void HashTable::print(){
    for (int i=0 ; i < TABLESIZE ; i++){
        cout << "bucket " << i << ": (" << table[i].size() << "points) ";
        // for (int j=0 ; j < table[i].size() ; j++){
        //     table[i][j].print();
        // }
        cout << "\n";
    }
}

int HashTable::g(vector<double> p){
    int g=0;
    vector<int> h(K_DIM);
    for (int i=0;i<K_DIM;i++){ //for K h functions
        double res=0.0;
        //find p*v
        for (int j=0;j<DIM;j++){ 
            res+=(this->v_vects[i][j])*p[j];
        }
        //+t div w
        h[i]=(div((res+t),WIN)).quot;
        g+=h[i]*rs[i];
    }
    return g;
}

void HashTable::place(vector<double> p){
    int id=this->g(p) % M_NUM;
    vector<double> p_place = p;
    HTObject ht(id,p_place);
    this->table[abs(id) % TABLESIZE].push_back(ht);
}