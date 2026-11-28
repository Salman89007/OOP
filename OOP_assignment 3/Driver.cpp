#include <iostream>
#include "Driver.h"

int Driver::liveCount = 0;

Driver::Driver(std::string id, std::string name, std::string number, std::string pin,
               double walletBalance, double ratingTotal, int ratingCount,
               Vehicle* vehicle, std::string model, std::string plate,
               std::string status, std::string currentZone)
    : User(id, name, number, pin, walletBalance, ratingTotal, ratingCount),
      vehicle(vehicle), model(model), plate(plate),
      status(status), currentZone(currentZone) {
    liveCount++;
}

Driver::~Driver() {
    delete vehicle;
    liveCount--;
}

void Driver::showMenu() {
    std::cout << "1. Open requests for my tier\n"
              << "2. My active trip\n"
              << "3. Earnings and wallet\n"
              << "4. Trip history\n"
              << "0. Logout\n";
}