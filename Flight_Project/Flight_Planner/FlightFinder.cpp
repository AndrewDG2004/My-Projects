#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include "Flight.h"
using namespace std;

class least_flights_earliest_route{
public:
    vector<Flight> route1(int startcity, int endcity, int departtime, int arrtime, unordered_map<int, vector<Flight>> flightplan){
        priority_queue<tuple<int,vector<Flight>>> flights;
        flights.push(make_tuple(departtime,vector<Flight>{}));
        vector<pair<int,vector<Flight>>>best_paths;

        while(!flights.empty() && best_paths.empty()){
            int nflights = flights.size();

            while (nflights>0){
                departtime = get<0>(flights.top());
                vector<Flight> flight_path = get<1>(flights.top());
                flights.pop();
                nflights-=1;
                int startc;
                if (flight_path.empty()) startc = startcity;
                else startc = flight_path.back().endcity;
                
                for (auto& flight : flightplan[startc]){
                    if (departtime > flight.departuretime || flight.arrivaltime > arrtime) continue;
                    vector<Flight>new_path = flight_path;
                    new_path.push_back(flight);
                    if (flight.endcity == endcity){
                    best_paths.push_back(make_pair(flight.arrivaltime, new_path));
                    }
                    flights.push(make_tuple(flight.arrivaltime+20,new_path));
                }
            }
        }
        int leasttime=1e9;
        vector<Flight> best_route;
        for (auto path : best_paths){
            if (path.first < leasttime) best_route = path.second; leasttime = path.first;
        }
        return best_route;
    }
};
class cheapest_route{
public:
    vector<Flight> route1(int startcity, int endcity, int departtime, int arrtime,unordered_map<int, vector<Flight>> flightplan){
        priority_queue<tuple<int, int, vector<Flight>>, 
                      vector<tuple<int, int, vector<Flight>>>, 
                      greater<>> flights;
        
        flights.push({0, departtime, {}});
        vector<Flight> best_route;
        int min_price = 1e9;

        while (!flights.empty()) {
            auto current_price = get<0>(flights.top());
            auto current_time = get<1>(flights.top());
            auto path = get<2>(flights.top());
            flights.pop();
            if (current_price >= min_price) continue;

            if (!path.empty() && path.back().endcity == endcity) {
                if (current_price < min_price) {
                    min_price = current_price;
                    best_route = path;
                }
                continue;
            }
            int current_city = path.empty() ? startcity : path.back().endcity;
            for (const Flight& flight : flightplan[current_city]) {
                if (current_time+20 > flight.departuretime || flight.arrivaltime >arrtime) continue;

                vector<Flight> new_path = path;
                new_path.push_back(flight);
                int new_price = current_price + flight.fare;
                flights.push({new_price, flight.arrivaltime, new_path});
            }
        }
        return best_route;
    }
};
class least_flights_cheapest_route{
public:
    vector<Flight> route1(int startcity, int endcity, int departtime, int arrtime,unordered_map<int, vector<Flight>> flightplan){
        priority_queue<tuple<int,vector<Flight>,int>> flights;
        flights.push(make_tuple(departtime,vector<Flight>{},0));
        vector<pair<int,vector<Flight>>>best_paths;

        while(!flights.empty() && best_paths.empty()){
            int nflights = flights.size();

            while (nflights>0){
                departtime = get<0>(flights.top());
                vector<Flight> flight_path = get<1>(flights.top());
                int current_fare = get<2>(flights.top());
                flights.pop();
                nflights-=1;
                int startc;
                if (flight_path.empty()) startc = startcity;
                else startc = flight_path.back().endcity;
                
                for (auto& flight : flightplan[startc]){
                    if (departtime > flight.departuretime || flight.arrivaltime > arrtime) continue;
                    vector<Flight>new_path = flight_path;
                    new_path.push_back(flight);
                    int total_fare = current_fare+flight.fare;
                    if (flight.endcity == endcity){
                    best_paths.push_back(make_pair(total_fare, new_path));
                    }
                    flights.push(make_tuple(flight.arrivaltime+20,new_path,total_fare));
                }
            }
        }
        int leastfare=1e9;
        vector<Flight> best_route;
        for (auto path : best_paths){
            if (path.first < leastfare) best_route = path.second; leastfare = path.first;
        }
        return best_route;
    }
};