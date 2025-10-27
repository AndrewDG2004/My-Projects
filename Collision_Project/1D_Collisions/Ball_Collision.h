#ifndef BALL_H
#define BALL_H
#include <iostream>
using namespace std;

class Ball{
public:
    int index;
    double mass;
    double velocity;
    double location;

    Ball (int index, double mass, double velocity, double location)
        : index(index), mass(mass), velocity(velocity), location(location) {}
};

class Collision{
public:
    double time;
    int index;
    double location;

    Collision (double time, int index, double location)
        : time(time), index(index), location(location) {}

    bool operator<(const Collision& other) const {
        if (time != other.time) return time < other.time;
        return index < other.index;
    }
    bool operator==(const Collision& other) const {
        return index == other.index;
    }
};
template <>
struct hash<Collision> {
    int operator()(Collision& c){
        int h1 = hash<int>()(c.index);
        int h2 = hash<double>()(c.time);
        int h3 = hash<double>()(c.location);
        return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
};
#endif 