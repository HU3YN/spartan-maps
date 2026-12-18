// server.cpp -- PROVIDED, do not edit.
// Runs a small web server at http://localhost:8080 that serves the map page and
// answers its requests by calling the functions in campus.cpp.
//
//   GET /api/autocomplete?q=cl&limit=8        -> Campus::autocomplete (binary search tree)
//   GET /api/nearest?lat=..&lon=..&k=5         -> Campus::nearestBuildings
//   GET /api/route?from=12&to=40               -> Campus::shortestPath
//   GET /api/buildings, GET /api/graph         -> map data (no student code)
#include <chrono>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "httplib.h"
#include "campus_data.h"
#include "campus.h"

// ---------------------------------------------------------------- JSON helpers
static std::string quote(const std::string& s) {
    std::string out = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') { out += '\\'; out += c; }
        else if (c == '\n') out += "\\n";
        else out += c;
    }
    return out + "\"";
}

static std::string number(double x, int decimals = 7) {
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.*f", decimals, x);
    return buf;
}

static std::string pointsJson(const CampusData& data, const std::vector<int>& nodes) {
    std::string out = "[";
    bool first = true;
    for (int n : nodes) {
        if (n < 0 || n >= static_cast<int>(data.nodes.size())) continue;
        out += (first ? "[" : ",[") + number(data.nodes[n].lat) + "," + number(data.nodes[n].lon) + "]";
        first = false;
    }
    return out + "]";
}

static std::string buildingJson(const CampusData& data, int i) {
    const Building& b = data.buildings[i];
    return "{\"id\":" + std::to_string(i) + ",\"name\":" + quote(b.name) + ",\"abbr\":" + quote(b.abbreviation) +
           ",\"lat\":" + number(b.lat) + ",\"lon\":" + number(b.lon) +
           ",\"onCampus\":" + (b.onCampus ? "true" : "false") +
           ",\"entrances\":" + pointsJson(data, b.entrances) + "}";
}

// Turns a list of building indexes from student code into JSON, skipping bad indexes.
static std::string buildingListJson(const CampusData& data, const std::vector<int>& ids,
                                    double fromLat = 0, double fromLon = 0, bool withDistance = false) {
    std::string out = "[";
    bool first = true;
    for (int i : ids) {
        if (i < 0 || i >= static_cast<int>(data.buildings.size())) continue;
        std::string item = buildingJson(data, i);
        if (withDistance) {
            double d = distanceMeters(fromLat, fromLon, data.buildings[i].lat, data.buildings[i].lon);
            item.insert(item.size() - 1, ",\"meters\":" + number(d, 1));
        }
        out += (first ? "" : ",") + item;
        first = false;
    }
    return out + "]";
}

static double elapsedMs(std::chrono::steady_clock::time_point start) {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
}

static int intParam(const httplib::Request& req, const char* name, int fallback) {
    if (!req.has_param(name)) return fallback;
    try { return std::stoi(req.get_param_value(name)); } catch (...) { return fallback; }
}

static double doubleParam(const httplib::Request& req, const char* name) {
    try { return std::stod(req.get_param_value(name)); } catch (...) { return 0; }
}

// ---------------------------------------------------------------- server
int main() {
    CampusData data;
    try {
        data = loadCampusData("data");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    Campus campus(data);

    httplib::Server server;
    // One request at a time, so student code never runs on two threads at once.
    server.new_task_queue = [] { return new httplib::ThreadPool(1); };
    server.set_mount_point("/", "web");

    server.Get("/api/buildings", [&](const httplib::Request&, httplib::Response& res) {
        std::vector<int> all;
        for (int i = 0; i < static_cast<int>(data.buildings.size()); ++i) all.push_back(i);
        res.set_content(buildingListJson(data, all), "application/json");
    });

    server.Get("/api/graph", [&](const httplib::Request&, httplib::Response& res) {
        std::string out = "{\"nodes\":[";
        for (size_t i = 0; i < data.nodes.size(); ++i)
            out += (i ? ",[" : "[") + number(data.nodes[i].lat) + "," + number(data.nodes[i].lon) + "]";
        out += "],\"edges\":[";
        for (size_t i = 0; i < data.edges.size(); ++i)
            out += (i ? ",[" : "[") + std::to_string(data.edges[i].u) + "," + std::to_string(data.edges[i].v) +
                   "," + quote(data.edges[i].tag) + "]";
        res.set_content(out + "]}", "application/json");
    });

    server.Get("/api/autocomplete", [&](const httplib::Request& req, httplib::Response& res) {
        auto start = std::chrono::steady_clock::now();
        std::vector<int> ids = campus.autocomplete(req.get_param_value("q"), intParam(req, "limit", 8));
        double ms = elapsedMs(start);
        res.set_content("{\"ms\":" + number(ms, 3) + ",\"results\":" + buildingListJson(data, ids) + "}",
                        "application/json");
    });

    server.Get("/api/nearest", [&](const httplib::Request& req, httplib::Response& res) {
        double lat = doubleParam(req, "lat"), lon = doubleParam(req, "lon");
        auto start = std::chrono::steady_clock::now();
        std::vector<int> ids = campus.nearestBuildings(lat, lon, intParam(req, "k", 5));
        double ms = elapsedMs(start);
        res.set_content("{\"ms\":" + number(ms, 3) + ",\"results\":" + buildingListJson(data, ids, lat, lon, true) + "}",
                        "application/json");
    });

    server.Get("/api/route", [&](const httplib::Request& req, httplib::Response& res) {
        int from = intParam(req, "from", -1), to = intParam(req, "to", -1);
        int count = static_cast<int>(data.buildings.size());
        if (from < 0 || from >= count || to < 0 || to >= count) {
            res.status = 400;
            res.set_content("{\"error\":\"unknown building\"}", "application/json");
            return;
        }
        auto start = std::chrono::steady_clock::now();
        Route route = campus.shortestPath(from, to);
        double ms = elapsedMs(start);
        std::string path = pointsJson(data, route.nodes);
        res.set_content("{\"ms\":" + number(ms, 3) + ",\"found\":" + (route.found ? "true" : "false") +
                        ",\"meters\":" + number(route.meters, 1) + ",\"path\":" + path + "}",
                        "application/json");
    });

    // If student code throws, report it instead of failing silently.
    server.set_exception_handler([](const httplib::Request&, httplib::Response& res, std::exception_ptr ep) {
        std::string what = "unknown error";
        try { std::rethrow_exception(ep); } catch (const std::exception& e) { what = e.what(); } catch (...) {}
        std::cerr << "Exception in your code: " << what << std::endl;
        res.status = 500;
        res.set_content("{\"error\":" + quote(what) + "}", "application/json");
    });

    std::cout << "Spartan Maps running: open http://localhost:8080 in your browser (Ctrl+C to stop)" << std::endl;
    if (!server.listen("localhost", 8080)) {
        std::cerr << "Could not start on port 8080. Is another copy already running?" << std::endl;
        return 1;
    }
}
