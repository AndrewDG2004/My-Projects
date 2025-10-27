#include <iostream>
#include <vector>
#include "Cargo_Packaging/Cargo_bin.h"
#include "Cargo_Packaging/AVLTree.h"
#include "Cargo_Packaging/Assignfit.cpp"
#include "Cargo_Packaging/Cargo.h"
using namespace std;

int main(){
    vector<Cargo> cargos = {Cargo(1,10,"RED"), Cargo(2,20,"GREEN"), Cargo(3,25,"BLUE"), Cargo(4,15,"YELLOW")};
    vector<CargoBin> bins = {CargoBin(1,100), CargoBin(2,100), CargoBin(3,100), CargoBin(4,100)};
    AVLTree<AVLTree<CargoBin>> Tree;
    for (CargoBin bin : bins){
        Tree.insert(bin);
    }
    for (auto& cargo : cargos){
        string color = cargo.color;

        if (color=="RED"){
            AVLTree<CargoBin> bintree = largestfit(Tree);
            CargoBin bin = min_id(bintree);
            bin.insert(cargo);
            Tree.insert(bin);
        }
        else if (color=="BLUE"){
            AVLTree<CargoBin> bintree = compactfit(cargo.size,Tree);
            CargoBin bin = min_id(bintree);
            bin.insert(cargo);
            Tree.insert(bin);
        }
        else if (color=="GREEN"){
            AVLTree<CargoBin> bintree = largestfit(Tree);
            CargoBin bin = max_id(bintree);
            bin.insert(cargo);
            Tree.insert(bin);
        }
        else {
            AVLTree<CargoBin> bintree = compactfit(cargo.size,Tree);
            CargoBin bin = max_id(bintree);
            bin.insert(cargo);
            Tree.insert(bin);
        }
    }
    for (auto& cargo : cargos){
        cout << cargo.bin_id << endl;
    }
};