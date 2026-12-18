#include "campus.h"

#include <iostream>
#include "minHeap.h"

Campus::Campus(const CampusData& d) : data(d) {
    if (!names.buildAutoCompleteTree("data/buildings.csv")) {
        std::cerr << "Autocomplete is off: could not read data/buildings.csv" << std::endl;
    }
    for (int i = 0; i < static_cast<int>(data.nodes.size()); i++) {
        walkways.addVertex(data.nodes[i]);
    }
    for (int i = 0; i < static_cast<int>(data.edges.size()); i++) {
        walkways.addEdge(data.edges[i]);
    }
}

std::vector<int> Campus::autocomplete(const std::string& prefix, int limit) {
    std::vector<int> ids;
    if (prefix.empty()) {
        return ids;
    }
    std::vector<NameEntry> matches;
    names.startingWith(prefix, matches, limit);
    for (int i = 0; i < static_cast<int>(matches.size()); i++) {
        ids.push_back(matches[i].buildingId);
    }
    return ids;
}

struct BuildingDistance {
    double meters;
    int id;

    bool operator<(const BuildingDistance& other) const {
        if (meters < other.meters) {
            return true;
        }
        if (other.meters < meters) {
            return false;
        }
        return id < other.id;
    }
};

std::vector<int> Campus::nearestBuildings(double lat, double lon, int k) {
    std::vector<BuildingDistance> all;
    for (int i = 0; i < static_cast<int>(data.buildings.size()); i++) {
        const Building& b = data.buildings[i];
        all.push_back({distanceMeters(lat, lon, b.lat, b.lon), b.id});
    }
    MinHeap<BuildingDistance> heap(all);

    std::vector<int> ids;
    while (static_cast<int>(ids.size()) < k && !heap.isEmpty()) {
        ids.push_back(heap.pop().id);
    }
    return ids;
}

Route Campus::shortestPath(int fromBuilding, int toBuilding) {
    Path p = walkways.shortestPath(data.buildings[fromBuilding].entrances,
                                   data.buildings[toBuilding].entrances);
    Route route;
    route.found = p.found;
    route.meters = p.length;
    route.nodes = p.vertices;
    return route;
}
