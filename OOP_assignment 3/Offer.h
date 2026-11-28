#ifndef OFFER_H
#define OFFER_H

#include <string>
class Offer
{
protected:
    std::string id, requestId, driverId, status;
    double fare, driverRating;

public:
    static int liveCount;
    Offer(std::string id, std::string requestId, std::string driverId, std::string status, double fare, double driverRating) : id(id), requestId(requestId), driverId(driverId), status(status), fare(fare), driverRating(driverRating) { liveCount++; }

    std::string get_id() const
    {
        return id;
    }
    std::string get_requestId() const
    {
        return requestId;
    }
    std::string get_driverId() const
    {
        return driverId;
    }
    std::string get_status() const
    {
        return status;
    }
    double get_fare() const
    {
        return fare;
    }
    double get_driverRating() const
    {
        return driverRating;
    }
    void setStatus(const std::string &s)
    {
        status = s;
    }
    ~Offer() { liveCount--; }
    bool operator==(const Offer &o)const
    {
        return id == o.id;
    }
    bool operator<(const Offer &o)const
    {
        return fare < o.fare;
    }
    bool lessByFare(const Offer&o)const{
        return fare < o.fare;

    }
    bool lessByRating(const Offer&o) const{
        return driverRating < o.driverRating;
        
    }
};

#endif