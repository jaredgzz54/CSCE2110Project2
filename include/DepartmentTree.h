#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>

using namespace std;	

// Department Tree Class
class DepartmentTree {
private:

    // Struct Base For Tree
    struct Node {
        string name;
        vector<Node*> children;
        Node* parent;

        Node( string n, Node* p = nullptr) : name(n), parent(p) {}
    };

    Node* root;

    void clearTree(Node* node);
    Node* findNode(Node* current, const string& name) const;
    void preorderHelper(Node* current, vector<string>& result) const;
    void postorderHelper(Node* current, vector<string>& result) const;
    void displayIndented(Node* current, int depth) const;
    int countNodes(Node* current) const;
    int countLeaves(Node* current) const;
    int getHeight(Node* current) const;

    // Copying is turned off so two trees never delete the same nodes
    DepartmentTree(const DepartmentTree&);
    DepartmentTree& operator=(const DepartmentTree&);

public:
    // Destructor/creator
    DepartmentTree();
    ~DepartmentTree();

    // Supporting functions
    bool isEmpty() const;
    bool hasDepartment(const string& name) const;
    string getDepartmentName(const string& name) const;
    bool addDepartment(const string& name, const string& parentName);
    bool searchDepartment(const string& name) const;
    void displayHierarchy() const;

    // Traversals
    vector<string> getPreorderTraversal() const;
    vector<string> getPostorderTraversal() const;
    vector<string> getLevelOrderTraversal() const;

    // Statistics
    void displayStatistics() const;
};

#endif
