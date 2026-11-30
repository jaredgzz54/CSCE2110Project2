#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Colors.h"
#include "Facility.h"
#include "HashTable.h"
#include "CampusGraph.h"
#include "DepartmentTree.h"
#include "DataLoader.h"

using namespace std;

const int MENU_WIDTH = 56;     // Space inside the | borders
const int HASH_CAPACITY = 101; // Hash table capacity (prime number), see design_document.txt
const int EXIT_OPTION = 18;    // Final menu exit number (0 also exits)

// ---------------- Menu design helpers ----------------

// Prints a blue border line like +=====+ or +-----+
void printBorder(char fill) {
    cout << ANSI_BLUE << "+" << string(MENU_WIDTH, fill) << "+" << ANSI_RESET << endl;
}

// Prints one row inside the box. Padding is based on the plain text so the right | lines up
void printRow(const string& text, const char* color) {
    int padding = MENU_WIDTH - (int)text.size();
    if (padding < 0) padding = 0;
    cout << ANSI_BLUE << "|" << ANSI_RESET << color << text << ANSI_RESET
         << string(padding, ' ') << ANSI_BLUE << "|" << ANSI_RESET << endl;
}

// Prints a row with the text in the middle
void printCenteredRow(const string& text, const char* color) {
    int left = (MENU_WIDTH - (int)text.size()) / 2;
    if (left < 0) left = 0;
    printRow(string(left, ' ') + text, color);
}

// Prints one menu option like "   [ 5]  View campus graph" (blue brackets, yellow number, white text)
void printOption(int number, const string& text) {
    string numberText = (number < 10 ? " " : "") + to_string(number);
    string plain = "    [" + numberText + "]  " + text;
    int padding = MENU_WIDTH - (int)plain.size();
    if (padding < 0) padding = 0;

    cout << ANSI_BLUE << "|" << ANSI_RESET << "    "
         << ANSI_BLUE << "[" << ANSI_YELLOW << numberText << ANSI_BLUE << "]" << ANSI_RESET
         << "  " << ANSI_WHITE << text << ANSI_RESET
         << string(padding, ' ') << ANSI_BLUE << "|" << ANSI_RESET << endl;
}

// Prints the title box above each operation's output so every screen looks the same
void printHeader(const string& title) {
    cout << endl;
    printBorder('-');
    printRow("  " + title, ANSI_CYAN);
    printBorder('-');
}

// Prints the full Final menu. Numbers match Section 6.9 exactly, just grouped into sections
void printMenu() {
    cout << endl;
    printBorder('=');
    printCenteredRow("SMART CAMPUS NAVIGATION", ANSI_CYAN);
    printCenteredRow("& FACILITY ANALYTICS SYSTEM", ANSI_CYAN);
    printBorder('=');

    printRow("  FACILITIES", ANSI_CYAN);
    printOption(1, "View all facilities");
    printOption(2, "Search facility by ID");
    printOption(3, "Search facility by name");
    printOption(4, "Search facility by category");
    printBorder('-');

    printRow("  CAMPUS GRAPH", ANSI_CYAN);
    printOption(5, "View campus graph");
    printOption(6, "Display graph counts and degrees");
    printOption(7, "Find reachable buildings (BFS)");
    printOption(8, "Find shortest path (BFS)");
    printBorder('-');

    printRow("  DEPARTMENTS", ANSI_CYAN);
    printOption(9, "Add department");
    printOption(10, "Search department");
    printOption(11, "Display department hierarchy");
    printOption(12, "Preorder traversal");
    printOption(13, "Postorder traversal");
    printOption(14, "Level-order traversal");
    printOption(15, "Department statistics");
    printBorder('-');

    printRow("  REPORTS", ANSI_CYAN);
    printOption(16, "Facility category report");
    printOption(17, "Graph connectivity report");
    printBorder('-');

    printOption(EXIT_OPTION, "Exit");
    printBorder('=');
}

// ---------------- Input helpers ----------------

// Asks for a line of text (names can have spaces). Returns the trimmed text, or "" if blank or input ended
string promptLine(const string& prompt) {
    string input;
    cout << ANSI_PURPLE << prompt << ANSI_RESET;
    if (!getline(cin, input)) return "";
    return trimString(input);
}

