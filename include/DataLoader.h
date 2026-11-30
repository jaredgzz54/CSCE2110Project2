#ifndef DATALOADER_H
#define DATALOADER_H

#include <string>
#include <vector>

#include "CampusGraph.h"
#include "HashTable.h"
#include "DepartmentTree.h"

using namespace std;

// String helpers
string trimString(const string& str);                       // Cuts spaces, tabs, \r, \n off both ends
string toLowerString(string str);                           // Lowercase copy (for case-insensitive matching)
string toUpperString(string str);                           // Uppercase copy (for facility IDs)
vector<string> splitFields(const string& line, char delim); // Splits on | and keeps empty fields
bool isValidFacilityId(const string& id);                   // F followed by exactly three digits

// File loaders (call them in this order: buildings, connections, facilities, departments)
void loadBuildings(const string& dataDir, CampusGraph& graph);
void loadConnections(const string& dataDir, CampusGraph& graph);
void loadFacilities(const string& dataDir, const CampusGraph& graph, HashTable& table);
void loadDepartments(const string& dataDir, DepartmentTree& tree);

#endif
