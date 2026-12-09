#ifndef TRIP_H
#define TRIP_H

#include <iostream>
#include <string>

using namespace std;

struct Trip {
    string tripId;
    string route;
    string date;

    Trip(string tripId = "", string route = "", string date = "");
};

#endif