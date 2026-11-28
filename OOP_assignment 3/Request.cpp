#include "Request.h"

int Request::liveCount = 0;

Request::Request(std::string id, std::string passengerId, std::string pickupZone,
                 std::string dropZone, std::string tierTag, std::string status,
                 std::string note, double offeredFare, double recommendedFare)
    : id(id), passengerId(passengerId), pickupZone(pickupZone), dropZone(dropZone),
      tierTag(tierTag), status(status), note(note),
      offeredFare(offeredFare), recommendedFare(recommendedFare) {
    liveCount++;
}

Request::~Request() { liveCount--; }

std::string Request::getId() const { return id; }
std::string Request::getPassengerId() const { return passengerId; }
std::string Request::getPickupZone() const { return pickupZone; }
std::string Request::getDropZone() const { return dropZone; }
std::string Request::getTierTag() const { return tierTag; }
std::string Request::getStatus() const { return status; }
std::string Request::getNote() const { return note; }
double Request::getOfferedFare() const { return offeredFare; }
double Request::getRecommendedFare() const { return recommendedFare; }

void Request::setStatus(const std::string& s) { status = s; }
void Request::addOffer(Offer* o) { offers.add(o); }
int Request::offerCount() const { return offers.size(); }
Offer* Request::getOffer(int i) const { return offers.get(i); }