// Prints the blank-name error. Used by every name prompt
void printBlankError(const string& what) {
    cout << ANSI_RED << "Error: " << what << " cannot be blank." << ANSI_RESET << endl;
}

// Prints a list of names one per line with no indentation (for the traversals)
void printSequence(const vector<string>& names) {
    if (names.empty()) {
        cout << ANSI_YELLOW << "No departments loaded." << ANSI_RESET << endl;
        return;
    }
    for (const string& name : names) {
        cout << name << endl;
    }
}

// Prints facility search matches and the match count
void printMatches(const vector<Facility>& matches, const string& what, const string& searched) {
    if (matches.empty()) {
        cout << ANSI_YELLOW << "No facilities found with " << what << " \"" << searched << "\"." << ANSI_RESET << endl;
    }
    for (const Facility& facility : matches) {
        facility.display();
    }
    cout << ANSI_GREEN << "Matches: " << matches.size() << ANSI_RESET << endl;
}

// ---------------- Menu option handlers ----------------

// Option 2: Search by ID using the hash table. Shows invalid format, not found (with the normalized ID), or found
void searchFacilityById(const HashTable& table) {
    string id = toUpperString(promptLine("Enter facility ID (example F001): "));
    if (id.empty()) {
        printBlankError("Facility ID");
        return;
    }
    if (!isValidFacilityId(id)) {
        cout << ANSI_RED << "Invalid format: an ID is F followed by exactly three digits." << ANSI_RESET << endl;
        return;
    }

    Facility found;
    if (table.search(id, found)) {
        cout << ANSI_GREEN << "Found: " << ANSI_RESET;
        found.display();
    }
    else {
        cout << ANSI_YELLOW << "Not found: no facility with ID " << id << "." << ANSI_RESET << endl;
    }
}

// Option 3: Search by full facility name (ignores capitalization and outer spaces)
void searchFacilityByName(const HashTable& table) {
    string name = promptLine("Enter facility name: ");
    if (name.empty()) {
        printBlankError("Facility name");
        return;
    }
    printMatches(table.searchByName(name), "name", name);
}

// Option 4: Search by full category (ignores capitalization and outer spaces)
void searchFacilityByCategory(const HashTable& table) {
    string category = promptLine("Enter category: ");
    if (category.empty()) {
        printBlankError("Category");
        return;
    }
    printMatches(table.searchByCategory(category), "category", category);
}

// Option 7: BFS reachability from one building
void findReachable(const CampusGraph& graph) {
    string start = promptLine("Enter starting building: ");
    if (start.empty()) {
        printBlankError("Building name");
        return;
    }
    graph.bfsReachability(start);
}

// Option 8: BFS shortest path between two buildings
void findShortestPath(const CampusGraph& graph) {
    string start = promptLine("Enter starting building: ");
    if (start.empty()) {
        printBlankError("Building name");
        return;
    }
    string dest = promptLine("Enter destination building: ");
    if (dest.empty()) {
        printBlankError("Building name");
        return;
    }
    graph.shortestPath(start, dest);
}

// Option 9: Add department. Empty tree = becomes the root with no parent prompt. Memory only, the file is never changed
void addDepartment(DepartmentTree& tree) {
    string name = promptLine("Enter department name: ");
    if (name.empty()) {
        printBlankError("Department name");
        return;
    }

    if (tree.isEmpty()) {
        tree.addDepartment(name, "NONE");
        cout << ANSI_GREEN << "Added \"" << name << "\" as the root department." << ANSI_RESET << endl;
        return;
    }

    // Checks for a duplicate before asking for the parent
    if (tree.hasDepartment(name)) {
        cout << ANSI_RED << "Error: department \"" << name << "\" already exists. Tree unchanged." << ANSI_RESET << endl;
        return;
    }

    string parent = promptLine("Enter parent department name: ");
    if (parent.empty()) {
        printBlankError("Parent name");
        return;
    }
    if (!tree.hasDepartment(parent)) {
        cout << ANSI_RED << "Error: unknown parent \"" << parent << "\". Tree unchanged." << ANSI_RESET << endl;
        return;
    }

    if (tree.addDepartment(name, parent)) {
        cout << ANSI_GREEN << "Added \"" << name << "\" under \"" << tree.getDepartmentName(parent) << "\"." << ANSI_RESET << endl;
    }
    else {
        cout << ANSI_RED << "Error: could not add \"" << name << "\". Tree unchanged." << ANSI_RESET << endl;
    }
}

