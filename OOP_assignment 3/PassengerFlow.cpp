#include <iostream>
#include <iomanip>
#include "PassengerFlow.h"
#include "vehicle.h"
#include "Loaders.h"
#include "FareOutOfBandException.h"
#include <stdexcept>
#include <cctype>

static const char *TAGS[4] = {"BIKE", "RICKSHAW", "CAR_ECONOMY", "CAR_AC"};
static const char *NAMES[4] = {"Bike", "Rickshaw", "Economy Car", "AC Car"};
static Passenger *login(App &app);

static Request *activeRequest(App &app, Passenger *p)
{
    for (int i = 0; i < app.requests.size(); i++)
    {
        Request *r = app.requests.get(i);
        if (r->getPassengerId() == p->getId() && r->getStatus() == "OPEN")
            return r;
    }
    return nullptr;
}

static void postRequest(App &app, Passenger *p)
{
    if (activeRequest(app, p))
    {
        std::cout << "You already have an open request.\n";
        return;
    }
    for (int i = 0; i < app.zones.size(); i++)
        std::cout << app.zones.get(i)->getID() << " " << app.zones.get(i)->getName() << "\n";

    std::string from, to;
    std::cout << "Pickup : ";
    std::cin >> from;
    std::cout << "Drop-off: ";
    std::cin >> to;
    double km = getDistance(app.distances, from, to);
    if (km <= 0)
    {
        std::cout << "Invalid zones.\n";
        return;
    }
    std::cout << "Distance: " << km << " km\n";

    double rec[4];
    for (int i = 0; i < 4; i++)
    {
        Vehicle *v = createVehicle(TAGS[i]);
        rec[i] = v->calculateFare(km); // polymorphic call (R1)
        delete v;
        std::cout << i + 1 << ". " << NAMES[i] << "  Rs " << std::fixed << std::setprecision(0)
                  << rec[i] << "  band Rs " << 0.8 * rec[i] << " - Rs " << 1.5 * rec[i] << "\n";
    }
    int tier;
    std::cout << "Tier: ";
    std::cin >> tier;
    if (tier < 1 || tier > 4)
    {
        std::cout << "Invalid tier.\n";
        return;
    }

    double offer;
    while (true)
    {
        std::cout << "Your offer: ";
        std::cin >> offer;
        try
        {
            checkFareBand(offer, rec[tier - 1]); // throws, nothing changed (R7)
            break;
        }
        catch (const FareOutOfBandException &e)
        {
            std::cout << "[ERROR] " << e.what() << "\nNothing was saved.\n";
        }
    }
    std::string note;
    std::cout << "Note (optional): ";
    std::cin.ignore(10000, '\n');
    std::getline(std::cin, note);

    std::string id = app.counters.nextId('R');
    app.requests.add(new Request(id, p->getId(), from, to, TAGS[tier - 1], "OPEN",
                                 note, offer, rec[tier - 1]));
    saveRequests(app.requests, "data/requests.txt");
    std::cout << "Request " << id << " created. Status: OPEN\n";
}

