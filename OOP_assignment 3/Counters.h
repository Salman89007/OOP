#ifndef COUNTERS_H
#define COUNTERS_H

#include <string>

class Counters {
private:
    int p, d, r, o, t;
    std::string path;
    void save() const;

public:
    static int liveCount;
    Counters(const std::string& path);
    ~Counters();

    void load();
    std::string nextId(char series);   // 'P','D','R','O','T'
};

#endif