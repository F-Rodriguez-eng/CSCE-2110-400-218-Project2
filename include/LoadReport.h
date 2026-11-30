#ifndef LOAD_REPORT_H
#define LOAD_REPORT_H
#include <cstddef>
#include <string>
#include <vector>
using namespace std;

struct LoadReport {
    size_t accepted = 0;
    size_t rejected = 0;
    size_t capacity = 0;
    size_t entries = 0;
    size_t collisions = 0;
    vector<string> errors;
};

#endif