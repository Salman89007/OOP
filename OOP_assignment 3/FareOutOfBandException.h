#ifndef FAREOUTOFBANDEXCEPTION_H
#define FAREOUTOFBANDEXCEPTION_H

#include <string>
#include <exception>

class FareOutOfBandException : public std::exception {
private:
    std::string message;

public:
    FareOutOfBandException(double offered, double low, double high);
    ~FareOutOfBandException() throw();
    const char* what() const throw();
};

// Throws FareOutOfBandException if fare is outside 0.80 to 1.50 of recommended.
void checkFareBand(double fare, double recommended);

#endif