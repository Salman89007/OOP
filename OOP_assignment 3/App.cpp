#include <iostream>
#include <fstream>
#include "App.h"
#include "Loaders.h"
#include "Utils.h"

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

int App::liveCount = 0;

static const char* DATA_FILES[8] = {
    "data/zones.txt", "data/distances.txt", "data/counters.txt",
    "data/passengers.txt", "data/drivers.txt", "data/requests.txt",
    "data/offers.txt", "data/trips.txt"
};

// Creates data/ if missing, and any missing file as empty (R14).
// Append mode creates a file if absent and never erases an existing one.
static void ensureFiles() {
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif
    for (int i = 0; i < 8; i++) {
        std::ofstream f(DATA_FILES[i], std::ios::app);
    }
}

static int loadZones(Collection<Zone>& zones, const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) { std::cout << "cannot open " << path << "\n"; return 0; }

    int loaded = 0;
    std::string line, f[2];
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (splitFields(line, f, 2) != 2) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        zones.add(new Zone(f[0], f[1]));
        loaded++;
    }
    return loaded;
}

App::App() : counters("data/counters.txt") { liveCount++; }
App::~App() { liveCount--; }

void App::load() {
    ensureFiles();
    int z = loadZones(zones, "data/zones.txt");
    int d = loadDistances(distances, "data/distances.txt");
    counters.load();
    int p = loadPassengers(passengers, "data/passengers.txt");
    int dr = loadDrivers(drivers, "data/drivers.txt");
    int r = loadRequests(requests, passengers, "data/requests.txt");
    int o = loadOffers(requests, drivers, "data/offers.txt");
    int t = loadTrips(trips, "data/trips.txt");

    std::cout << "[BOOT] zones " << z << " | distances " << d << " | drivers " << dr
              << " | passengers " << p << " | requests " << r << " | offers " << o
              << " | trips " << t << "\n";
}

void App::saveAll() const {
    savePassengers(passengers, "data/passengers.txt");
    saveDrivers(drivers, "data/drivers.txt");
    saveRequests(requests, "data/requests.txt");
    saveOffers(requests, "data/offers.txt");
    saveTrips(trips, "data/trips.txt");
}

void printLiveCounts() {
    int total = Passenger::liveCount + Driver::liveCount + Vehicle::liveCount
              + Request::liveCount + Offer::liveCount + Trip::liveCount
              + Zone::liveCount + Distance::liveCount + Counters::liveCount
              + App::liveCount;
    std::cout << "--- OBJECT COUNT ON EXIT ---\n"
              << "Passenger " << Passenger::liveCount
              << " | Driver " << Driver::liveCount
              << " | Vehicle " << Vehicle::liveCount
              << " | Request " << Request::liveCount
              << " | Offer " << Offer::liveCount
              << " | Trip " << Trip::liveCount
              << " | Zone " << Zone::liveCount
              << " | Distance " << Distance::liveCount
              << " | Counters " << Counters::liveCount
              << " | App " << App::liveCount << "\n"
              << "TOTAL LIVE: " << total << (total == 0 ? " [OK]" : " [LEAK DETECTED]") << "\n";
}