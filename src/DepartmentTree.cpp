#include "DepartmentTree.h"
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
