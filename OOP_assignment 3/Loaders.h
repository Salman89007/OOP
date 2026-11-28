#ifndef LOADERS_H
#define LOADERS_H

#include <string>
#include "collection.h"
#include "Passenger.h"
#include "Driver.h"
#include "Request.h"
#include "Trip.h"

int loadPassengers(Collection<Passenger>& c, const std::string& path);
int loadDrivers(Collection<Driver>& c, const std::string& path);
void savePassengers(const Collection<Passenger>& c, const std::string& path);
void saveDrivers(const Collection<Driver>& c, const std::string& path);
int loadRequests(Collection<Request>& reqs, const Collection<Passenger>& ps, const std::string& path);
int loadOffers(Collection<Request>& reqs, const Collection<Driver>& ds, const std::string& path);
int loadTrips(Collection<Trip>& trips, const std::string& path);

void saveRequests(const Collection<Request>& reqs, const std::string& path);
void saveOffers(const Collection<Request>& reqs, const std::string& path);   // offers live inside requests
void saveTrips(const Collection<Trip>& trips, const std::string& path);

Passenger* findPassenger(const Collection<Passenger>& c, const std::string& id);
Driver* findDriver(const Collection<Driver>& c, const std::string& id);
Request* findRequest(const Collection<Request>& c, const std::string& id);

#endif