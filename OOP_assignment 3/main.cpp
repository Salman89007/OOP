#include <iostream>
#include "App.h"
#include "PassengerFlow.h"
#include "DriverFlow.h"

int main() {
    {
        App app;
        app.load();
        while (true) {
            std::cout << "==============================\n"
                      << " R I D E F L O W - Peshawar\n"
                      << "==============================\n"
                      << "1. Passenger Mode\n2. Driver Mode\n3. Exit\nSelect: ";
            int c;
            if (!(std::cin >> c)) break;
            if (c == 1) passengerMode(app);
            else if (c == 2) driverMode(app);
            else if (c == 3) break;
        }
        app.saveAll();
        std::cout << "[SAVE] All files written. Goodbye.\n";
    }
    printLiveCounts();
    return 0;
}