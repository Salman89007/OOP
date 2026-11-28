#include <iostream>
#include <fstream>
#include <iomanip>
#include "Loaders.h"
#include "Utils.h"

int loadPassengers(Collection<Passenger>& c, const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) { std::cout << "cannot open " << path << "\n"; return 0; }

    int loaded = 0;
    std::string line, f[7];
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (splitFields(line, f, 7) != 7) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        double bal, total;
        int count;
        try {
            bal = std::stod(f[4]);
            total = std::stod(f[5]);
            count = std::stoi(f[6]);
        } catch (...) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        c.add(new Passenger(f[0], f[1], f[2], f[3], bal, total, count));
        loaded++;
    }
    return loaded;
}

int loadDrivers(Collection<Driver>& c, const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) { std::cout << "cannot open " << path << "\n"; return 0; }

    int loaded = 0;
    std::string line, f[12];
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (splitFields(line, f, 12) != 12) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        double bal, total;
        int count;
        try {
            bal = std::stod(f[4]);
            total = std::stod(f[5]);
            count = std::stoi(f[6]);
        } catch (...) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        Vehicle* v = createVehicle(f[7]);          // the factory (§6.3)
        if (v == nullptr) {
            std::cout << "corrupt line (unknown tier): " << line << "\n";
            continue;
        }
        c.add(new Driver(f[0], f[1], f[2], f[3], bal, total, count,
                         v, f[8], f[9], f[10], f[11]));
        loaded++;
    }
    return loaded;
}

void savePassengers(const Collection<Passenger>& c, const std::string& path) {
    std::ofstream file(path.c_str());
    file << std::fixed;
    for (int i = 0; i < c.size(); i++) {
        Passenger* p = c.get(i);
        file << p->getId() << "|" << p->getName() << "|" << p->getNumber() << "|"
             << p->getPin() << "|" << std::setprecision(2) << p->getBalance() << "|"
             << std::setprecision(1) << p->getRatingTotal() << "|"
             << p->getRatingCount() << "\n";
    }
}

void saveDrivers(const Collection<Driver>& c, const std::string& path) {
    std::ofstream file(path.c_str());
    file << std::fixed;
    for (int i = 0; i < c.size(); i++) {
        Driver* d = c.get(i);
        file << d->getId() << "|" << d->getName() << "|" << d->getNumber() << "|"
             << d->getPin() << "|" << std::setprecision(2) << d->getBalance() << "|"
             << std::setprecision(1) << d->getRatingTotal() << "|"
             << d->getRatingCount() << "|" << d->getVehicle()->getTag() << "|"
             << d->getModel() << "|" << d->getPlate() << "|"
             << d->getStatus() << "|" << d->getCurrentZone() << "\n";
    }
}Passenger* findPassenger(const Collection<Passenger>& c, const std::string& id) {
    for (int i = 0; i < c.size(); i++)
        if (c.get(i)->getId() == id) return c.get(i);
    return nullptr;
}

Driver* findDriver(const Collection<Driver>& c, const std::string& id) {
    for (int i = 0; i < c.size(); i++)
        if (c.get(i)->getId() == id) return c.get(i);
    return nullptr;
}

Request* findRequest(const Collection<Request>& c, const std::string& id) {
    for (int i = 0; i < c.size(); i++)
        if (c.get(i)->getId() == id) return c.get(i);
    return nullptr;
}

int loadRequests(Collection<Request>& reqs, const Collection<Passenger>& ps,
                 const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) { std::cout << "cannot open " << path << "\n"; return 0; }

    int loaded = 0;
    std::string line, f[9];
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (splitFields(line, f, 9) != 9) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        double offered, recommended;
        try {
            offered = std::stod(f[5]);
            recommended = std::stod(f[6]);
        } catch (...) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        if (findPassenger(ps, f[1]) == nullptr) {
            std::cout << "corrupt line (unknown passenger): " << line << "\n";
            continue;
        }
        // file order: id, passengerId, pickup, drop, tier, offered, recommended, status, note
        reqs.add(new Request(f[0], f[1], f[2], f[3], f[4], f[7], f[8], offered, recommended));
        loaded++;
    }
    return loaded;
}

