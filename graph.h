#ifndef GRAPH_H
#define GRAPH_H

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "minHeap.h"

class OutOfBoundsException {
    std::string msg;
public:
    OutOfBoundsException(const std::string& message) {
        msg = message;
    }

    std::string getMessage() const {
        return msg;
    }
};

const double INF = std::numeric_limits<double>::infinity();

struct HeapNode {
    int vertex;
    double dist;
public:
    bool operator<(const HeapNode &other) const { return(dist < other.dist); }

};

struct Adjacent {
    int vertex;
    int edge;
};

struct Path {
    bool found = false;
    double length = 0;
    std::vector<int> vertices;
    std::vector<int> edges;
};

template <typename V, typename E>
class Graph {
    std::vector<V> vertices;
    std::vector<E> edges;
    std::vector<std::vector<Adjacent>> adjacency;

public:
    Graph() {
    }

    int numVertices() const {
        return static_cast<int>(vertices.size());
    }

    int numEdges() const {
        return static_cast<int>(edges.size());
    }

    void checkVertex(int u) const {
        if (u < 0 || u >= numVertices()) {
            throw OutOfBoundsException("vertex " + std::to_string(u) + " is not in the graph");
        }
    }

    int addVertex(const V& v) {
        if (v.id != numVertices()) {
            throw OutOfBoundsException("vertex id " + std::to_string(v.id) + " added out of order; expected " +
                                       std::to_string(numVertices()));
        }
        vertices.push_back(v);
        adjacency.push_back(std::vector<Adjacent>());
        return v.id;
    }

    int addEdge(const E& e) {
        checkVertex(e.u);
        checkVertex(e.v);
        if (!(e.weight >= 0)) {
            throw OutOfBoundsException("edge weight must be >= 0");
        }
        int k = numEdges();
        edges.push_back(e);
        adjacency[e.u].push_back({e.v, k});
        if (e.u != e.v) {
            adjacency[e.v].push_back({e.u, k});
        }
        return k;
    }

    const V& vertex(int id) const {
        checkVertex(id);
        return vertices[id];
    }

    const E& edge(int id) const {
        if (id < 0 || id >= numEdges()) {
            throw OutOfBoundsException("edge " + std::to_string(id) + " is not in the graph");
        }
        return edges[id];
    }

    const std::vector<Adjacent>& neighbors(int u) const {
        checkVertex(u);
        return adjacency[u];
    }

    Path shortestPath(const std::vector<int>& sources, const std::vector<int>& targets) const {
        for (int i = 0; i < static_cast<int>(sources.size()); i++) {
            checkVertex(sources[i]);
        }
        for (int i = 0; i < static_cast<int>(targets.size()); i++) {
            checkVertex(targets[i]);
        }

        int n = numVertices();
        std::vector<double> dist(n, INF);
        std::vector<int> previousEdge(n, -1);
        std::vector<bool> done(n, false);
        std::vector<bool> isTarget(n, false);
        for (int i = 0; i < static_cast<int>(targets.size()); i++) {
            isTarget[targets[i]] = true;
        }

        MinHeap<HeapNode> heap;
        for (int i = 0; i < static_cast<int>(sources.size()); i++) {
            dist[sources[i]] = 0;
            heap.push({sources[i], 0});
        }

        while (!heap.isEmpty()) {
            HeapNode node = heap.pop();
            int u = node.vertex;
            if (done[u]) {
                continue;
            }
            done[u] = true;
            if (isTarget[u]) {
                return buildPath(u, dist, previousEdge);
            }
            for (int i = 0; i < static_cast<int>(adjacency[u].size()); i++) {
                const Adjacent& a = adjacency[u][i];
                double newDist = dist[u] + edges[a.edge].weight;
                if (newDist < dist[a.vertex]) {
                    dist[a.vertex] = newDist;
                    previousEdge[a.vertex] = a.edge;
                    heap.push({a.vertex, newDist});
                }
            }
        }
        return Path();
    }

    Path shortestPath(int source, int target) const {
        return shortestPath(std::vector<int>{source}, std::vector<int>{target});
    }

private:
    Path buildPath(int t, const std::vector<double>& dist, const std::vector<int>& previousEdge) const {
        Path p;
        p.found = true;
        p.length = dist[t];
        int v = t;
        p.vertices.push_back(v);
        while (previousEdge[v] != -1) {
            int k = previousEdge[v];
            p.edges.push_back(k);
            if (edges[k].v == v) {
                v = edges[k].u;
            } else {
                v = edges[k].v;
            }
            p.vertices.push_back(v);
        }
        std::reverse(p.vertices.begin(), p.vertices.end());
        std::reverse(p.edges.begin(), p.edges.end());
        return p;
    }
};

#endif
