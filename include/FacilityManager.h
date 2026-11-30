#ifndef FACILITY_MANAGER_H
#define FACILITY_MANAGER_H

#include "Facility.h"
#include "FacilityHashTable.h"
#include "LoadReport.h"
#include "CampusGraph.h"
#include <cstddef>
#include <map>
#include <string>
#include <vector>
#include <set>
#include <utility>
using namespace std;//had #

//shows the results when loading a file 
/*struct LoadReport {
size_t accepted =0;
size_t rejected =0;
size_t capacity =0;
size_t entries =0;
size_t collisons=0;
vector<string> errors;

void print(ostream& out) const;
};*///already made inloadreport.h

class FacilityManager {
public:

    //Includes the names of only valid buildins
    //bool loadingBuildings(const string& path);
    // To replace any previously loaded data.
    LoadReport loadFromFile(const string& path, const CampusGraph& graph);
    //We need to be able to look up the Id by using hash table
    // Should be case-insensitive since IDs are stored upper-case

    const Facility* findByID(const string& id) const;

    // Use of linear search over accepted records
    vector<Facility> searchByName(const string& keyword) const;
    vector<Facility> searchByCategory(const string& category) const;

    // Number of accepted facilities per category
    vector<pair<string, size_t>> categoryCounts() const;

    void displayCategoryReport() const;

    size_t totalFacilities() const;
    const FacilityHashTable& index() const;

    const vector<Facility>& allFacilities() const;

private:
    FacilityHashTable table;
    // accepted records, in file order
    vector<Facility> records; 
    //lowercase names
    set<string> buildingNames;
};

#endif
