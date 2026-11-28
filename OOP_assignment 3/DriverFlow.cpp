#include <iostream>
#include <iomanip>
#include "DriverFlow.h"
#include "Loaders.h"
#include "vehicle.h"
#include "FareOutOfBandException.h"
#include <cctype>

static Driver* login(App& app);   // forward declaration

static bool alreadyOffered(Request* r, Driver* d) {
    for (int i = 0; i < r->offerCount(); i++)
        if (r->getOffer(i)->get_driverId() == d->getId()) return true;
    return false;
}

static void openRequests(App& app, Driver* d) {
    Request* list[100];
    int n = 0;
    for (int i = 0; i < app.requests.size() && n < 100; i++) {
        Request* r = app.requests.get(i);
        // compares tags only; no tier test (R1)
        if (r->getStatus() == "OPEN" && r->getTierTag() == d->getVehicle()->getTag()
            && !alreadyOffered(r, d))
            list[n++] = r;
    }
    if (n == 0) { std::cout << "No open requests for your tier.\n"; return; }

    std::cout << std::fixed << std::setprecision(2);
    for (int i = 0; i < n; i++)
        std::cout << i + 1 << ". " << list[i]->getId() << " " << list[i]->getPickupZone()
                  << "->" << list[i]->getDropZone() << " their offer Rs " << list[i]->getOfferedFare()
                  << " recommended Rs " << list[i]->getRecommendedFare()
                  << " note: " << list[i]->getNote() << "\n";

    int k;
    std::cout << "Request # (0 = back): "; std::cin >> k;
    if (k < 1 || k > n) return;
    Request* r = list[k - 1];

    char c;
    std::cout << "[a]ccept [c]ounter [d]ecline: "; std::cin >> c;
    double fare;
    std::string status;
    if (c == 'a') {
        fare = r->getOfferedFare();
        status = "ACCEPTED";
    } else if (c == 'c') {
        std::cout << "Your counter: "; std::cin >> fare;
        try {
            checkFareBand(fare, r->getRecommendedFare());   // R7, nothing changed on throw
        } catch (const FareOutOfBandException& e) {
            std::cout << "[ERROR] " << e.what() << "\nNothing was saved.\n";
            return;
        }
        status = "COUNTERED";
    } else {
        std::cout << "Declined.\n";
        return;
    }
    std::string id = app.counters.nextId('O');
    r->addOffer(new Offer(id, r->getId(), d->getId(), status, fare, d->getRating()));
    saveOffers(app.requests, "data/offers.txt");
    std::cout << "Offer " << id << " created. Status: " << status << "\n";
}

static Trip* activeTrip(App& app, Driver* d) {
    for (int i = 0; i < app.trips.size(); i++) {
        Trip* t = app.trips.get(i);
        if (t->getDriverId() == d->getId() && t->getStatus() == "MATCHED") return t;
    }
    return nullptr;
}

static void activeTripMenu(App& app, Driver* d) {
    Trip* t = activeTrip(app, d);
    if (!t) { std::cout << "No active trip.\n"; return; }
    Passenger* p = findPassenger(app.passengers, t->getPassengerId());

    std::cout << std::fixed << std::setprecision(2)
              << "Trip " << t->getId() << " " << t->getPickupZone() << "->" << t->getDropZone()
              << "\nPassenger " << (p ? p->getName() : "?")
              << "\nFare Rs " << t->getAgreedFare()
              << "\nYour earnings Rs " << t->getAgreedFare() - t->getCommission() << "\n"
              << "[c]omplete [b]ack: ";
    char c; std::cin >> c;
    if (c != 'c') return;

    t->setStatus("COMPLETED");
    int score;
    do {
        std::cout << "Rate the passenger (1-5): "; std::cin >> score;
    } while (score < 1 || score > 5);
    t->setRatingForPassenger(score);
    if (p) {
        p->addRating(score);                      // R4: total + count
        std::cout << "New passenger rating: " << p->getRating() << "\n";
    }
    app.saveAll();
    std::cout << "Trip " << t->getId() << " marked COMPLETED.\n";
}

