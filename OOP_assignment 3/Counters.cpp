#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdio>
#include "Counters.h"

int Counters::liveCount = 0;

Counters::Counters(const std::string& path)
    : p(0), d(0), r(1000), o(5000), t(2000), path(path) { liveCount++; }

Counters::~Counters() { liveCount--; }

void Counters::load() {
    std::ifstream file(path.c_str());
    if (!file) return;                       // keep defaults
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string key, value;
        if (!std::getline(ss, key, '|') || !std::getline(ss, value, '|')
            || key.size() != 1) {
            std::cout << "corrupt line: " << line << "\n";
            continue;
        }
        int n;
        try { n = std::stoi(value); }
        catch (...) { std::cout << "corrupt line: " << line << "\n"; continue; }
        switch (key[0]) {
            case 'P': p = n; break;
            case 'D': d = n; break;
            case 'R': r = n; break;
            case 'O': o = n; break;
            case 'T': t = n; break;
            default: std::cout << "corrupt line: " << line << "\n";
        }
    }
}

void Counters::save() const {
    std::ofstream file(path.c_str());
    file << "P|" << p << "\nD|" << d << "\nR|" << r
         << "\nO|" << o << "\nT|" << t << "\n";
}

std::string Counters::nextId(char series) {
    int n = 0;
    int width = 4;
    switch (series) {
        case 'P': n = ++p; width = 3; break;
        case 'D': n = ++d; width = 3; break;
        case 'R': n = ++r; break;
        case 'O': n = ++o; break;
        case 'T': n = ++t; break;
    }
    save();                                  // save immediately (R5, §6.2)
    std::string num = std::to_string(n);
    while ((int)num.size() < width) num = "0" + num;
    return std::string(1, series) + num;
}