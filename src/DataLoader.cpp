#include "DataLoader.h"
#include "Colors.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>

using namespace std;

// ---------------- String helpers ----------------

// Cuts off spaces, tabs, \r and \n from both ends (the \r is what makes Windows line endings work). Inside spaces are kept
string trimString(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Lowercases a copy of the string so we can compare names ignoring capitalization
string toLowerString(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// Uppercases a copy of the string (facility IDs are always stored uppercase)
string toUpperString(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

// Splits a line on the delimiter and keeps empty fields. "A|" gives {"A", ""} so we can catch empty fields
vector<string> splitFields(const string& line, char delim) {
    vector<string> fields;
    string current = "";
    for (char c : line) {
        if (c == delim) {
            fields.push_back(current);
            current = "";
        }
        else {
            current += c;
        }
    }
    fields.push_back(current);
    return fields;
}

// A valid ID is F followed by exactly three digits (checked AFTER making it uppercase)
bool isValidFacilityId(const string& id) {
    if (id.size() != 4 || id[0] != 'F') return false;
    for (size_t i = 1; i < 4; i++) {
        if (!isdigit((unsigned char)id[i])) return false;
    }
    return true;
}

// ---------------- Loader helpers (only used in this file) ----------------

// Opens dataDir/fileName. If it can't open, prints an error naming the file and the file is treated as empty
static bool openDataFile(const string& dataDir, const string& fileName, ifstream& inFile) {
    string path = dataDir;
    if (!path.empty() && path[path.size() - 1] != '/') path += "/";
    path += fileName;

    inFile.open(path.c_str());
    if (!inFile.is_open()) {
        cout << ANSI_RED << "Error: could not open " << path << " - treating " << fileName << " as empty." << ANSI_RESET << endl;
        return false;
    }
    return true;
}

// Prints the warning for a rejected record (filename, line number, reason)
static void printWarning(const string& fileName, int lineNumber, const string& reason) {
    cout << ANSI_YELLOW << "Warning: " << fileName << " line " << lineNumber << ": " << reason << " - record skipped." << ANSI_RESET << endl;
}

// Prints the one-line load summary after a file is done
static void printSummary(const string& fileName, int accepted, int rejected, const string& extra = "") {
    cout << ANSI_GREEN << fileName << ": " << accepted << " accepted, " << rejected << " rejected" << extra << ANSI_RESET << endl;
}

// Blank lines and comment lines (first non-whitespace character is #) are skipped and not counted
static bool isSkippable(const string& trimmedLine) {
    return trimmedLine.empty() || trimmedLine[0] == '#';
}

// Quick way to turn a number into a string for messages
static string countText(size_t number) {
    return to_string((unsigned long long)number);
}

// ---------------- File loaders ----------------

// buildings.txt: one building name per line, unique ignoring capitalization
void loadBuildings(const string& dataDir, CampusGraph& graph) {
    const string fileName = "buildings.txt";
    int accepted = 0, rejected = 0;
    ifstream inFile;

    if (openDataFile(dataDir, fileName, inFile)) {
        string line;
        int lineNumber = 0;
        while (getline(inFile, line)) {
            lineNumber++;
            string trimmed = trimString(line);
            if (isSkippable(trimmed)) continue;

            vector<string> fields = splitFields(trimmed, '|');
            string name = trimString(fields[0]);

            // Check order: field count, empty field, duplicate
            if (fields.size() != 1) {
                printWarning(fileName, lineNumber, "expected 1 field (BuildingName) but found " + countText(fields.size()));
                rejected++;
            }
            else if (graph.hasBuilding(name)) {
                printWarning(fileName, lineNumber, "duplicate building \"" + name + "\" (already loaded as \"" + graph.getBuildingName(name) + "\")");
                rejected++;
            }
            else if (graph.addBuilding(name)) {
                accepted++;
            }
            else {
                printWarning(fileName, lineNumber, "building name is empty");
                rejected++;
            }
        }
        inFile.close();
    }
    printSummary(fileName, accepted, rejected);
}

// connections.txt: BuildingA|BuildingB. Both must be accepted buildings. No self-connections or duplicates (A|B and B|A count as the same)
void loadConnections(const string& dataDir, CampusGraph& graph) {
    const string fileName = "connections.txt";
    int accepted = 0, rejected = 0;
    ifstream inFile;

    if (openDataFile(dataDir, fileName, inFile)) {
        string line;
        int lineNumber = 0;
        while (getline(inFile, line)) {
            lineNumber++;
            string trimmed = trimString(line);
            if (isSkippable(trimmed)) continue;

            vector<string> fields = splitFields(trimmed, '|');
            string reason = "";

            // Check order: field count, empty fields, unknown building, self-connection, duplicate
            if (fields.size() != 2) {
                reason = "expected 2 fields (BuildingA|BuildingB) but found " + countText(fields.size());
            }
            else {
                string nameA = trimString(fields[0]);
                string nameB = trimString(fields[1]);

                if (nameA.empty() || nameB.empty()) {
                    reason = "building name is empty";
                }
                else if (!graph.hasBuilding(nameA)) {
                    reason = "unknown building \"" + nameA + "\"";
                }
                else if (!graph.hasBuilding(nameB)) {
                    reason = "unknown building \"" + nameB + "\"";
                }
                else if (toLowerString(nameA) == toLowerString(nameB)) {
                    reason = "self-connection \"" + nameA + "|" + nameB + "\"";
                }
                else if (graph.hasConnection(nameA, nameB)) {
                    reason = "duplicate connection \"" + nameA + "|" + nameB + "\" (reversed connections count as duplicates)";
                }
                else if (graph.addConnection(nameA, nameB)) {
                    accepted++;
                    continue;
                }
                else {
                    reason = "connection could not be added";
                }
            }
            printWarning(fileName, lineNumber, reason);
            rejected++;
        }
        inFile.close();
    }
    printSummary(fileName, accepted, rejected);
}

// facilities.txt: FacilityID|FacilityName|BuildingName|Category. ID is made uppercase first, then checked and hashed
void loadFacilities(const string& dataDir, const CampusGraph& graph, HashTable& table) {
    const string fileName = "facilities.txt";
    int accepted = 0, rejected = 0;
    ifstream inFile;

    if (openDataFile(dataDir, fileName, inFile)) {
        string line;
        int lineNumber = 0;
        while (getline(inFile, line)) {
            lineNumber++;
            string trimmed = trimString(line);
            if (isSkippable(trimmed)) continue;

            vector<string> fields = splitFields(trimmed, '|');
            string reason = "";

            // Check order: field count, empty fields, ID format, unknown building, duplicate ID
            if (fields.size() != 4) {
                reason = "expected 4 fields (FacilityID|FacilityName|BuildingName|Category) but found " + countText(fields.size());
            }
            else {
                string id = toUpperString(trimString(fields[0]));
                string name = trimString(fields[1]);
                string building = trimString(fields[2]);
                string category = trimString(fields[3]);

                if (id.empty()) {
                    reason = "facility ID is empty";
                }
                else if (name.empty()) {
                    reason = "facility name is empty";
                }
                else if (building.empty()) {
                    reason = "building name is empty";
                }
                else if (category.empty()) {
                    reason = "category is empty";
                }
                else if (!isValidFacilityId(id)) {
                    reason = "invalid ID \"" + id + "\" (an ID is F followed by exactly three digits)";
                }
                else if (!graph.hasBuilding(building)) {
                    reason = "unknown building \"" + building + "\"";
                }
                else {
                    // Uses the building spelling from buildings.txt
                    Facility newFacility(id, name, graph.getBuildingName(building), category);
                    if (table.insert(id, newFacility)) {
                        accepted++;
                        continue;
                    }
                    reason = "duplicate facility ID \"" + id + "\" (keeping the first one)";
                }
            }
            printWarning(fileName, lineNumber, reason);
            rejected++;
        }
        inFile.close();
    }

    // HASH-7: the facilities summary also shows the hash table diagnostic
    string hashInfo = " (hash capacity " + countText(table.getCapacity()) + ", entries " + countText(table.getEntries())
                    + ", collisions " + countText(table.getCollisions()) + ")";
    printSummary(fileName, accepted, rejected, hashInfo);
}

// departments.txt: DepartmentName|ParentName. First record is the root and must use NONE.
// Every later parent must already be accepted on an earlier line. Names are unique ignoring capitalization
void loadDepartments(const string& dataDir, DepartmentTree& tree) {
    const string fileName = "departments.txt";
    int accepted = 0, rejected = 0;
    ifstream inFile;

    if (openDataFile(dataDir, fileName, inFile)) {
        string line;
        int lineNumber = 0;
        while (getline(inFile, line)) {
            lineNumber++;
            string trimmed = trimString(line);
            if (isSkippable(trimmed)) continue;

            vector<string> fields = splitFields(trimmed, '|');
            string reason = "";

            // Check order: field count, empty fields, unknown parent, duplicate
            if (fields.size() != 2) {
                reason = "expected 2 fields (DepartmentName|ParentName) but found " + countText(fields.size());
            }
            else {
                string name = trimString(fields[0]);
                string parent = trimString(fields[1]);

                if (name.empty()) {
                    reason = "department name is empty";
                }
                else if (parent.empty()) {
                    reason = "parent name is empty";
                }
                else if (tree.isEmpty() && toLowerString(parent) != "none") {
                    reason = "unknown parent \"" + parent + "\" (the first department must use NONE as its parent)";
                }
                else if (!tree.isEmpty() && toLowerString(parent) == "none" && !tree.hasDepartment(parent)) {
                    reason = "parent NONE is only allowed for the first department (the root already exists)";
                }
                else if (!tree.isEmpty() && !tree.hasDepartment(parent)) {
                    reason = "unknown parent \"" + parent + "\"";
                }
                else if (tree.hasDepartment(name)) {
                    reason = "duplicate department \"" + name + "\"";
                }
                else if (tree.addDepartment(name, parent)) {
                    accepted++;
                    continue;
                }
                else {
                    reason = "department could not be added";
                }
            }
            printWarning(fileName, lineNumber, reason);
            rejected++;
        }
        inFile.close();
    }
    printSummary(fileName, accepted, rejected);
}