// Simple selection sort of an index array, using Offer's comparison functions (R11).
static void sortOffers(Request *r, int order[], bool byRating)
{
    int n = r->offerCount();
    for (int i = 0; i < n; i++)
        order[i] = i;
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
        {
            Offer *a = r->getOffer(order[i]);
            Offer *b = r->getOffer(order[j]);
            bool swapIt = byRating ? b->lessByRating(*a) : b->lessByFare(*a);
            if (swapIt)
            {
                int t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
        }
}

static void acceptOffer(App &app, Request *r, Offer *o)
{
    try
    {
        if (o->get_status() == "REJECTED" || r->getStatus() != "OPEN")
            throw std::runtime_error("Stale offer: it can no longer be accepted (R9).");

        Driver *d = findDriver(app.drivers, o->get_driverId());
        if (!d)
            throw std::runtime_error("Driver not found.");

        double fare = o->get_fare();
        double comm = Trip::commissionFor(fare);
        std::cout << "Agreed fare Rs " << std::fixed << std::setprecision(2) << fare
                  << "\nCommission (7%) Rs " << comm << " deducted from driver's wallet\n"
                  << "Driver wallet Rs " << d->getBalance() << " -> Rs " << d->getBalance() - comm << "\n";
        std::cout << "Confirm? (y/n): ";
        char c;
        std::cin >> c;
        if (c != 'y')
        {
            std::cout << "Cancelled.\n";
            return;
        }

        if (!d->deductFromWallet(comm))
        { // R8: fail, request stays open
            std::cout << "Driver cannot pay the commission. Request stays open.\n";
            return;
        }
        std::string tid = app.counters.nextId('T');
        app.trips.add(new Trip(tid, r->getPassengerId(), d->getId(), r->getPickupZone(),
                               r->getDropZone(), "MATCHED", fare, comm, 0, 0));
        r->setStatus("MATCHED");
        for (int i = 0; i < r->offerCount(); i++)
            r->getOffer(i)->setStatus(r->getOffer(i) == o ? "ACCEPTED" : "REJECTED");
        app.saveAll();
        std::cout << "Trip " << tid << " created. Status: MATCHED\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "[ERROR] " << e.what() << "\n";
    }
}

static void viewOffers(App &app, Passenger *p)
{
    Request *r = activeRequest(app, p);
    if (!r)
    {
        std::cout << "No open request.\n";
        return;
    }
    if (r->offerCount() == 0)
    {
        std::cout << "No offers yet.\n";
        return;
    }

    bool byRating = false;
    while (true)
    {
        int order[100];
        int n = r->offerCount() < 100 ? r->offerCount() : 100;
        sortOffers(r, order, byRating);
        std::cout << "--- OFFERS FOR " << r->getId() << " (sorted by "
                  << (byRating ? "rating" : "fare") << ") ---\n";
        for (int i = 0; i < n; i++)
        {
            Offer *o = r->getOffer(order[i]);
            Driver *d = findDriver(app.drivers, o->get_driverId());
            std::cout << i + 1 << ". " << (d ? d->getName() : "?") << "  rating "
                      << std::fixed << std::setprecision(2) << o->get_driverRating()
                      << "  Rs " << o->get_fare() << "  " << o->get_status() << "\n";
        }
        std::cout << "[f]are [r]ating [a]ccept [x]cancel request [b]ack: ";
        char c;
        std::cin >> c;
        if (c == 'f')
            byRating = false;
        else if (c == 'r')
            byRating = true;
        else if (c == 'a')
        {
            int k;
            std::cout << "Accept offer #: ";
            std::cin >> k;
            if (k < 1 || k > n)
            {
                std::cout << "Invalid.\n";
                continue;
            }
            acceptOffer(app, r, r->getOffer(order[k - 1]));
            return;
        }
        else if (c == 'x')
        {
            r->setStatus("CANCELLED");
            saveRequests(app.requests, "data/requests.txt");
            std::cout << "Request cancelled.\n";
            return;
        }
        else
            return;
    }
}

static void tripHistory(App &app, Passenger *p)
{
    int n = 0;
    for (int i = 0; i < app.trips.size(); i++)
    {
        Trip *t = app.trips.get(i);
        if (t->getPassengerId() != p->getId())
            continue;
        std::cout << t->getId() << " " << t->getPickupZone() << "->" << t->getDropZone()
                  << " Rs " << t->getAgreedFare() << " " << t->getStatus() << "\n";
        n++;
    }
    if (n == 0)
        std::cout << "No trips yet.\n";
}

static void rateDriver(App &app, Passenger *p)
{
    for (int i = 0; i < app.trips.size(); i++)
    {
        Trip *t = app.trips.get(i);
        if (t->getPassengerId() != p->getId() || t->getStatus() != "COMPLETED" || t->getRatingForDriver() != 0)
            continue;
        Driver *d = findDriver(app.drivers, t->getDriverId());
        if (!d)
            continue;
        int score;
        do
        {
            std::cout << "Rate driver " << d->getName() << " for trip " << t->getId() << " (1-5): ";
            std::cin >> score;
        } while (score < 1 || score > 5);
        t->setRatingForDriver(score);
        d->addRating(score); // R4
        app.saveAll();
        std::cout << "New driver rating: " << d->getRating() << "\n";
        return;
    }
    std::cout << "No completed trips waiting for a rating.\n";
}

void passengerMode(App &app)
{
    Passenger *p = login(app);
    if (!p)
        return;
    std::cout << "Welcome, " << p->getName() << ". Wallet: Rs " << std::fixed
              << std::setprecision(2) << p->getBalance() << " Rating: " << p->getRating() << "\n";
    while (true)
    {
        p->showMenu();
        int c;
        std::cout << "Select: ";
        std::cin >> c;
        if (c == 1)
            postRequest(app, p);
        else if (c == 2)
            viewOffers(app, p);
        else if (c == 3)
            tripHistory(app, p);
        else if (c == 5)
            rateDriver(app, p);
        else if (c == 0)
            return;
        else if (c == 4)
        {
            double amt;
            std::cout << "Top up amount: ";
            std::cin >> amt;
            if (amt <= 0)
            {
                std::cout << "Invalid amount.\n";
                continue;
            }
            p->topUpWallet(amt);
            savePassengers(app.passengers, "data/passengers.txt");
            std::cout << "Wallet: Rs " << p->getBalance() << "\n";
        }
    }
}
static std::string readNoSpaces()
{ // reads a line and removes spaces
    std::string line, out;
    std::getline(std::cin, line);
    for (size_t i = 0; i < line.size(); i++)
        if (line[i] != ' ')
            out += line[i];
    return out;
}

static bool validPhone(const std::string &s)
{
    if (s.size() < 10 || s.size() > 13)
        return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i]))
            return false;
    return true;
}