// Option 10: Search department
void searchDepartment(const DepartmentTree& tree) {
    string name = promptLine("Enter department name: ");
    if (name.empty()) {
        printBlankError("Department name");
        return;
    }
    tree.searchDepartment(name);
}

// Reads the menu choice. Blank, letters, extra text, or out-of-range numbers return -1 (error). End of input returns EXIT_OPTION
int readMenuChoice() {
    string input;
    cout << ANSI_PURPLE << "Enter choice (0-" << EXIT_OPTION << "): " << ANSI_RESET;
    if (!getline(cin, input)) return EXIT_OPTION; // Input ended, exit cleanly instead of looping forever

    stringstream parser(input);
    int choice;
    string extra;
    if (!(parser >> choice) || (parser >> extra)) return -1;
    if (choice < 0 || choice > EXIT_OPTION) return -1;
    return choice;
}

// ---------------- Main ----------------

int main(int argc, char* argv[]) {
    // NFR-10: optional data directory argument, default is data/ (relative path)
    string dataDir = "data/";
    if (argc > 1) dataDir = argv[1];

    HashTable facilityTable(HASH_CAPACITY);
    CampusGraph campusGraph;
    DepartmentTree deptTree;

    // Loads the four files in the required order
    cout << ANSI_CYAN << "Loading campus data from " << dataDir << ANSI_RESET << endl;
    loadBuildings(dataDir, campusGraph);
    loadConnections(dataDir, campusGraph);
    loadFacilities(dataDir, campusGraph, facilityTable);
    loadDepartments(dataDir, deptTree);

    // Menu repeats until Exit (18 or 0)
    while (true) {
        printMenu();
        int choice = readMenuChoice();

        if (choice == 0 || choice == EXIT_OPTION) {
            cout << ANSI_GREEN << "Goodbye!" << ANSI_RESET << endl;
            break;
        }

        switch (choice) {
            case 1:
                printHeader("VIEW ALL FACILITIES");
                facilityTable.displayAll();
                break;
            case 2:
                printHeader("SEARCH FACILITY BY ID");
                searchFacilityById(facilityTable);
                break;
            case 3:
                printHeader("SEARCH FACILITY BY NAME");
                searchFacilityByName(facilityTable);
                break;
            case 4:
                printHeader("SEARCH FACILITY BY CATEGORY");
                searchFacilityByCategory(facilityTable);
                break;
            case 5:
                printHeader("CAMPUS GRAPH");
                campusGraph.displayGraph();
                break;
            case 6:
                printHeader("GRAPH COUNTS AND DEGREES");
                campusGraph.displayCountsAndDegrees();
                break;
            case 7:
                printHeader("REACHABLE BUILDINGS (BFS)");
                findReachable(campusGraph);
                break;
            case 8:
                printHeader("SHORTEST PATH (BFS)");
                findShortestPath(campusGraph);
                break;
            case 9:
                printHeader("ADD DEPARTMENT");
                addDepartment(deptTree);
                break;
            case 10:
                printHeader("SEARCH DEPARTMENT");
                searchDepartment(deptTree);
                break;
            case 11:
                printHeader("DEPARTMENT HIERARCHY");
                deptTree.displayHierarchy();
                break;
            case 12:
                printHeader("PREORDER TRAVERSAL");
                printSequence(deptTree.getPreorderTraversal());
                break;
            case 13:
                printHeader("POSTORDER TRAVERSAL");
                printSequence(deptTree.getPostorderTraversal());
                break;
            case 14:
                printHeader("LEVEL-ORDER TRAVERSAL");
                printSequence(deptTree.getLevelOrderTraversal());
                break;
            case 15:
                printHeader("DEPARTMENT STATISTICS");
                deptTree.displayStatistics();
                break;
            case 16:
                printHeader("FACILITY CATEGORY REPORT");
                facilityTable.displayCategoryReport();
                break;
            case 17:
                printHeader("GRAPH CONNECTIVITY REPORT");
                campusGraph.displayConnectivityReport();
                break;
            default:
                cout << ANSI_RED << "Error: invalid choice. Please enter a number from 0 to " << EXIT_OPTION << "." << ANSI_RESET << endl;
                break;
        }
    }

    return 0;
}
