#include <iostream>
#include <vector>
#include <unordered_map>
#include "Flight_Planner/FlightFinder.cpp"
#include "Flight_Planner/Flight.h"
using namespace std;

int main(){
    vector<Flight> flights = {};
    unordered_map<int, vector<Flight>> flightplan;
    for (auto& flight : flights){
        flightplan[flight.startcity].push_back(flight);
    }
    int startcity, endcity, departtime, arrtime;
    cin >> startcity >> endcity >> departtime >> arrtime;
    vector<Flight> route1 = least_flights_earliest_route().route1(startcity, endcity, departtime, arrtime, flightplan);
    vector<Flight> route2 = cheapest_route().route1(startcity, endcity, departtime, arrtime, flightplan);
    vector<Flight> route3 = least_flights_cheapest_route().route1(startcity, endcity, departtime, arrtime, flightplan);

    for (auto flight : route1) cout << flight.flightno << "-";
    cout << endl;
    for (auto flight : route2) cout << flight.flightno << "-";
    cout << endl;
    for (auto flight : route3) cout << flight.flightno << "-";
    cout << endl;
}
