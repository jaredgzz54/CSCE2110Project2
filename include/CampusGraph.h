#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <string>
#include <vector>

using namespace std;

// Campus Graph Class
class CampusGraph {
private:

    // Struct Base For Each Building (vertex)
    struct Building {
        string name;            // Spelling from buildings.txt
        vector<int> neighbors;  // Indexes of neighbor buildings, in the order connections were added
    };

    vector<Building> buildings; // Buildings in buildings.txt order
    int connectionCount;        // Each undirected connection counted once

    int findIndex(const string& name) const;
    void runBFS(int start, vector<int>& visitOrder, vector<int>& distance, vector<int>& parent) const;

public:
    // Creator
    CampusGraph();

    // Building and connection functions (used by the loader)
    bool addBuilding(const string& name);
    bool hasBuilding(const string& name) const;
    string getBuildingName(const string& name) const;
    bool hasConnection(const string& nameA, const string& nameB) const;
    bool addConnection(const string& nameA, const string& nameB);

    // Counts
    int getBuildingCount() const;
    int getConnectionCount() const;

    // Menu functions
    void displayGraph() const;
    void displayCountsAndDegrees() const;
    void bfsReachability(const string& startName) const;
    void shortestPath(const string& startName, const string& destName) const;
    void displayConnectivityReport() const;
};

#endif
