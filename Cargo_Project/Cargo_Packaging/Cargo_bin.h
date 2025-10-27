#ifndef CARGO_BIN_H
#define CARGO_BIN_H
#include <vector>
#include <iostream>
#include "Cargo.h"
using namespace std;

class CargoBin{
public:
    int id;
    int capacity;
    int remaining_capacity;
    vector<Cargo> cargos;
    
    CargoBin(int id, int capacity)
        : id(id), capacity(capacity), remaining_capacity(capacity), cargos({}) {}
    
    void insert(Cargo& cargo){
        cargos.push_back(cargo);
        remaining_capacity-=cargo.size;
        cargo.bin_id=id;
    }
};

#endif