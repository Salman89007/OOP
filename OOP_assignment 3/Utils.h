#ifndef UTILS_H
#define UTILS_H
#include <string>

// Splits line at '|' into out[]. Returns field count, or maxFields+1 if there are too many.
int splitFields(const std::string& line, std::string out[], int maxFields);

#endif