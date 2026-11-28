#ifndef TRIP_H
#define TRIP_H

#include <string>

class Trip {
private:
    std::string id, passengerId, driverId, pickupZone, dropZone, status;
    double agreedFare, commission;
    int ratingForDriver;      // given by passenger, 0 = not rated yet
    int ratingForPassenger;   // given by driver, 0 = not rated yet

public:
    static int liveCount;

    Trip(std::string id, std::string passengerId, std::string driverId,
         std::string pickupZone, std::string dropZone, std::string status,
         double agreedFare, double commission,
         int ratingForDriver, int ratingForPassenger);
    ~Trip();

    std::string getId() const;
    std::string getPassengerId() const;
    std::string getDriverId() const;
    std::string getPickupZone() const;
    std::string getDropZone() const;
    std::string getStatus() const;
    double getAgreedFare() const;
    double getCommission() const;
    int getRatingForDriver() const;
    int getRatingForPassenger() const;

    void setStatus(const std::string& s);
    void setRatingForDriver(int r);
    void setRatingForPassenger(int r);

    static double commissionFor(double fare);   // 7% of fare
};

#endif