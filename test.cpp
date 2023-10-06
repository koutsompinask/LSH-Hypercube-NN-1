#include <iostream>
#include <vector>
using namespace std;
#include "hashtable.h"

int main(void){
    HashTable ht;
    for (int i = 0 ; i < 20 ; i++) ht.place(i);
    ht.print();
    return 0;
}