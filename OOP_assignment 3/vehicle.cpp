// vehicle.cpp
#include "vehicle.h"
#include "bike.h"
#include "rickshaw.h"
#include "CarEconomy.h"
#include "CarAC.h"

int Vehicle::liveCount = 0;

Vehicle* createVehicle(const std::string& tag) {
    if (tag == "BIKE") return new Bike();
    if (tag == "RICKSHAW") return new Rickshaw();
    if (tag == "CAR_ECONOMY") return new CarEconomy();
    if (tag == "CAR_AC") return new CarAC();
    return nullptr;   // unknown tag: caller reports it as a corrupt line (R14)
}