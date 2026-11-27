#include "DepartmentTree.h"
#include "FileLoader.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>

using namespace std;

// Creates a department node.
DepartmentTree::Node::Node(
    const string& value,
    Node* parentNode
) : name(value), parent(parentNode) {
}

// Initializes an empty tree.
DepartmentTree::DepartmentTree() : root(nullptr) {
}

// Releases all dynamically allocated nodes.
DepartmentTree::~DepartmentTree() {

    deleteTree(root);
}

// Deletes the entire tree recursively.
void DepartmentTree::deleteTree(Node* node) {

    if (!node)
        return;

    for (Node* child : node->children)
        deleteTree(child);

    delete node;
}

// Checks whether the tree is empty.
bool DepartmentTree::isEmpty() const {

    return root == nullptr;
}

// Finds a department using BFS.
DepartmentTree::Node* DepartmentTree::findNode(
    const string& name
) const {

    if (!root)
        return nullptr;

    const string target =
        FileLoader::lower(FileLoader::trim(name));

    queue<Node*> q;

    q.push(root);

    while (!q.empty()) {

        Node* current = q.front();

        q.pop();

        if (FileLoader::lower(current->name) == target)
            return current;

        for (Node* child : current->children)
            q.push(child);
    }

    return nullptr;
}

// Adds a root or child department.
bool DepartmentTree::addDepartment(
    const string& name,
    const string& parentName
) {

    string cleanName = FileLoader::trim(name);

    string cleanParent = FileLoader::trim(parentName);

    if (cleanName.empty() || findNode(cleanName))
        return false;

    if (!root) {

        if (!cleanParent.empty())
            return false;

        root = new Node(cleanName, nullptr);

        return true;
    }

    if (cleanParent.empty())
        return false;

    Node* parent = findNode(cleanParent);

    if (!parent)
        return false;

    parent->children.push_back(
        new Node(cleanName, parent)
    );

    return true;
}

// Loads departments while validating parent references.
bool DepartmentTree::loadDepartments(
    const string& filename
) {

    ifstream input(filename);

    size_t accepted = 0;

    size_t rejected = 0;

    if (!input) {

        cerr << "Error: could not open "
             << filename << ".\n";

        cout << filename
             << ": 0 accepted, 0 rejected.\n";

        return false;
    }

    string line;

    int lineNumber = 0;

    while (getline(input, line)) {

        ++lineNumber;

        if (FileLoader::isIgnoredLine(line))
            continue;

        vector<string> fields =
            FileLoader::split(line, '|');

        if (fields.size() != 2 ||
            fields[0].empty() ||
            fields[1].empty()) {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": expected DepartmentName|ParentName with nonempty fields.\n";

            ++rejected;

            continue;
        }

        bool added = false;

        if (!root) {

            if (FileLoader::lower(fields[1]) == "none")
                added = addDepartment(fields[0]);
        }
        else {

            if (FileLoader::lower(fields[1]) != "none") {

                added = addDepartment(
                    fields[0],
                    fields[1]
                );
            }
        }

        if (added) {

            ++accepted;
        }
        else {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": duplicate department, invalid root, or parent not previously accepted.\n";

            ++rejected;
        }
    }

    cout << filename << ": "
         << accepted << " accepted, "
         << rejected << " rejected.\n";

    return true;
}

// Displays department information.
void DepartmentTree::searchDepartment(
    const string& name
) const {

    Node* found = findNode(name);

    if (!found) {

        cout << "Department not found.\n";

        return;
    }

    cout << "Department: " << found->name << '\n';

    cout << "Parent: "
         << (found->parent ? found->parent->name : "None")
         << '\n';

    cout << "Direct children: "
         << found->children.size() << '\n';

    cout << "Depth: "
         << getDepth(found) << '\n';
}

// Calculates department depth.
int DepartmentTree::getDepth(Node* node) const {

    int depth = 0;

    while (node && node->parent) {

        ++depth;

        node = node->parent;
    }

    return depth;
}

// Displays hierarchy using four spaces per depth.
void DepartmentTree::preorder(
    Node* node,
    int depth
) const {

    if (!node)
        return;

    cout << string(static_cast<size_t>(depth) * 4, ' ')
         << node->name << '\n';

    for (Node* child : node->children)
        preorder(child, depth + 1);
}

// Displays the hierarchy.
void DepartmentTree::displayHierarchy() const {

    if (!root) {

        cout << "Department tree is empty.\n";

        return;
    }

    cout << "\nDepartment Hierarchy\n";

    preorder(root, 0);
}

// Prints preorder traversal without indentation.
void DepartmentTree::preorderSequence(Node* node) const {

    if (!node)
        return;

    cout << node->name << '\n';

    for (Node* child : node->children)
        preorderSequence(child);
}

// Displays preorder traversal.
void DepartmentTree::displayPreorder() const {

    if (!root) {

        cout << "Department tree is empty.\n";

        return;
    }

    cout << "\nPreorder Traversal\n";

    preorderSequence(root);
}

// Performs postorder traversal.
void DepartmentTree::postorder(Node* node) const {

    if (!node)
        return;

    for (Node* child : node->children)
        postorder(child);

    cout << node->name << '\n';
}

// Displays postorder traversal.
void DepartmentTree::displayPostorder() const {

    if (!root) {

        cout << "Department tree is empty.\n";

        return;
    }

    cout << "\nPostorder Traversal\n";

    postorder(root);
}

// Performs level-order traversal using a queue.
void DepartmentTree::displayLevelOrder() const {

    if (!root) {

        cout << "Department tree is empty.\n";

        return;
    }

    cout << "\nLevel-order Traversal\n";

    queue<Node*> q;

    q.push(root);

    while (!q.empty()) {

        Node* current = q.front();

        q.pop();

        cout << current->name << '\n';

        for (Node* child : current->children)
            q.push(child);
    }
}

// Counts all departments.
int DepartmentTree::countNodes(Node* node) const {

    if (!node)
        return 0;

    int count = 1;

    for (Node* child : node->children)
        count += countNodes(child);

    return count;
}

// Counts leaf departments.
int DepartmentTree::countLeaves(Node* node) const {

    if (!node)
        return 0;

    if (node->children.empty())
        return 1;

    int leaves = 0;

    for (Node* child : node->children)
        leaves += countLeaves(child);

    return leaves;
}

// Calculates height in edges.
int DepartmentTree::height(Node* node) const {

    if (!node)
        return -1;

    int maximum = -1;

    for (Node* child : node->children) {

        maximum = max(maximum, height(child));
    }

    return maximum + 1;
}

// Displays department statistics.
void DepartmentTree::displayStatistics() const {

    cout << "\nDepartment Tree Statistics\n";

    if (!root) {

        cout << "No departments are loaded.\n";
        cout << "Total departments: 0\n";
        cout << "Leaf departments: 0\n";
        cout << "Tree height: N/A\n";

        return;
    }

    cout << "Total departments: "
         << countNodes(root) << '\n';

    cout << "Leaf departments: "
         << countLeaves(root) << '\n';

    cout << "Tree height: "
         << height(root) << '\n';
}