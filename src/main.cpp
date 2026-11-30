#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

#include "Facility.h"
#include "HashTable.h"
#include "CampusGraph.h"
#include "DepartmentTree.h"

using namespace std;

// Helper function to trim whitespace and carriage returns (\r)
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

// Normalize ID to uppercase
string normalizeId(string id) {
    id = trim(id);
    for (char& c : id) c = toupper(c);
    return id;
}

int main(int argc, char* argv[]) {
    string dataDir = "data/";
    if (argc > 1) {
        dataDir = argv[1];
        if (dataDir.back() != '/' && dataDir.back() != '\\') {
            dataDir += "/";
        }
    }

    HashTable facilityTable(101);
    CampusGraph campusGraph;
    DepartmentTree deptTree;

    // 1. Load buildings.txt
    int bAccepted = 0, bRejected = 0;
    string bFile = dataDir + "buildings.txt";
    ifstream bIn(bFile);
    if (!bIn) {
        cout << "Error: Cannot open file " << bFile << "\n";
    } else {
        string line;
        int lineNum = 0;
        while (getline(bIn, line)) {
            lineNum++;
            string trimmed = trim(line);
            if (trimmed.empty() || trimmed[0] == '#') continue;
            
            if (campusGraph.addBuilding(trimmed)) {
                bAccepted++;
            } else {
                cout << "Warning [" << bFile << ":" << lineNum << "] Rejected duplicate or invalid building: " << trimmed << "\n";
                bRejected++;
            }
        }
        bIn.close();
    }
    cout << "Loaded " << bFile << " | Accepted: " << bAccepted << " | Rejected: " << bRejected << "\n";

    // 2. Load connections.txt
    int cAccepted = 0, cRejected = 0;
    string cFile = dataDir + "connections.txt";
    ifstream cIn(cFile);
    if (!cIn) {
        cout << "Error: Cannot open file " << cFile << "\n";
    } else {
        string line;
        int lineNum = 0;
        while (getline(cIn, line)) {
            lineNum++;
            string trimmed = trim(line);
            if (trimmed.empty() || trimmed[0] == '#') continue;

            stringstream ss(trimmed);
            string b1, b2;
            if (getline(ss, b1, '|') && getline(ss, b2, '|')) {
                b1 = trim(b1);
                b2 = trim(b2);
                if (campusGraph.addConnection(b1, b2)) {
                    cAccepted++;
                } else {
                    cout << "Warning [" << cFile << ":" << lineNum << "] Rejected invalid/duplicate connection: " << b1 << "|" << b2 << "\n";
                    cRejected++;
                }
            } else {
                cout << "Warning [" << cFile << ":" << lineNum << "] Malformed connection record.\n";
                cRejected++;
            }
        }
        cIn.close();
    }
    cout << "Loaded " << cFile << " | Accepted: " << cAccepted << " | Rejected: " << cRejected << "\n";

    // 3. Load facilities.txt
    int fAccepted = 0, fRejected = 0;
    string fFile = dataDir + "facilities.txt";
    ifstream fIn(fFile);
    if (!fIn) {
        cout << "Error: Cannot open file " << fFile << "\n";
    } else {
        string line;
        int lineNum = 0;
        while (getline(fIn, line)) {
            lineNum++;
            string trimmed = trim(line);
            if (trimmed.empty() || trimmed[0] == '#') continue;

            stringstream ss(trimmed);
            string id, name, bldg, cat;
            if (getline(ss, id, '|') && getline(ss, name, '|') && getline(ss, bldg, '|') && getline(ss, cat, '|')) {
                id = normalizeId(id);
                name = trim(name);
                bldg = trim(bldg);
                cat = trim(cat);

                // Validate ID format (F + 3 digits)
                bool validId = (id.length() == 4 && id[0] == 'F' &&isdigit(id[1]) && isdigit(id[2]) && isdigit(id[3]));
                if (!validId || name.empty() || cat.empty() || !campusGraph.hasBuilding(bldg)) {
                    cout << "Warning [" << fFile << ":" << lineNum << "] Rejected invalid facility record: " << id << "\n";
                    fRejected++;
                    continue;
                }

                // Check building exact spelling match
                string canonicalBldg = campusGraph.normalizeBuildingName(bldg);
                Facility newFac(id, name, canonicalBldg, cat);

                if (facilityTable.insert(id, newFac)) {
                    fAccepted++;
                } else {
                    cout << "Warning [" << fFile << ":" << lineNum << "] Rejected duplicate facility ID: " << id << "\n";
                    fRejected++;
                }
            } else {
                cout << "Warning [" << fFile << ":" << lineNum << "] Malformed facility record.\n";
                fRejected++;
            }
        }
        fIn.close();
    }
    cout << "Loaded " << fFile << " | Accepted: " << fAccepted << " | Rejected: " << fRejected 
         << " | Table Capacity: " << facilityTable.getCapacity() 
         << " | Entries: " << facilityTable.getEntries() 
         << " | Collisions: " << facilityTable.getCollisions() << "\n";

    // 4. Load departments.txt
    int dAccepted = 0, dRejected = 0;
    string dFile = dataDir + "departments.txt";
    ifstream dIn(dFile);
    if (!dIn) {
        cout << "Error: Cannot open file " << dFile << "\n";
    } else {
        string line;
        int lineNum = 0;
        while (getline(dIn, line)) {
            lineNum++;
            string trimmed = trim(line);
            if (trimmed.empty() || trimmed[0] == '#') continue;

            stringstream ss(trimmed);
            string dName, pName;
            if (getline(ss, dName, '|') && getline(ss, pName, '|')) {
                dName = trim(dName);
                pName = trim(pName);

                if (deptTree.isEmpty()) {
                    if (pName == "NONE" || pName == "None") {
                        if (deptTree.addDepartment(dName, "")) {
                            dAccepted++;
                        } else {
                            dRejected++;
                        }
                    } else {
