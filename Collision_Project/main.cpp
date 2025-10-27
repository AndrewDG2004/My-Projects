#include <iostream>
#include <vector>
#include "1D_Collisions/Simulate_Collisions.h"
#include "1D_Collisions/Ball_Collision.h"
#include "1D_Collisions/PriorityQueue.h"
using namespace std;

int main(){
    vector<Ball> balls =  {};
    int max_collisions = 4,max_time = 10;
    PriorityQueue<Collision> Collisions;
    vector<Collision> vec_collisions;
    int i=0;
    while (i<balls.size()-1){
        Collision collision = get_collision(balls[i],balls[i+1]);
        Collisions.push(collision);
        vec_collisions.push_back(collision);
        i++;
    }
    vector<Collision> collisions = get_collisions(max_collisions, max_time, Collisions, balls, vec_collisions);
    for (auto collision : collisions){
        cout << "Collision at time:" << collision.time 
             << " and at location:" << collision.location 
             << " Index:" << collision.index << endl;
    }
}