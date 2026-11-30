#include "DepartmentTree.h"
#include "Colors.h"
#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

// (Include your existing constructor, destructor, clearTree, findNode, addDepartment, searchDepartment, displayHierarchy, preorderTraversal methods here...)

void DepartmentTree::postorderHelper(Node* node) const {
    if (!node) return;
    for (auto child : node->children) {
        postorderHelper(child);
    }
    cout << node->name << "\n";
}

void DepartmentTree::postorderTraversal() const {
    if (!root) {
        cout << "Tree is empty.\n";
        return;
    }
    postorderHelper(root);
}

void DepartmentTree::levelOrderTraversal() const {
    if (!root) {
        cout << "Tree is empty.\n";
        return;
    }
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();
        cout << curr->name << "\n";
        for (auto child : curr->children) {
            q.push(child);
        }
    }
}

int DepartmentTree::getHeight(Node* node) const {
    if (!node || node->children.empty()) return 0;
    int maxH = 0;
    for (auto child : node->children) {
        int h = getHeight(child);
        if (h + 1 > maxH) {
            maxH = h + 1;
        }
    }
    return maxH;
}

int DepartmentTree::countNodes(Node* node) const {
    if (!node) return 0;
    int count = 1;
    for (auto child : node->children) {
        count += countNodes(child);
    }
    return count;
}

int DepartmentTree::countLeaves(Node* node) const {
    if (!node) return 0;
    if (node->children.empty()) return 1;
    int leaves = 0;
    for (auto child : node->children) {
        leaves += countLeaves(child);
    }
    return leaves;
}

void DepartmentTree::displayStatistics() const {
    if (!root) {
        cout << "Total departments: 0, Leaves: 0, Height: N/A\n";
        return;
    }
    int total = countNodes(root);
    int leaves = countLeaves(root);
    int height = getHeight(root);
    cout << "Total departments: " << total << "\n"
         << "Number of leaves: " << leaves << "\n"
         << "Tree height: " << height << "\n";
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
