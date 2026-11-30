#include "CampusGraph.h"
#include "Colors.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <queue>

using namespace std;

CampusGraph::CampusGraph() : connectionCount(0) {}

// Cuts off unneccesary spaces from names and lowercases them so we can compare names ignoring capitalization
// Static so it only lives in this file and can't clash with helpers in other files
static string normalizeName(const string& str) {
    // Cuts off beginning and ending spaces
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    string result = str.substr(first, (last - first + 1));

    // Lowercases the string (spaces inside the name are kept)
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

// Finds where a building is stored. Returns -1 if it isn't in the graph
int CampusGraph::findIndex(const string& name) const {
    string target = normalizeName(name);
    if (target.empty()) return -1;

    for (size_t i = 0; i < buildings.size(); i++) {
        if (normalizeName(buildings[i].name) == target) return (int)i;
    }
    return -1;
}

// Adds a building (vertex). Rejects empty names and duplicates (ignoring capitalization)
bool CampusGraph::addBuilding(const string& name) {
    string trimmed = name;
    size_t first = trimmed.find_first_not_of(" \t\r\n");
    if (first == string::npos) return false;
    size_t last = trimmed.find_last_not_of(" \t\r\n");
    trimmed = trimmed.substr(first, (last - first + 1));

    if (findIndex(trimmed) != -1) return false; // Duplicate check

    Building newBuilding;
    newBuilding.name = trimmed;
    buildings.push_back(newBuilding);
    return true;
}

// Checks if a building is in the graph
bool CampusGraph::hasBuilding(const string& name) const {
    return findIndex(name) != -1;
}

// Gives back the spelling from buildings.txt (so facilities and the graph show the same spelling)
string CampusGraph::getBuildingName(const string& name) const {
    int index = findIndex(name);
    if (index == -1) return "";
    return buildings[index].name;
}

// Checks if two buildings are already connected. Works both ways since the graph is undirected (A|B is the same as B|A)
bool CampusGraph::hasConnection(const string& nameA, const string& nameB) const {
    int a = findIndex(nameA);
    int b = findIndex(nameB);
    if (a == -1 || b == -1) return false;

    for (int neighbor : buildings[a].neighbors) {
        if (neighbor == b) return true;
    }
    return false;
}

// Adds an undirected connection. Updates BOTH buildings but only counts it once
bool CampusGraph::addConnection(const string& nameA, const string& nameB) {
    int a = findIndex(nameA);
    int b = findIndex(nameB);
    if (a == -1 || b == -1) return false;     // Unknown building
    if (a == b) return false;                 // Self-connection
    if (hasConnection(nameA, nameB)) return false; // Duplicate or reversed duplicate

    // Pushes to the back so neighbors stay in insertion order (never sorted, that would change BFS order)
    buildings[a].neighbors.push_back(b);
    buildings[b].neighbors.push_back(a);
    connectionCount++;
    return true;
}

// Total buildings
int CampusGraph::getBuildingCount() const { return (int)buildings.size(); }

// Total connections (each one counted once)
int CampusGraph::getConnectionCount() const { return connectionCount; }

// Displays every building and its neighbors in insertion order
void CampusGraph::displayGraph() const {
    if (buildings.empty()) {
        cout << ANSI_YELLOW << "No buildings loaded." << ANSI_RESET << endl;
        return;
    }

    for (const Building& building : buildings) {
        cout << ANSI_CYAN << building.name << ANSI_RESET << " -> ";
        if (building.neighbors.empty()) {
            cout << "(no connections)";
        }
        else {
            for (size_t i = 0; i < building.neighbors.size(); i++) {
                if (i > 0) cout << ", ";
                cout << buildings[building.neighbors[i]].name;
            }
        }
        cout << endl;
    }
}

// Displays total buildings, total connections, and the degree (number of neighbors) of every building
void CampusGraph::displayCountsAndDegrees() const {
    if (buildings.empty()) {
        cout << ANSI_YELLOW << "No buildings loaded." << ANSI_RESET << endl;
    }

    cout << ANSI_CYAN << "Total buildings: " << ANSI_RESET << getBuildingCount() << endl;
    cout << ANSI_CYAN << "Total connections: " << ANSI_RESET << getConnectionCount() << endl;

    for (const Building& building : buildings) {
        cout << "  " << building.name << ANSI_BLUE << " | " << ANSI_RESET
             << "degree " << building.neighbors.size() << endl;
    }
}

// Shared BFS used by reachability, shortest path, and the connectivity report (same graph for everything)
// Uses a queue and marks a building visited when it is ADDED to the queue
// distance[i] = -1 means not reached. parent[i] is the building we came from (for rebuilding paths)
void CampusGraph::runBFS(int start, vector<int>& visitOrder, vector<int>& distance, vector<int>& parent) const {
    visitOrder.clear();
    distance.assign(buildings.size(), -1);
    parent.assign(buildings.size(), -1);

    queue<int> bfsQueue;
    distance[start] = 0; // Start is visited as soon as it goes in the queue
    bfsQueue.push(start);

    while (!bfsQueue.empty()) {
        int curr = bfsQueue.front();
        bfsQueue.pop();
        visitOrder.push_back(curr);

        // Checks neighbors in insertion order
        for (int neighbor : buildings[curr].neighbors) {
            if (distance[neighbor] == -1) {
                distance[neighbor] = distance[curr] + 1;
                parent[neighbor] = curr;
                bfsQueue.push(neighbor);
            }
        }
    }
}

// Displays every building reachable from the start, in BFS visit order, with distance in connections
void CampusGraph::bfsReachability(const string& startName) const {
    int start = findIndex(startName);
    if (start == -1) {
        cout << ANSI_RED << "Error: unknown building \"" << startName << "\"." << ANSI_RESET << endl;
        return;
    }

    vector<int> visitOrder, distance, parent;
    runBFS(start, visitOrder, distance, parent);

    cout << ANSI_CYAN << "From " << buildings[start].name << ":" << ANSI_RESET << endl;
    for (int index : visitOrder) {
        cout << "  " << buildings[index].name << " (distance " << distance[index] << ")" << endl;
    }
    cout << ANSI_GREEN << "Reachable: " << visitOrder.size() << " of " << buildings.size()
         << " buildings" << ANSI_RESET << endl;
}

// Finds a path with the fewest connections using BFS with parent tracking
// Ties are decided by neighbor insertion order (whoever reaches the destination first wins)
void CampusGraph::shortestPath(const string& startName, const string& destName) const {
    int start = findIndex(startName);
    int dest = findIndex(destName);

    // Identifies which building is unknown (could be both)
    if (start == -1) {
        cout << ANSI_RED << "Error: unknown start building \"" << startName << "\"." << ANSI_RESET << endl;
    }
    if (dest == -1) {
        cout << ANSI_RED << "Error: unknown destination building \"" << destName << "\"." << ANSI_RESET << endl;
    }
    if (start == -1 || dest == -1) return;

    vector<int> visitOrder, distance, parent;
    runBFS(start, visitOrder, distance, parent);

    if (distance[dest] == -1) {
        cout << ANSI_YELLOW << "No path exists from " << buildings[start].name << " to "
             << buildings[dest].name << "." << ANSI_RESET << endl;
        return;
    }

    // Rebuilds the path by walking back from the destination, then flips it
    vector<int> path;
    for (int at = dest; at != -1; at = parent[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());

    cout << ANSI_CYAN << buildings[start].name << " to " << buildings[dest].name << ":" << ANSI_RESET << endl;
    for (int index : path) {
        cout << "  " << buildings[index].name << endl;
    }
    cout << ANSI_GREEN << "Number of connections: " << distance[dest] << ANSI_RESET << endl;
}

// Displays total buildings, total connections, every building tied for highest degree,
// isolated buildings (or None), and the number of connected components
void CampusGraph::displayConnectivityReport() const {
    if (buildings.empty()) {
        cout << ANSI_YELLOW << "No buildings are loaded." << ANSI_RESET << endl;
        cout << ANSI_CYAN << "Total buildings: " << ANSI_RESET << 0 << endl;
        cout << ANSI_CYAN << "Total connections: " << ANSI_RESET << 0 << endl;
        cout << ANSI_CYAN << "Connected components: " << ANSI_RESET << 0 << endl;
        return;
    }

    cout << ANSI_CYAN << "Total buildings: " << ANSI_RESET << getBuildingCount() << endl;
    cout << ANSI_CYAN << "Total connections: " << ANSI_RESET << getConnectionCount() << endl;

    // Finds the highest degree first, then lists every building tied for it
    size_t maxDegree = 0;
    for (const Building& building : buildings) {
        if (building.neighbors.size() > maxDegree) maxDegree = building.neighbors.size();
    }

    cout << ANSI_CYAN << "Highest degree (" << maxDegree << "): " << ANSI_RESET;
    bool first = true;
    for (const Building& building : buildings) {
        if (building.neighbors.size() == maxDegree) {
            if (!first) cout << ", ";
            cout << building.name;
            first = false;
        }
    }
    cout << endl;

    // Isolated buildings are the ones with degree 0
    cout << ANSI_CYAN << "Isolated buildings: " << ANSI_RESET;
    first = true;
    for (const Building& building : buildings) {
        if (building.neighbors.empty()) {
            if (!first) cout << ", ";
            cout << building.name;
            first = false;
        }
    }
    if (first) cout << "None";
    cout << endl;

    // Connected components: run BFS from every building nobody has reached yet
    vector<bool> reached(buildings.size(), false);
    int components = 0;
    for (size_t i = 0; i < buildings.size(); i++) {
        if (reached[i]) continue;
        components++;

        vector<int> visitOrder, distance, parent;
        runBFS((int)i, visitOrder, distance, parent);
        for (int index : visitOrder) {
            reached[index] = true;
        }
    }
    cout << ANSI_CYAN << "Connected components: " << ANSI_RESET << components << endl;
}
