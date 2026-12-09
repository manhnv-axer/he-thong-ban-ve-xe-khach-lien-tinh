#ifndef TRIPLIST_H
#define TRIPLIST_H

#include <iostream>
#include <vector>
#include "Trip.h"

using namespace std;

struct TripList {
    vector<Trip> data;
};

int findTripById(const TripList& list, string id);

void addTrip(TripList& list);

void removeTrip(TripList& list);

void printTrips(const TripList& list);

void searchTrip(const TripList& list);

#endif