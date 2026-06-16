#include "assettrack.h"
#include <iostream>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <limits>
#include <algorithm>

// ------------------------------------------------------------
// SwapNetwork (undirected weighted graph, adjacency list)
// ------------------------------------------------------------
void SwapNetwork::addInstitution(const std::string& name) {
    if (adjList.find(name) == adjList.end()) {
        adjList[name] = std::list<std::pair<std::string, double>>();
    }
}

void SwapNetwork::addSwapAgreement(const std::string& instA, const std::string& instB, double riskWeight) {
    addInstitution(instA);
    addInstitution(instB);
    // undirected: connection works both ways
    adjList[instA].push_back({instB, riskWeight});
    adjList[instB].push_back({instA, riskWeight});
}

void SwapNetwork::printNetwork() const {
    for (const auto& pair : adjList) {
        std::cout << "  " << pair.first << " ->";
        for (const auto& edge : pair.second) {
            std::cout << " [" << edge.first << ", risk=" << edge.second << "]";
        }
        std::cout << "\n";
    }
}

const std::unordered_map<std::string, std::list<std::pair<std::string, double>>>& SwapNetwork::getAdjList() const {
    return adjList;
}

// ------------------------------------------------------------
// SettlementPath - Dijkstra's algorithm
// ------------------------------------------------------------
std::pair<std::vector<std::string>, double> SettlementPath::findLowestRiskPath(
    const SwapNetwork& network,
    const std::string& source,
    const std::string& destination) {

    const auto& graph = network.getAdjList();

    if (graph.find(source) == graph.end() || graph.find(destination) == graph.end()) {
        return {{}, -1.0}; // either node doesn't exist
    }

    // dist[node] = best known risk score so far
    std::unordered_map<std::string, double> dist;
    std::unordered_map<std::string, std::string> prev; // for path reconstruction

    for (const auto& pair : graph) {
        dist[pair.first] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0.0;

    // min-heap of (distance, node)
    using PQItem = std::pair<double, std::string>;
    std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;
    pq.push({0.0, source});

    std::unordered_set<std::string> visited;

    while (!pq.empty()) {
        auto top = pq.top();
        pq.pop();
        std::string u = top.second;

        if (visited.count(u)) continue;
        visited.insert(u);

        if (u == destination) break; // reached target, can stop early

        for (const auto& edge : graph.at(u)) {
            const std::string& v = edge.first;
            double weight = edge.second;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == std::numeric_limits<double>::infinity()) {
        return {{}, -1.0}; // no path found
    }

    // reconstruct path by walking backwards through prev[]
    std::vector<std::string> path;
    std::string cur = destination;
    path.push_back(cur);
    while (prev.find(cur) != prev.end()) {
        cur = prev[cur];
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());

    return {path, dist[destination]};
}
