#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H
#include <iostream>
#include <vector>
#include <unordered_map>
#include "Exception.h"
using namespace std;

template<typename T>
class PriorityQueue{
    vector<T> heap;
    unordered_map<T, int> index_map;
private:
    void swapAndUpdate(int i, int j) {
        swap(heap[i], heap[j]);
        index_map[heap[i]] = i;
        index_map[heap[j]] = j;
    }
    void heapifyUp(int i){
        while (i>0){
            int parent = (i-1)/2;
            if (heap[i] < heap[parent]){
                swapAndUpdate(i, parent);
                i = parent;
            } 
            else{
                break;
            }
        }
    }
    void heapifyDown(int i){
        int size = heap.size();
        while (true){
            int left = 2*i + 1;
            int right = 2*i + 2;
            int smallest = i;

            if (left < size && heap[left] < heap[smallest]) smallest = left;
            if (right < size && heap[right] < heap[smallest]) smallest = right;

            if (smallest != i){
                swapAndUpdate(i, smallest);
                i = smallest;
            }
            else{
                break;
            }
        }
    }
public:
    void push(const T& val){
        heap.push_back(val);
        index_map[val] = heap.size() - 1;
        heapifyUp(heap.size() - 1);
    }
    T pop(){
        T top = heap[0];
        index_map.erase(top);
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            index_map[heap[0]] = 0;
            heapifyDown(0);
        }
        return top;
    }
    T top(){
        T top = heap[0];
        return top;
    }
    bool empty(){
        return heap.empty();
    }
    int size(){
        return heap.size();
    }
    void update(T old_val, T new_val) {
        if (index_map.find(old_val) == index_map.end())
            return;

        int i = index_map[old_val];
        heap[i] = new_val;

        index_map.erase(old_val);
        index_map[new_val] = i;

        if (new_val < old_val)
            heapifyUp(i);
        else
            heapifyDown(i);
    }
};

#endif