int loadOffers(Collection<Request>& reqs, const Collection<Driver>& ds,
               const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) { std::cout << "cannot open " << path << "\n"; return 0; }

    int loaded = 0;
    std::string line, f[5];
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (splitFields(line, f, 5) != 5) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        double fare;
        try { fare = std::stod(f[3]); }
        catch (...) { std::cout << "corrupt line: " << line << "\n"; continue; }

        Request* r = findRequest(reqs, f[1]);
        Driver* d = findDriver(ds, f[2]);
        if (r == nullptr || d == nullptr) {
            std::cout << "corrupt line (unknown request or driver): " << line << "\n";
            continue;
        }
        // file order: id, requestId, driverId, fare, status
        r->addOffer(new Offer(f[0], f[1], f[2], f[4], fare, d->getRating()));
        loaded++;
    }
    return loaded;
}

static int parseRating(const std::string& s) {      // "-" means not rated
    if (s == "-") return 0;
    return std::stoi(s);
}

int loadTrips(Collection<Trip>& trips, const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) { std::cout << "cannot open " << path << "\n"; return 0; }

    int loaded = 0;
    std::string line, f[10];
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (splitFields(line, f, 10) != 10) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        double fare, commission;
        int rd, rp;
        try {
            fare = std::stod(f[5]);
            commission = std::stod(f[6]);
            rd = parseRating(f[8]);
            rp = parseRating(f[9]);
        } catch (...) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        // file order: id, passengerId, driverId, pickup, drop, fare, commission, status, r1, r2
        trips.add(new Trip(f[0], f[1], f[2], f[3], f[4], f[7], fare, commission, rd, rp));
        loaded++;
    }
    return loaded;
}

void saveRequests(const Collection<Request>& reqs, const std::string& path) {
    std::ofstream file(path.c_str());
    file << std::fixed << std::setprecision(2);
    for (int i = 0; i < reqs.size(); i++) {
        Request* r = reqs.get(i);
        file << r->getId() << "|" << r->getPassengerId() << "|" << r->getPickupZone() << "|"
             << r->getDropZone() << "|" << r->getTierTag() << "|" << r->getOfferedFare() << "|"
             << r->getRecommendedFare() << "|" << r->getStatus() << "|" << r->getNote() << "\n";
    }
}

void saveOffers(const Collection<Request>& reqs, const std::string& path) {
    std::ofstream file(path.c_str());
    file << std::fixed << std::setprecision(2);
    for (int i = 0; i < reqs.size(); i++) {
        Request* r = reqs.get(i);
        for (int j = 0; j < r->offerCount(); j++) {
            Offer* o = r->getOffer(j);
            file << o->get_id() << "|" << o->get_requestId() << "|" << o->get_driverId() << "|"
                 << o->get_fare() << "|" << o->get_status() << "\n";
        }
    }
}

void saveTrips(const Collection<Trip>& trips, const std::string& path) {
    std::ofstream file(path.c_str());
    file << std::fixed << std::setprecision(2);
    for (int i = 0; i < trips.size(); i++) {
        Trip* t = trips.get(i);
        file << t->getId() << "|" << t->getPassengerId() << "|" << t->getDriverId() << "|"
             << t->getPickupZone() << "|" << t->getDropZone() << "|" << t->getAgreedFare() << "|"
             << t->getCommission() << "|" << t->getStatus() << "|";
        if (t->getRatingForDriver() == 0) file << "-"; else file << t->getRatingForDriver();
        file << "|";
        if (t->getRatingForPassenger() == 0) file << "-"; else file << t->getRatingForPassenger();
        file << "\n";
    }
}