static bool validPin(const std::string &s)
{
    if (s.size() != 4)
        return false;
    for (size_t i = 0; i < 4; i++)
        if (!isdigit((unsigned char)s[i]))
            return false;
    return true;
}

static Passenger *registerPassenger(App &app, const std::string &phone)
{
    std::string name, pin;
    std::cout << "Name: ";
    std::getline(std::cin, name);
    if (name.empty() || name.find('|') != std::string::npos)
    {
        std::cout << "Invalid name.\n";
        return nullptr;
    }
    std::cout << "Choose a 4-digit PIN: ";
    pin = readNoSpaces();
    if (!validPin(pin))
    {
        std::cout << "PIN must be exactly 4 digits.\n";
        return nullptr;
    }
    std::string id = app.counters.nextId('P');
    Passenger *p = new Passenger(id, name, phone, pin, 0.0, 0.0, 0);
    app.passengers.add(p);
    savePassengers(app.passengers, "data/passengers.txt"); // save at once
    std::cout << "Registered. Your ID is " << id << ".\n";
    return p;
}

static Passenger *login(App &app)
{
    std::cin.ignore(10000, '\n'); // clear leftover newline from the menu
    std::cout << "Phone: ";
    std::string phone = readNoSpaces();
    if (!validPhone(phone))
    {
        std::cout << "Invalid phone number.\n";
        return nullptr;
    }

    Passenger *found = nullptr;
    for (int i = 0; i < app.passengers.size(); i++)
        if (app.passengers.get(i)->getNumber() == phone)
            found = app.passengers.get(i);

    if (found == nullptr)
    {
        std::cout << "Not in records. Register as a new passenger? (y/n): ";
        std::string ans = readNoSpaces();
        if (ans != "y")
            return nullptr;
        return registerPassenger(app, phone);
    }

    std::cout << "PIN : ";
    std::string pin = readNoSpaces();
    if (found->getPin() != pin)
    {
        std::cout << "Wrong PIN.\n";
        return nullptr;
    }
    return found;
}