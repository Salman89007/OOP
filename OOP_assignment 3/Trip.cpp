#include "Trip.h"

int Trip::liveCount = 0;

Trip::Trip(std::string id, std::string passengerId, std::string driverId,
           std::string pickupZone, std::string dropZone, std::string status,
           double agreedFare, double commission,
           int ratingForDriver, int ratingForPassenger)
    : id(id), passengerId(passengerId), driverId(driverId),
      pickupZone(pickupZone), dropZone(dropZone), status(status),
      agreedFare(agreedFare), commission(commission),
      ratingForDriver(ratingForDriver), ratingForPassenger(ratingForPassenger) {
    liveCount++;
}

Trip::~Trip() { liveCount--; }

std::string Trip::getId() const { return id; }
std::string Trip::getPassengerId() const { return passengerId; }
std::string Trip::getDriverId() const { return driverId; }
std::string Trip::getPickupZone() const { return pickupZone; }
std::string Trip::getDropZone() const { return dropZone; }
std::string Trip::getStatus() const { return status; }
double Trip::getAgreedFare() const { return agreedFare; }
double Trip::getCommission() const { return commission; }
int Trip::getRatingForDriver() const { return ratingForDriver; }
int Trip::getRatingForPassenger() const { return ratingForPassenger; }

void Trip::setStatus(const std::string& s) { status = s; }
void Trip::setRatingForDriver(int r) { ratingForDriver = r; }
void Trip::setRatingForPassenger(int r) { ratingForPassenger = r; }

double Trip::commissionFor(double fare) { return fare * 0.07; }