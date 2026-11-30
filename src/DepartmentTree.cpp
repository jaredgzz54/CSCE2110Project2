#include "DepartmentTree.h"
#include "Colors.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <queue>

using namespace std;

DepartmentTree::DepartmentTree() : root(nullptr) {}

DepartmentTree::~DepartmentTree() {
    clearTree(root);
}

// Deletes children and the parent node. Deletes Children first ofc
void DepartmentTree::clearTree(Node* node) {
    if (!node) return;
    for (Node* child : node->children) {
        clearTree(child);
    }
    delete node;
}

// Helper function to check if the main tree is empty
bool DepartmentTree::isEmpty() const { return root == nullptr; }

// Cuts off unneccesary spaces from strings we want to check. (Makes it easier to work with)
// Static so it only lives in this file and can't clash with helpers in other files
static string normalizeStr(const string& str) {
    // Cuts off beginning spaces
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";

    // Cuts off ending spaces
    size_t last = str.find_last_not_of(" \t\r\n");

    return str.substr(first, (last - first + 1));
}

// Finds node in the tree from the node specified. (Basically checks children nodes from the node its given for the given string)
DepartmentTree::Node* DepartmentTree::findNode(Node* current, const string& name) const {
    if (!current) return nullptr;
    string currNorm = current->name;
    string targetNorm = normalizeStr(name);

    // Lowercases all strings to check
    transform(currNorm.begin(), currNorm.end(), currNorm.begin(), ::tolower);
    transform(targetNorm.begin(), targetNorm.end(), targetNorm.begin(), ::tolower);

    if (currNorm == targetNorm) return current;

    // Starts to check for children nodes
    for (Node* child : current->children) {
        Node* found = findNode(child, name);
        if (found) return found;
    }
    return nullptr;
}

// Checks if a department is already in the tree (ignores capitalization). Used by the loader and the menu to give the right error
bool DepartmentTree::hasDepartment(const string& name) const {
    return findNode(root, name) != nullptr;
}

// Gives back the stored spelling of a department (the first accepted spelling). Empty if not found
string DepartmentTree::getDepartmentName(const string& name) const {
    Node* node = findNode(root, name);
    if (!node) return "";
    return node->name;
}

// Adds department to tree. If the tree is empty it becomes the root (parent is ignored)
bool DepartmentTree::addDepartment(const string& name, const string& parentName) {
    string normName = normalizeStr(name);
    if (normName.empty()) return false;
    if (findNode(root, normName)) return false; // Duplicate check

    if (!root) {
        root = new Node(normName, nullptr);
        return true;
    }

    string normParent = normalizeStr(parentName);
    Node* parentNode = findNode(root, normParent);
    if (!parentNode) return false;

    // Pushes to the back so siblings stay in insertion order
    Node* newNode = new Node(normName, parentNode);
    parentNode->children.push_back(newNode);
    return true;
}

// Searches for a department and shows its name, parent (None for root), direct child count, and depth
bool DepartmentTree::searchDepartment(const string& name) const {
    Node* node = findNode(root, name);
    if (!node) {
        cout << ANSI_RED << "Department not found: " << normalizeStr(name) << ANSI_RESET << endl;
        return false;
    }

    // Calculate depth (counts edges going up to the root)
    int depth = 0;
    Node* curr = node;
    while (curr->parent) {
        depth++;
        curr = curr->parent;
    }

    cout << ANSI_GREEN << "Found Department: " << ANSI_RESET << node->name << endl;
    cout << ANSI_CYAN << "Parent: " << ANSI_RESET << (node->parent ? node->parent->name : "None") << endl;
    cout << ANSI_CYAN << "Direct Children Count: " << ANSI_RESET << node->children.size() << endl;
    cout << ANSI_CYAN << "Depth: " << ANSI_RESET << depth << endl;
    return true;
}

