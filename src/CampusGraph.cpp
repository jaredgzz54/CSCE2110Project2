#include "CampusGraph.h"
#include <iostream>
#include <queue>
#include <algorithm>
#include <cctype>

using namespace std;

// (Include your existing constructor, normalizeName, addBuilding, addConnection, hasBuilding, displayGraph, displayCountsAndDegrees, and bfsReachability methods here...)

void CampusGraph::bfsShortestPath(const std::string& startName, const std::string& destName) const {
    string normStart = normalizeName(startName);
    string normDest = normalizeName(destName);

    // Find indices
    auto itS = nameToIndex.find(normStart);
    auto itD = nameToIndex.find(normDest);

    if (itS == nameToIndex.end()) {
        cout << "Error: Starting building '" << startName << "' is unknown.\n";
        return;
    }
    if (itD == nameToIndex.end()) {
        cout << "Error: Destination building '" << destName << "' is unknown.\n";
        return;
    }

    size_t sIdx = itS->second;
    size_t dIdx = itD->second;

    if (sIdx == dIdx) {
        cout << "Path: " << buildings[sIdx].name << "\nNumber of connections: 0\n";
        return;
    }

    vector<bool> visited(buildings.size(), false);
    vector<int> parent(buildings.size(), -1);
    queue<size_t> q;

    visited[sIdx] = true;
    q.push(sIdx);

    bool found = false;
    while (!q.empty()) {
        size_t curr = q.front();
        q.pop();

        if (curr == dIdx) {
            found = true;
            break;
        }

        for (const auto& neighborName : buildings[curr].neighbors) {
            size_t nIdx = nameToIndex.at(normalizeName(neighborName));
            if (!visited[nIdx]) {
                visited[nIdx] = true;
                parent[nIdx] = (int)curr;
                q.push(nIdx);
            }
        }
    }

    if (!found) {
        cout << "No route exists between " << buildings[sIdx].name << " and " << buildings[dIdx].name << ".\n";
        return;
    }

    // Reconstruct path
    vector<string> path;
    for (int at = (int)dIdx; at != -1; at = parent[at]) {
        path.push_back(buildings[at].name);
    }
    reverse(path.begin(), path.end());

    cout << "Shortest Path:\n";
    for (const auto& b : path) {
        cout << b << "\n";
    }
    cout << "Number of connections: " << (path.size() - 1) << "\n";
}

void CampusGraph::displayConnectivityReport() const {
    if (buildings.empty()) {
        cout << "No buildings exist. Total buildings: 0, Total connections: 0, Connected components: 0\n";
        return;
    }

    size_t totalConnCount = 0;
    for (const auto& b : buildings) {
        totalConnCount += b.neighbors.size();
    }
    totalConnCount /= 2; // Undirected count

    // Find highest degree
    size_t maxDeg = 0;
    for (const auto& b : buildings) {
        if (b.neighbors.size() > maxDeg) {
            maxDeg = b.neighbors.size();
        }
    }

    cout << "\n=== Graph Connectivity Report ===\n";
    cout << "Total buildings: " << buildings.size() << "\n";
    cout << "Total connections: " << totalConnCount << "\n";
    
    cout << "Highest degree (" << maxDeg << "): ";
    bool first = true;
    for (const auto& b : buildings) {
        if (b.neighbors.size() == maxDeg) {
            if (!first) cout << ", ";
            cout << b.name;
            first = false;
        }
    }
    cout << "\n";

    // Isolated buildings
    cout << "Isolated buildings: ";
    first = true;
    bool hasIsolated = false;
    for (const auto& b : buildings) {
        if (b.neighbors.empty()) {
            if (!first) cout << ", ";
            cout << b.name;
            first = false;
            hasIsolated = true;
        }
    }
    if (!hasIsolated) {
        cout << "None";
    }
    cout << "\n";

    // Connected components using BFS
    vector<bool> globalVisited(buildings.size(), false);
    int components = 0;
    for (size_t i = 0; i < buildings.size(); ++i) {
        if (!globalVisited[i]) {
            components++;
            queue<size_t> compQ;
            compQ.push(i);
            globalVisited[i] = true;
            while (!compQ.empty()) {
                size_t curr = compQ.front();
                compQ.pop();
                for (const auto& nName : buildings[curr].neighbors) {
                    size_t nIdx = nameToIndex.at(normalizeName(nName));
                    if (!globalVisited[nIdx]) {
                        globalVisited[nIdx] = true;
                        compQ.push(nIdx);
                    }
                }
            }
        }
    }
    cout << "Connected components: " << components << "\n";
}
