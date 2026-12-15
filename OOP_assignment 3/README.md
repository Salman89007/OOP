<div align="center">
  <h1>🚗 RideFlow</h1>
  <p><strong>A console-based ride-hailing simulation for Peshawar</strong></p>
  <p>
    <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
    <img src="https://img.shields.io/badge/Standard-C%2B%2B11-6C5CE7?style=for-the-badge" alt="C++11">
    <img src="https://img.shields.io/badge/Interface-Console-2D8A66?style=for-the-badge" alt="Console application">
  </p>
</div>

---

## Overview

RideFlow is a small ride-hailing system built around two roles: **passengers** and **drivers**. Passengers create ride requests and review incoming offers. Drivers browse requests matching their vehicle category and can accept, counter, or decline them.

The project brings several OOP concepts together in a multi-file C++ application, with data saved between runs using text files.

## Features

| Area | What it does |
|---|---|
| **Passenger mode** | Register, log in, top up a wallet, request rides, review offers, view trip history, and rate drivers. |
| **Driver mode** | Register with a vehicle category, log in, browse matching requests, submit offers, manage active trips, view earnings, and rate passengers. |
| **Vehicle categories** | Bike, rickshaw, economy car, and AC car. Each vehicle type provides fare calculation behaviour. |
| **Fare negotiation** | Passengers submit an initial fare; drivers can accept it or make a counter-offer. |
| **Fare validation** | A custom exception rejects offers outside the configured fare band. |
| **Trip management** | Accepted offers become trips, with trip status and ratings saved to disk. |
| **Wallet & commission** | Wallet balances are maintained for users, with a 7% commission deducted from the driver's wallet when an offer is accepted. |
| **Persistence** | Passenger, driver, request, offer, trip, zone, distance, and counter data are stored in the data/ directory. |

## OOP concepts demonstrated

- **Abstraction:** User and Vehicle define interfaces for their derived types.
- **Inheritance:** Passenger and Driver extend User; concrete vehicle types extend Vehicle.
- **Runtime polymorphism:** vehicle fare calculation and role-specific menus use virtual functions.
- **Composition:** a Request owns its collection of Offer objects.
- **Templates:** Collection<T> provides a reusable container for application objects.
- **Dynamic memory management:** collections manage owned objects, and Driver owns its vehicle.
- **Exception handling:** FareOutOfBandException handles invalid fare offers.
- **File handling:** loader and saver functions persist application data.

## Project structure

| File / group | Responsibility |
|---|---|
| main.cpp | Application entry point and main menu. |
| App.h / App.cpp | Owns application collections and coordinates loading and saving. |
| User.h / User.cpp | Shared user data, wallet access, and rating logic. |
| Passenger.* / PassengerFlow.* | Passenger role and passenger workflows. |
| Driver.* / DriverFlow.* | Driver role and driver workflows. |
| Vehicle.*, vehicle.cpp, vehicle headers | Vehicle abstraction, concrete vehicle types, and factory function. |
| Collection.h | Templated owning collection. |
| Request.*, Offer.*, Trip.* | Core ride-request, offer, and trip models. |
| Wallet.* | Wallet balance and transactions. |
| Loaders.* / Utils.* | Text-file persistence and field parsing. |
| Counters.* | Generates persistent IDs. |
| FareOutOfBandException.* | Fare validation exception. |
| Zone.* / Distance.* | Zone and route-distance data. |
| data/ | Text files used to load and save application data. |

## Build

Open a terminal in this directory and compile the project:

<pre>g++ -std=c++11 main.cpp DriverFlow.cpp PassengerFlow.cpp App.cpp Loaders.cpp Utils.cpp Zone.cpp Distance.cpp Counters.cpp Request.cpp Offer.cpp Trip.cpp FareOutOfBandException.cpp Passenger.cpp Driver.cpp User.cpp Wallet.cpp vehicle.cpp -o rideflow</pre>

Run the executable:

<pre>./rideflow</pre>

On Windows, run:

<pre>rideflow.exe</pre>

**Important:** Run the executable from this project directory so the relative data/ paths resolve correctly. Keep the data/ folder if you want to retain the included sample records.

## Data files

The data/ directory contains the text files used by the application:

- zones.txt and distances.txt define the available locations and route distances.
- passengers.txt and drivers.txt store account details and wallet/rating data.
- requests.txt, offers.txt, and trips.txt store ride activity.
- counters.txt stores the next ID values.

## Notes

This is an educational console project, not a production ride-hailing service. It is intended to demonstrate C++ OOP design, object ownership, persistence, and application flow.
