#include <sstream>
#include "Utils.h"

int splitFields(const std::string& line, std::string out[], int maxFields) {
    std::stringstream ss(line);
    std::string f;
    int n = 0;
    while (std::getline(ss, f, '|')) {
        if (n == maxFields) return maxFields + 1;
        out[n++] = f;
    }
    if (!line.empty() && line[line.size() - 1] == '|') {   // trailing empty field
        if (n == maxFields) return maxFields + 1;
        out[n++] = "";
    }
    return n;
}