# Spartan Maps

A campus map for San Jose State. Type a building and it autocompletes from my binary search tree. Pick two buildings and it finds the shortest walking route along the campus walkways with my Dijkstra and min-heap. Click anywhere on the map and a heap returns the closest buildings.

![Spartan Maps: Engineering Building to MacQuarrie Hall, 6 min walk, 475 m](docs/screenshot.png)

Try a version that runs in your browser on my site: [hu3yn.github.io](https://hu3yn.github.io/#spartan-maps)

## What I wrote
- `binaryTree.h`, `binarySearchTree.h`: a templated binary tree with deep copy and traversals, and a binary search tree built on it. Insert and remove walk a pointer to a pointer, so there's no separate parent pointer to track.
- `autocomplete.cpp` (`BuildingAutoComplete`): every building name and abbreviation goes into the tree, and a prefix search skips any subtree that can't match. Results come out in alphabetical order, one per building.
- `minHeap.h`: a min-heap stored in a vector, with an O(n) build.
- `graph.h`: a weighted undirected graph as an adjacency list, and `shortestPath`, which runs Dijkstra from every entrance of the start building at once and stops at the first entrance of the destination it finishes. Old heap entries are skipped when they come off the heap.
- `nearestBuildings` in `campus.cpp`: pushes every building into a min-heap by distance and pops the closest k.

The web server (`server.cpp`, using [cpp-httplib](https://github.com/yhirose/cpp-httplib), MIT license), the map page in `web/`, the data loader (`campus_data.*`), the rest of `campus.*` and the CSV reader in `autocomplete.cpp` were provided by the course.

## Numbers
- 6,212 walkway points and 7,945 paths, 129 buildings and 177 entrances
- Engineering Building to MacQuarrie Hall: 475 m, 27 points, found in 0.43 ms
- 174 names and abbreviations in the search tree

## Build and run
```
make
./spartan_maps
```
or `g++ -std=c++17 *.cpp -o spartan_maps -pthread`. On Windows with MinGW, add `-lws2_32`. Then open http://localhost:8080.

## Data
Walkways, buildings and entrances in `data/` come from [OpenStreetMap](https://www.openstreetmap.org/copyright), © OpenStreetMap contributors, available under the Open Database License.
