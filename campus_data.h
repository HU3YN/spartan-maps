// campus_data.h -- PROVIDED, do not edit.
// Loads the SJSU walking network, buildings and building entrances from the CSV files in data/.
#ifndef CAMPUS_DATA_H
#define CAMPUS_DATA_H

#include <string>
#include <vector>

// A point on a walkway (an intersection, a bend, a building entrance...).
struct Node {
    int id;               // 0 .. nodes.size()-1; nodes[i].id == i
    double lat;
    double lon;
};

// A walkway segment between two nodes. Walkways are two-way.
// u and v are node ids.
struct Edge {
    int u;
    int v;
    double weight;        // length in meters
    std::string tag;      // "outdoor", "stairs" or "indoor"
};

struct Building {
    int id;                       // 0 .. buildings.size()-1; buildings[i].id == i
    std::string name;             // e.g. "Duncan Hall"
    std::string abbreviation;     // e.g. "DH"; may be empty
    std::vector<int> entrances;   // node ids; always at least one
    bool onCampus;
    double lat;                   // center of the building
    double lon;
};

// Building i is row i of buildings.csv (0 = first row after the header), so a building's
// id is the same number as NameEntry::buildingId in the autocomplete.
struct CampusData {
    std::vector<Node> nodes;          // nodes[i].id == i
    std::vector<Edge> edges;
    std::vector<Building> buildings;  // buildings[i].id == i
};

// Reads nodes.csv, edges.csv, buildings.csv and entrances.csv from the given folder.
// The files identify nodes by their OpenStreetMap ids (large, with gaps); the loader
// renumbers them 0..nodes.size()-1 in file order, so node ids can be used as vector indexes.
CampusData loadCampusData(const std::string& folder);

// Straight-line distance in meters between two points on the Earth (haversine formula).
double distanceMeters(double lat1, double lon1, double lat2, double lon2);

#endif // CAMPUS_DATA_H
