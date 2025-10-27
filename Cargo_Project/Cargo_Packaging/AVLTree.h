#ifndef AVLTREE_H
#define AVLTREE_H
#include <vector>
#include <iostream>
#include "Cargo.h"
#include "Cargo_bin.h"
using namespace std;

template<typename T>
class AVLNode{
public:
    pair<int,T> data;
    AVLNode* left;
    AVLNode* right;
    int height;
    
    AVLNode(pair<int,T> data)
        : data(data), left(nullptr), right(nullptr), height(1) {}
};
template<typename T>
class AVLTree{
public: AVLNode<T>* root;

private:
    int height(AVLNode<T>* node) {
        return node ? node->height : 0;
    }
    int get_balance(AVLNode<T>* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }

    AVLNode<T>* rotate_right(AVLNode<T>* y) {
        AVLNode<T>* x = y->left;
        AVLNode<T>* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    AVLNode<T>* rotate_left(AVLNode<T>* x) {
        AVLNode<T>* y = x->right;
        AVLNode<T>* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }
    AVLNode<T>* insert1(AVLNode<T>* node, CargoBin bin, AVLTree<CargoBin>& bintree){
        if (!node){ 
            AVLNode<T>* node1 = new AVLNode<T>({bin.remaining_capacity, bintree});
            node1->data.second.root = node1->data.second.insert2(node1->data.second.root, bin);
            return node1;
        }
        if (bin.capacity < node->data.first){
            node->left = insert1(node->left, bin, bintree);
        }
        else if (bin.capacity > node->data.first){
            node->right = insert1(node->right, bin, bintree);
        }
        else{
            node->data.second.root = node->data.second.insert2(node->data.second.root, bin);
            return node;
        }
        node->height = max(height(node->left), height(node->right)) + 1;
        int balance = get_balance(node);

        if (balance > 1 && bin.capacity < node->left->data.first) return rotate_right(node);
        if (balance < -1 && bin.capacity > node->right->data.first) return rotate_left(node);
        if (balance > 1 && bin.capacity > node->left->data.first) {
            node->left = rotate_left(node->left);
            return rotate_right(node);
        }
        if (balance < -1 && bin.capacity < node->right->data.first) {
            node->right = rotate_right(node->right);
            return rotate_left(node);
        }
        return node;
    }
    AVLNode<T>* remove(AVLNode<T>* node, AVLNode<T>* cargoNode){
        int key = cargoNode->data.first;

    if (key < node->data.first)
        node->left = remove(node->left, cargoNode);
    else if (key > node->data.first)
        node->right = remove(node->right, cargoNode);
    else {
        if (!node->left || !node->right) {
            AVLNode<T>* temp = node->left ? node->left : node->right;
            delete node;
            return temp;
        } else {
            AVLNode<T>* successor = node->right;
            while (successor->left) successor = successor->left;
            node->data = successor->data;
            node->right = remove(node->right, successor);
        }
    }
    node->height = 1 + max(height(node->left), height(node->right));
    int bal = height(node->left) - height(node->right);

    if (bal > 1 && height(node->left->left) >= height(node->left->right))
        return rotate_right(node);
    if (bal > 1 && height(node->left->left) < height(node->left->right)) {
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }
    if (bal < -1 && height(node->right->right) >= height(node->right->left))
        return rotate_left(node);
    if (bal < -1 && height(node->right->right) < height(node->right->left)) {
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    return node;
}
    AVLNode<T>* min_value_node(AVLNode<T>* node){
    AVLNode<T>* current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

public:
    AVLTree() : root(nullptr) {}
    AVLNode<AVLTree<CargoBin>>* find_node(AVLNode<AVLTree<CargoBin>>* node, int capacity) {
    if (!node) return nullptr;
    if (capacity == node->data.first) return node;
    if (capacity < node->data.first) return find_node(node->left, capacity);
    return find_node(node->right, capacity);
}

    void insert(CargoBin bin) {
    // Find if a tree with this capacity already exists
    AVLNode<AVLTree<CargoBin>>* existing = find_node(root, bin.capacity);
    
    if (existing) {
        // Add to existing tree
        existing->data.second.insert2(existing->data.second.root, bin);
    } else {
        // Create new tree
        AVLTree<CargoBin> newTree;
        newTree.insert2(newTree.root, bin);
        root = insert1(root, bin, newTree);
    }
}
    void del(AVLNode<T>* node){
        root = remove(root, node);
    }
    AVLNode<T>* insert2(AVLNode<T>* node, CargoBin bin){
        if (!node) return new AVLNode<T>({bin.id, bin});
        if (bin.id < node->data.first) {node->left = insert2(node->left, bin);}
        else {node->right = insert2(node->right, bin);}

        node->height = max(height(node->left), height(node->right)) + 1;
        int balance = get_balance(node);

        if (balance > 1 && bin.id < node->left->data.first)
            return rotate_right(node);
        if (balance < -1 && bin.id > node->right->data.first)
            return rotate_left(node);
        if (balance > 1 && bin.id > node->left->data.first) {
            node->left = rotate_left(node->left);
            return rotate_right(node);
        }
        if (balance < -1 && bin.id < node->right->data.first) {
            node->right = rotate_right(node->right);
            return rotate_left(node);
        }
        return node;
    }
};

#endif 