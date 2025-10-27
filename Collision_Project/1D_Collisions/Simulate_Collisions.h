#ifndef SIMULATE_COLLISIONS_H
#define SIMULATE_COLLISIONS_H
#include <iostream>
#include <vector>
#include "Ball_Collision.h"
#include "PriorityQueue.h"
using namespace std;

void do_collision(Collision& collision, vector<Ball>& balls){
    Ball& b1 = balls[collision.index];
    Ball& b2 = balls[collision.index+1];
    b1.location=collision.location;
    b2.location=collision.location;

    double new_v1 = ((b1.mass - b2.mass) * b1.velocity + 2 * b2.mass * b2.velocity) / (b1.mass + b2.mass);
    double new_v2 = ((b2.mass - b1.mass) * b2.velocity + 2 * b1.mass * b1.velocity) / (b1.mass + b2.mass);

    b1.velocity = new_v1;
    b2.velocity = new_v2;
};
Collision get_collision(Ball b1, Ball b2){
    if (b1.velocity <= b2.velocity) return Collision(1e9, min(b1.index,b2.index), 0);
    double collisiontime = (b2.location - b1.location) / (b1.velocity - b2.velocity);
    return Collision(collisiontime, min(b1.index,b2.index),(collisiontime*b1.velocity)+b1.location);
};
vector<Collision> get_collisions(int max_collisions, int max_time, PriorityQueue<Collision> PQ_Collisions,
                                 vector<Ball>& balls, vector<Collision>& vec_collisions){
    vector<Collision> collisions;

    while (!PQ_Collisions.empty() && collisions.size()<max_collisions && PQ_Collisions.top().time<=max_time){
        Collision collision = PQ_Collisions.top();
        PQ_Collisions.pop();
        collisions.push_back(collision);
        do_collision(collision, balls);

        if (collision.index > 0){
            Collision& collision_old = vec_collisions[collision.index-1];
            Collision new_c = get_collision(balls[collision.index-1], balls[collision.index]);
            PQ_Collisions.update(collision_old, new_c);
            vec_collisions[collision.index-1] = new_c;
        }
        if (collision.index < balls.size()-2){
            Collision& collision_old = vec_collisions[collision.index+1];
            Collision new_c = get_collision(balls[collision.index+1],balls[collision.index+2]);
            PQ_Collisions.update(collision_old, new_c);
            vec_collisions[collision.index+1] = new_c;
        }
        vec_collisions[collision.index] = Collision(1e9, collision.index, 0);
        collision=Collision(1e9, collision.index, 0);
        PQ_Collisions.push(collision);
    }
    return  collisions;
};

#endif