#include <string>
#include <iostream>
#include "Cargo.h"
#include "Cargo_bin.h"
#include "AVLTree.h"
#include <algorithm>
using namespace std;
AVLTree<CargoBin> largestfit(AVLTree<AVLTree<CargoBin>>& Tree){
    AVLNode<AVLTree<CargoBin>>* cargoNode = Tree.root;
    while (cargoNode->right != nullptr) cargoNode=cargoNode->right;
    return cargoNode->data.second;
}
AVLNode<AVLTree<CargoBin>>* compact_fit(int size, AVLNode<AVLTree<CargoBin>>* cargoNode, AVLNode<AVLTree<CargoBin>>* bestbintree) {
    if (cargoNode == nullptr) return bestbintree;
    
    if (cargoNode->data.first >= size) {
        if (bestbintree == nullptr || cargoNode->data.first < bestbintree->data.first) {
            bestbintree = cargoNode;
        }
        return compact_fit(size, cargoNode->left, bestbintree);
    } else {
        return compact_fit(size, cargoNode->right, bestbintree);
    }
}
AVLTree<CargoBin> compactfit(int size, AVLTree<AVLTree<CargoBin>>& Tree) {
    AVLNode<AVLTree<CargoBin>>* cargoNode = Tree.root;
    AVLNode<AVLTree<CargoBin>>* bestbintree = nullptr; // Initialize to nullptr
    bestbintree = compact_fit(size, cargoNode, bestbintree);
    
    if (bestbintree == nullptr) {
        RAISE_DETAILED_EXCEPTION("No suitable bin found for compact fit");
    }
    return bestbintree->data.second;
}
CargoBin min_id(AVLTree<CargoBin>& bintree) {
    if (bintree.root == nullptr) {
        RAISE_DETAILED_EXCEPTION("Attempt to get min_id from empty tree");
    }
    
    AVLNode<CargoBin>* cargoNode = bintree.root;
    while (cargoNode->left != nullptr) cargoNode = cargoNode->left;
    CargoBin result = cargoNode->data.second;
    bintree.del(cargoNode); // This now modifies the original tree
    return result;
}

CargoBin max_id(AVLTree<CargoBin>& bintree) {
    if (bintree.root == nullptr) {
        RAISE_DETAILED_EXCEPTION("Attempt to get max_id from empty tree");
    }
    
    AVLNode<CargoBin>* cargoNode = bintree.root;
    while (cargoNode->right != nullptr) cargoNode = cargoNode->right;
    CargoBin result = cargoNode->data.second;
    bintree.del(cargoNode); // This now modifies the original tree
    return result;
}