// Prints a node with 4 spaces per depth level, then does the same for its children (preorder)
void DepartmentTree::displayIndented(Node* current, int depth) const {
    if (!current) return;
    for (int i = 0; i < depth; ++i) cout << "    ";
    cout << current->name << endl;
    for (Node* child : current->children) {
        displayIndented(child, depth + 1);
    }
}

// Displays hierarchy of the tree. Rejects if root is NULL
void DepartmentTree::displayHierarchy() const {
    if (!root) {
        cout << ANSI_YELLOW << "No departments loaded." << ANSI_RESET << endl;
        return;
    }
    displayIndented(root, 0);
}

// Helper for preorder traversal (parent first, then children)
void DepartmentTree::preorderHelper(Node* current, vector<string>& result) const {
    if (!current) return;
    result.push_back(current->name);
    for (Node* child : current->children) {
        preorderHelper(child, result);
    }
}

// Runs search algorithum via preorder
vector<string> DepartmentTree::getPreorderTraversal() const {
    vector<string> result;
    preorderHelper(root, result);
    return result;
}

// Helper for postorder traversal (children first, then the parent)
void DepartmentTree::postorderHelper(Node* current, vector<string>& result) const {
    if (!current) return;
    for (Node* child : current->children) {
        postorderHelper(child, result);
    }
    result.push_back(current->name);
}

// Runs search algorithum via postorder
vector<string> DepartmentTree::getPostorderTraversal() const {
    vector<string> result;
    postorderHelper(root, result);
    return result;
}

// Runs search algorithum via level-order. Uses a queue so it goes one level at a time (left to right in insertion order)
vector<string> DepartmentTree::getLevelOrderTraversal() const {
    vector<string> result;
    if (!root) return result;

    queue<Node*> nodeQueue;
    nodeQueue.push(root);

    while (!nodeQueue.empty()) {
        Node* curr = nodeQueue.front();
        nodeQueue.pop();
        result.push_back(curr->name);

        // Adds the children to the back of the line
        for (Node* child : curr->children) {
            nodeQueue.push(child);
        }
    }
    return result;
}

// Counts every node under (and including) the one given
int DepartmentTree::countNodes(Node* current) const {
    if (!current) return 0;
    int count = 1;
    for (Node* child : current->children) {
        count += countNodes(child);
    }
    return count;
}

// Counts leaves (nodes with no children). A root-only tree has 1 leaf
int DepartmentTree::countLeaves(Node* current) const {
    if (!current) return 0;
    if (current->children.empty()) return 1;
    int leaves = 0;
    for (Node* child : current->children) {
        leaves += countLeaves(child);
    }
    return leaves;
}

// Height = deepest depth in the tree. Root-only is 0, empty tree is -1 (shown as N/A)
int DepartmentTree::getHeight(Node* current) const {
    if (!current) return -1;
    int maxHeight = 0;
    for (Node* child : current->children) {
        int childHeight = getHeight(child) + 1;
        if (childHeight > maxHeight) maxHeight = childHeight;
    }
    return maxHeight;
}

// Displays total departments, number of leaves, and tree height. Handles the empty tree too
void DepartmentTree::displayStatistics() const {
    if (!root) {
        cout << ANSI_YELLOW << "No departments are loaded." << ANSI_RESET << endl;
        cout << ANSI_CYAN << "Total departments: " << ANSI_RESET << 0 << endl;
        cout << ANSI_CYAN << "Leaf departments: " << ANSI_RESET << 0 << endl;
        cout << ANSI_CYAN << "Tree height: " << ANSI_RESET << "N/A" << endl;
        return;
    }
    cout << ANSI_CYAN << "Total departments: " << ANSI_RESET << countNodes(root) << endl;
    cout << ANSI_CYAN << "Leaf departments: " << ANSI_RESET << countLeaves(root) << endl;
    cout << ANSI_CYAN << "Tree height: " << ANSI_RESET << getHeight(root) << endl;
}
