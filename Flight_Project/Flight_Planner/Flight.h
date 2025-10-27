#ifndef FLIGHT_H
#define FLIGHT_H
#include <iostream>
using namespace std;

class Flight{
public:
    int flightno;        
    int startcity;       
    int endcity;            
    int departuretime;
    int arrivaltime;    
    int fare; 

    Flight(int no, int startcity, int endcity, int departuretime, int arrivaltime, int fare) 
        : flightno(no), startcity(startcity), endcity(endcity), 
          departuretime(departuretime), arrivaltime(arrivaltime), fare(fare) {}
          
    bool operator<(const Flight& other) const {
    return fare < other.fare; 
}
};

#endif