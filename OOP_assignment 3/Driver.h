#ifndef DRIVER_H
#define DRIVER_H

#include <string>
#include "User.h"
#include "vehicle.h"

class Driver : public User {
private:
    Vehicle* vehicle;                       // owned
    std::string model, plate, status, currentZone;

public:
    static int liveCount;

    Driver(std::string id, std::string name, std::string number, std::string pin,
           double walletBalance, double ratingTotal, int ratingCount,
           Vehicle* vehicle, std::string model, std::string plate,
           std::string status, std::string currentZone);
    Driver(const Driver&) = delete;
    Driver& operator=(const Driver&) = delete;
    ~Driver();

    void showMenu();
    Vehicle* getVehicle() const { return vehicle; }
    std::string getModel() const { return model; }
    std::string getPlate() const { return plate; }
    std::string getStatus() const { return status; }
    std::string getCurrentZone() const { return currentZone; }
};

#endif