static void earnings(App& app, Driver* d) {
    double total = 0;
    for (int i = 0; i < app.trips.size(); i++) {
        Trip* t = app.trips.get(i);
        if (t->getDriverId() == d->getId() && t->getStatus() == "COMPLETED")
            total += t->getAgreedFare() - t->getCommission();
    }
    std::cout << std::fixed << std::setprecision(2)
              << "Earnings Rs " << total << "  Wallet Rs " << d->getBalance() << "\n";
}

static void history(App& app, Driver* d) {
    int n = 0;
    for (int i = 0; i < app.trips.size(); i++) {
        Trip* t = app.trips.get(i);
        if (t->getDriverId() != d->getId()) continue;
        std::cout << t->getId() << " " << t->getPickupZone() << "->" << t->getDropZone()
                  << " Rs " << t->getAgreedFare() << " " << t->getStatus() << "\n";
        n++;
    }
    if (n == 0) std::cout << "No trips yet.\n";
}

void driverMode(App& app) {
    Driver* d = login(app);
    if (!d) return;
    std::cout << "Welcome, " << d->getName() << " (" << d->getModel() << ", "
              << d->getPlate() << ")\n";
    while (true) {
        d->showMenu();
        int c; std::cout << "Select: "; std::cin >> c;
        if (c == 1) openRequests(app, d);
        else if (c == 2) activeTripMenu(app, d);
        else if (c == 3) earnings(app, d);
        else if (c == 4) history(app, d);
        else if (c == 0) return;
    }
}static const char* DTAGS[4] = { "BIKE", "RICKSHAW", "CAR_ECONOMY", "CAR_AC" };

static std::string readNoSpaces() {
    std::string line, out;
    std::getline(std::cin, line);
    for (size_t i = 0; i < line.size(); i++)
        if (line[i] != ' ') out += line[i];
    return out;
}

static bool allDigits(const std::string& s, size_t minLen, size_t maxLen) {
    if (s.size() < minLen || s.size() > maxLen) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

static Driver* registerDriver(App& app, const std::string& phone) {
    std::string name, model, plate, pin;
    std::cout << "Name: ";
    std::getline(std::cin, name);
    std::cout << "Choose a 4-digit PIN: ";
    pin = readNoSpaces();
    if (name.empty() || name.find('|') != std::string::npos || !allDigits(pin, 4, 4)) {
        std::cout << "Invalid name or PIN.\n";
        return nullptr;
    }
    std::cout << "1. Bike  2. Rickshaw  3. Economy Car  4. AC Car\nTier: ";
    std::string t = readNoSpaces();
    if (t.size() != 1 || t[0] < '1' || t[0] > '4') {
        std::cout << "Invalid tier.\n";
        return nullptr;
    }
    std::cout << "Vehicle model: ";
    std::getline(std::cin, model);
    std::cout << "Plate: ";
    std::getline(std::cin, plate);
    if (model.empty() || plate.empty() || model.find('|') != std::string::npos
        || plate.find('|') != std::string::npos) {
        std::cout << "Invalid model or plate.\n";
        return nullptr;
    }

    Vehicle* v = createVehicle(DTAGS[t[0] - '1']);       // factory (§6.3)
    std::string id = app.counters.nextId('D');
    Driver* d = new Driver(id, name, phone, pin, 1000.0, 0.0, 0,
                           v, model, plate, "ONLINE", "Z1");
    app.drivers.add(d);
    saveDrivers(app.drivers, "data/drivers.txt");
    std::cout << "Registered. Your ID is " << id << ". Starting wallet Rs 1000.\n";
    return d;
}

static Driver* login(App& app) {
    std::cin.ignore(10000, '\n');
    std::cout << "Phone: ";
    std::string phone = readNoSpaces();
    if (!allDigits(phone, 10, 13)) {
        std::cout << "Invalid phone number.\n";
        return nullptr;
    }
    Driver* found = nullptr;
    for (int i = 0; i < app.drivers.size(); i++)
        if (app.drivers.get(i)->getNumber() == phone) found = app.drivers.get(i);

    if (found == nullptr) {
        std::cout << "Not in records. Register as a new driver? (y/n): ";
        if (readNoSpaces() != "y") return nullptr;
        return registerDriver(app, phone);
    }
    std::cout << "PIN : ";
    if (found->getPin() != readNoSpaces()) {
        std::cout << "Wrong PIN.\n";
        return nullptr;
    }
    return found;
}