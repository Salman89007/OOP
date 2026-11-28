#ifndef REQUEST_H
#define REQUEST_H

#include <string>
#include "collection.h"
#include "Offer.h"

class Request {
private:
    std::string id, passengerId, pickupZone, dropZone, tierTag, status, note;
    double offeredFare, recommendedFare;
    Collection<Offer> offers;   // composition (R6)

public:
    static int liveCount;

    Request(std::string id, std::string passengerId, std::string pickupZone,
            std::string dropZone, std::string tierTag, std::string status,
            std::string note, double offeredFare, double recommendedFare);
    ~Request();

    std::string getId() const;
    std::string getPassengerId() const;
    std::string getPickupZone() const;
    std::string getDropZone() const;
    std::string getTierTag() const;
    std::string getStatus() const;
    std::string getNote() const;
    double getOfferedFare() const;
    double getRecommendedFare() const;

    void setStatus(const std::string& s);
    void addOffer(Offer* o);
    int offerCount() const;
    Offer* getOffer(int i) const;
};

#endif