#ifndef CARGO_H
#define CARGO_H
#include <string>
#include <iostream>
using namespace std;

class Cargo{
public:
    int id;
    int size;
    string color;
    int bin_id;
    
    Cargo(int id, int size, string color)
        : id(id), size(size), color(color), bin_id(-1) {}
};

#endif