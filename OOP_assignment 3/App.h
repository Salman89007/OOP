#ifndef APP_H
#define APP_H

#include <string>
#include "collection.h"
#include "Zone.h"
#include "Distance.h"
#include "Passenger.h"
#include "Driver.h"
#include "Request.h"
#include "Trip.h"
#include "Counters.h"

class App {
public:
    static int liveCount;

    Collection<Zone> zones;
    Collection<Distance> distances;
    Collection<Passenger> passengers;
    Collection<Driver> drivers;
    Collection<Request> requests;
    Collection<Trip> trips;
    Counters counters;

    App();
    ~App();

    void load();           // PDF order (§6.2); creates data/ and empty files first (R14)
    void saveAll() const;  // passengers, drivers, requests, offers, trips
};

// Prints the live-object counters (R15). Call after the App is destroyed.
void printLiveCounts();

#endif