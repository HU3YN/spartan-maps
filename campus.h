// campus.h -- the functions the map calls are declared here.
// Do not change the public section; the server calls these functions.
// Add whatever you need (your heap, adjacency list...) to the private section.
#ifndef CAMPUS_H
#define CAMPUS_H

#include <string>
#include <vector>
#include "campus_data.h"
#include "autocomplete.h"     // BuildingAutoComplete (binary search tree)
#include "graph.h"            // Graph and Dijkstra

struct Route {
    bool found = false;        // false if there is no path
    double meters = 0;         // total walking distance
    std::vector<int> nodes;    // node ids from the start entrance to the end entrance, inclusive
};

class Campus {
public:
    // Called once at startup with the loaded data. Build your data structures here.
    explicit Campus(const CampusData& data);

    // Buildings whose name or abbreviation starts with 'prefix', ignoring case,
    // in alphabetical order of the key that matched. At most 'limit' building ids,
    // each building once. Uses your BuildingAutoComplete::startingWith.
    std::vector<int> autocomplete(const std::string& prefix, int limit);

    // The k buildings closest to (lat, lon) in straight-line distance,
    // closest first. Returns building ids.
    std::vector<int> nearestBuildings(double lat, double lon, int k);

    // Shortest walking route between two buildings,
    // entering and leaving by whichever entrances make it shortest.
    Route shortestPath(int fromBuilding, int toBuilding);

private:
    const CampusData& data;
    BuildingAutoComplete names;
    Graph<Node, Edge> walkways;   // one vertex per node in data.nodes, one edge per walkway
};

#endif // CAMPUS_H
