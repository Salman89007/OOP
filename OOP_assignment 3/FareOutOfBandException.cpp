#include <sstream>
#include "FareOutOfBandException.h"

FareOutOfBandException::FareOutOfBandException(double offered, double low, double high) {
    std::stringstream ss;
    ss << "FareOutOfBandException: Rs " << offered
       << " is outside the band Rs " << low << " - Rs " << high << ".";
    message = ss.str();
}

FareOutOfBandException::~FareOutOfBandException() throw() {}

const char* FareOutOfBandException::what() const throw() {
    return message.c_str();
}

void checkFareBand(double fare, double recommended) {
    double low = 0.80 * recommended;
    double high = 1.50 * recommended;
    if (fare < low || fare > high)
        throw FareOutOfBandException(fare, low, high);
}