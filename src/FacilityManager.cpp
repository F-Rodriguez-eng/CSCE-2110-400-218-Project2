#include "FacilityManager.h"
#include "FileUtils.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
using namespace std;//had #


namespace {
//buildings.txt
//const size_t BUILDING_NAME_FIELD =0;

//Records a problem of one line
void addError(LoadReport& report, size_t lineNo, const string& message) {
    ostringstream oss;
    oss << "Line " << lineNo << ": " << message;
    report.errors.push_back(oss.str());
    ++report.rejected;
}
bool isValidFacilityID(const string& id) {
    if (id.size() !=4 || id[0] !='F') return false;
    for (size_t i =1; i < id.size(); ++i)
        if (id[i] < '0' || id[i] > '9') return false;
    return true;
}
}  
//Fills the list and the hash table
LoadReport FacilityManager::loadFromFile(const string& path, const CampusGraph& graph) {
    //we need an empty table and listy
    FacilityHashTable newTable;
    vector<Facility> newRecords;
    
    table = move(newTable);
    records.swap(newRecords);

    LoadReport report;
    ifstream in(path.c_str());
    if (!in) {
        //if the file is not opened hence nothing to read
        report.errors.push_back("Cannot open file: " + path);
        return report;
    }
    /*if (buildingNames.empty()) {
        report.errors.push_back("Building list is not loaded,cannot be checked.");
            return report;
            }*/
    
    //To read the file line to line
    string raw;
    size_t lineNo = 0;
    while (getline(in, raw)) {
        ++lineNo;
        //Removes spaces from the beginning and the end of the line
        string line = FileUtils::trim(raw);

        //skip blank and comment lines
        if (line.empty() || line[0] == '#') {
            continue;
        }
        //split a line with four part
        if (count(line.begin(), line.end(), '|') != 3) {
            addError(report, lineNo, "expected 4 fields (ID|Name|Building|Category)");
            continue;
        }
        vector<string> fields = FileUtils::split(line, '|');

        //Remove extra spaces
        for (string& field : fields) {
            field = FileUtils::trim(field);
            /*addError(report, lineNo, "empty field");
            continue;*/
        }
        //ids compared and stored
        string id = FileUtils::toUpper(fields[0]);
        if (fields[0].empty() || fields[1].empty() ||
            fields[2].empty() || fields[3].empty()) {
            addError(report, lineNo, "empty field");
            continue;
        }
        if (!isValidFacilityID(id)) {
            addError(report, lineNo, "invalid facility ID ' " + fields[0] + " ' (expected F followed by the three digits");
            continue;
        }

        string building = graph.canonicalBuildingName(fields[2]);
        if (building.empty()){
            addError(report, lineNo, "unknown building '" + fields[2]+"'");
            continue;
        }
        
        Facility facility(id, fields[1], fields[3], building);

        //Adding to the hash table
        if (!table.insert(facility)) {
            //If its fails, the id already exists

            addError(report, lineNo, "duplicate facility ID " + facility.getID());
            continue;
        }
        records.push_back(facility);
        ++report.accepted;
    }

    //hash diagnostic
    report.capacity = table.bucketCount();
    report.entries = table.size();
    report.collisions = table.collisionCount();
    return report;
}
//finding the facility ID using hash table
const Facility* FacilityManager::findByID(const string& id) const {
    return table.find(FileUtils::toUpper(FileUtils::trim(id)));
}
//finding the facilities by name
vector<Facility> FacilityManager::searchByName(const string& name) const {
    vector<Facility> results;

    //makes the keyword lower case
    string target = FileUtils::toLower(FileUtils::trim(name));
    if(target.empty()){
        return results;
    }

    //checks every name
    for (const Facility& f : records) {
        if (FileUtils::toLower(FileUtils::trim(f.getName())) == target) {
            results.push_back(f);
        }
    }
    return results;
}

vector<Facility> FacilityManager::searchByCategory(const string& category) const {
    vector<Facility> results;
    string key = FileUtils::toLower(FileUtils::trim(category));
    if (key.empty()) {
        return results;
    }
    for (const Facility& f : records) {
        if (FileUtils::toLower(FileUtils::trim(f.getCategory())) == key) {
            results.push_back(f);
        }
    }
    return results;
}

vector<pair<string, size_t>> FacilityManager::categoryCounts() const {
    vector<pair<string, size_t>> counts;
    for (const Facility& f : records) {
        //++counts[f.getCategory()];
        bool found = false;
        for (size_t i = 0; i < counts.size(); ++i){
            if(FileUtils::toLower(counts[i].first) == FileUtils::toLower(f.getCategory())){
                ++counts[i].second;
                found = true;
                break;
            }
        }
        if (!found){
            counts.push_back(make_pair(f.getCategory(), static_cast<size_t>(1)));
        }
    }
    return counts;
}

void FacilityManager::displayCategoryReport() const {
    cout << "\n=== CATEGORY REPORT ===\n";
    if (records.empty()) {
        cout << "No facilities available.\nTotal: 0\n";
        return;
    }

    vector<pair<string, size_t>> counts = categoryCounts();

    size_t widtch = 8;
    for (size_t i = 0; i < counts.size(); ++i){
        width = max(width, counts[i].first.size());
    }
    width += 2;

    cout << left << setw(static_cast<int>(width)) << "Category"
              << setw(8) << "Count" << "Share\n";
    cout << string(width + 16, '-') << "\n";

    for (size_t i = 0; i < counts.size(); ++i) {
        double share = 100.0 * static_cast<double>(counts[i].second) /
                       static_cast<double>(records.size());
        cout << left << setw(static_cast<int>(width)) << counts[i].first
                  << setw(8) << counts[i].second
                  << fixed << setprecision(1) << share << "%\n";
    }
    cout << string(width + 16, '-') << "\n";
    cout << left << setw(static_cast<int>(width)) << "Total" << setw(8) << records.size() << "\n";
}

size_t FacilityManager::totalFacilities() const { return records.size(); }

const vector<Facility>& FacilityManager::allFacilities() const {
    return records;
}

const FacilityHashTable& FacilityManager::index() const { return table; }
