// campus_data.cpp -- PROVIDED, do not edit.
#include "campus_data.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

// Splits one CSV line on commas. The data files contain no quoted fields.
static std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ',')) fields.push_back(field);
    if (!line.empty() && line.back() == ',') fields.push_back("");
    return fields;
}

// Returns every data row of a CSV file (the header row is skipped).
static std::vector<std::vector<std::string>> readRows(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open " + path + " (run the program from the lab folder)");
    std::vector<std::vector<std::string>> rows;
    std::string line;
    std::getline(in, line);   // header
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // Windows line endings
        if (!line.empty()) rows.push_back(splitLine(line));
    }
    return rows;
}

CampusData loadCampusData(const std::string& folder) {
    CampusData data;
    std::unordered_map<long long, int> indexOf;   // OpenStreetMap id -> node id

    for (const auto& r : readRows(folder + "/nodes.csv")) {
        long long osm = std::stoll(r[0]);
        indexOf[osm] = static_cast<int>(data.nodes.size());
        data.nodes.push_back({static_cast<int>(data.nodes.size()), std::stod(r[1]), std::stod(r[2])});
    }
    for (const auto& r : readRows(folder + "/edges.csv")) {
        data.edges.push_back({indexOf.at(std::stoll(r[0])), indexOf.at(std::stoll(r[1])),
                              std::stod(r[2]), r[3]});
    }
    for (const auto& r : readRows(folder + "/buildings.csv")) {
        data.buildings.push_back({static_cast<int>(data.buildings.size()), r[0], r[1], {}, r[3] == "1",
                                  std::stod(r[4]), std::stod(r[5])});
    }
    // entrances.csv: building_id,entrance_node. A building's first entrance is the
    // entrance_node from buildings.csv.
    int entranceCount = 0;
    for (const auto& r : readRows(folder + "/entrances.csv")) {
        data.buildings.at(std::stoi(r[0])).entrances.push_back(indexOf.at(std::stoll(r[1])));
        ++entranceCount;
    }
    std::cout << "Loaded " << data.nodes.size() << " nodes, " << data.edges.size() << " walkways, "
              << data.buildings.size() << " buildings, " << entranceCount << " entrances" << std::endl;
    return data;
}

double distanceMeters(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371000.0;                // Earth radius in meters
    const double toRad = 3.14159265358979323846 / 180.0;
    double dLat = (lat2 - lat1) * toRad;
    double dLon = (lon2 - lon1) * toRad;
    double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
               std::cos(lat1 * toRad) * std::cos(lat2 * toRad) * std::sin(dLon / 2) * std::sin(dLon / 2);
    return 2 * R * std::asin(std::sqrt(a));
}
