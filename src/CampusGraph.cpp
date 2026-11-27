#include "CampusGraph.h"
#include "FileLoader.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// Finds a building index without considering capitalization.
int CampusGraph::findBuildingIndex(const string& name) const {

    const string target = FileLoader::lower(FileLoader::trim(name));

    for (size_t i = 0; i < buildings.size(); ++i) {

        if (FileLoader::lower(buildings[i]) == target)
            return static_cast<int>(i);
    }

    return -1;
}

int CampusGraph::findBuilding(const string& name) const {
    return findBuildingIndex(name);
}

// Adds a unique building.
bool CampusGraph::addBuilding(const string& name) {

    string clean = FileLoader::trim(name);

    if (clean.empty() || findBuildingIndex(clean) >= 0)
        return false;

    buildings.push_back(clean);

    adjList.emplace_back();

    return true;
}

// Adds an undirected connection.
bool CampusGraph::addConnection(
    const string& buildingA,
    const string& buildingB
) {

    int a = findBuildingIndex(buildingA);
    int b = findBuildingIndex(buildingB);

    if (a < 0 || b < 0 || a == b)
        return false;

    if (find(adjList[a].begin(), adjList[a].end(), b)
        != adjList[a].end()) {

        return false;
    }

    adjList[a].push_back(b);
    adjList[b].push_back(a);

    return true;
}

// Loads buildings from a file.
bool CampusGraph::loadBuildings(const string& filename) {

    ifstream input(filename);

    size_t accepted = 0;
    size_t rejected = 0;

    if (!input) {

        cerr << "Error: could not open " << filename << ".\n";

        cout << filename << ": 0 accepted, 0 rejected.\n";

        return false;
    }

    string line;
    int lineNumber = 0;

    while (getline(input, line)) {

        ++lineNumber;

        if (FileLoader::isIgnoredLine(line))
            continue;

        if (addBuilding(line)) {
            ++accepted;
        }
        else {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": empty or duplicate building.\n";

            ++rejected;
        }
    }

    cout << filename << ": "
         << accepted << " accepted, "
         << rejected << " rejected.\n";

    return true;
}

// Loads undirected building connections.
bool CampusGraph::loadConnections(const string& filename) {

    ifstream input(filename);

    size_t accepted = 0;
    size_t rejected = 0;

    if (!input) {

        cerr << "Error: could not open " << filename << ".\n";

        cout << filename << ": 0 accepted, 0 rejected.\n";

        return false;
    }

    string line;
    int lineNumber = 0;

    while (getline(input, line)) {

        ++lineNumber;

        if (FileLoader::isIgnoredLine(line))
            continue;

        vector<string> fields = FileLoader::split(line, '|');

        if (fields.size() != 2 ||
            fields[0].empty() ||
            fields[1].empty() ||
            !addConnection(fields[0], fields[1])) {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": invalid, duplicate, self, or unknown-building connection.\n";

            ++rejected;
        }
        else {
            ++accepted;
        }
    }

    cout << filename << ": "
         << accepted << " accepted, "
         << rejected << " rejected.\n";

    return true;
}

// Displays buildings and their neighbors in insertion order.
void CampusGraph::displayGraph() const {

    if (buildings.empty()) {

        cout << "No buildings loaded.\n";

        return;
    }

    cout << "\nCampus Graph\n";

    for (size_t i = 0; i < buildings.size(); ++i) {

        cout << buildings[i] << ": ";

        if (adjList[i].empty()) {

            cout << "(no connections)";
        }
        else {

            for (size_t j = 0; j < adjList[i].size(); ++j) {

                if (j > 0)
                    cout << ", ";

                cout << buildings[adjList[i][j]];
            }
        }

        cout << '\n';
    }
}

// Displays graph totals and the degree of every building.
void CampusGraph::displayStatistics() const {

    size_t degreeSum = 0;

    cout << "\nCampus Graph Statistics\n";

    cout << "Total buildings: " << buildings.size() << '\n';

    for (size_t i = 0; i < buildings.size(); ++i) {

        size_t degree = adjList[i].size();

        degreeSum += degree;

        cout << buildings[i] << " - Degree: "
             << degree << '\n';
    }

    cout << "Total connections: " << degreeSum / 2 << '\n';
}

// Performs BFS and displays reachable buildings with distances.
void CampusGraph::bfsReachable(const string& startBuilding) const {

    int start = findBuildingIndex(startBuilding);

    if (start < 0) {

        cout << "Starting building not found: "
             << FileLoader::trim(startBuilding) << ".\n";

        return;
    }

    vector<bool> visited(buildings.size(), false);

    vector<int> distance(buildings.size(), -1);

    queue<int> q;

    visited[start] = true;

    distance[start] = 0;

    q.push(start);

    size_t reachable = 0;

    cout << "\nBFS Reachability\n";

    while (!q.empty()) {

        int current = q.front();

        q.pop();

        cout << buildings[current]
             << " (distance "
             << distance[current] << ")\n";

        ++reachable;

        for (int next : adjList[current]) {

            if (!visited[next]) {

                visited[next] = true;

                distance[next] = distance[current] + 1;

                q.push(next);
            }
        }
    }

    cout << "Reachable: " << reachable
         << " of " << buildings.size()
         << " buildings.\n";
}

// Finds the shortest path using BFS.
void CampusGraph::shortestPath(
    const string& startName,
    const string& destinationName
) const {

    int start = findBuildingIndex(startName);

    int destination = findBuildingIndex(destinationName);

    if (start < 0) {

        cout << "Starting building not found: "
             << FileLoader::trim(startName) << ".\n";

        return;
    }

    if (destination < 0) {

        cout << "Destination building not found: "
             << FileLoader::trim(destinationName) << ".\n";

        return;
    }

    vector<int> previous(buildings.size(), -1);

    vector<bool> visited(buildings.size(), false);

    queue<int> q;

    visited[start] = true;

    q.push(start);

    while (!q.empty() && !visited[destination]) {

        int current = q.front();

        q.pop();

        for (int next : adjList[current]) {

            if (!visited[next]) {

                visited[next] = true;

                previous[next] = current;

                q.push(next);
            }
        }
    }

    if (!visited[destination]) {

        cout << "No path exists between those buildings.\n";

        return;
    }

    vector<int> path;

    for (int at = destination; at != -1; at = previous[at]) {

        path.push_back(at);
    }

    reverse(path.begin(), path.end());

    cout << "\nShortest Path\n";

    for (int building : path) {

        cout << buildings[building] << '\n';
    }

    cout << "Number of connections: "
         << path.size() - 1 << '\n';
}

// Reports connected components, isolated buildings, and highest degree.
void CampusGraph::connectivityReport() const {

    cout << "\nGraph Connectivity Report\n";

    if (buildings.empty()) {

        cout << "Total buildings: 0\n";
        cout << "Total connections: 0\n";
        cout << "Highest degree: 0\n";
        cout << "Isolated buildings: None\n";
        cout << "Connected components: 0\n";

        return;
    }

    size_t degreeSum = 0;

    size_t highestDegree = 0;

    vector<bool> visited(buildings.size(), false);

    vector<vector<string>> components;

    for (size_t i = 0; i < buildings.size(); ++i) {

        size_t degree = adjList[i].size();

        degreeSum += degree;

        if (degree > highestDegree)
            highestDegree = degree;
    }

    cout << "Total buildings: " << buildings.size() << '\n';

    cout << "Total connections: " << degreeSum / 2 << '\n';

    cout << "Highest degree (" << highestDegree << "): ";

    bool first = true;

    for (size_t i = 0; i < buildings.size(); ++i) {

        if (adjList[i].size() == highestDegree) {

            if (!first)
                cout << ", ";

            cout << buildings[i];

            first = false;
        }
    }

    cout << "\nIsolated buildings: ";

    bool isolatedFound = false;

    for (size_t i = 0; i < buildings.size(); ++i) {

        if (adjList[i].empty()) {

            if (isolatedFound)
                cout << ", ";

            cout << buildings[i];

            isolatedFound = true;
        }
    }

    if (!isolatedFound)
        cout << "None";

    cout << '\n';

    // Finds connected components using BFS.
    for (size_t i = 0; i < buildings.size(); ++i) {

        if (visited[i])
            continue;

        vector<string> component;

        queue<int> q;

        q.push(static_cast<int>(i));

        visited[i] = true;

        while (!q.empty()) {

            int current = q.front();

            q.pop();

            component.push_back(buildings[current]);

            for (int next : adjList[current]) {

                if (!visited[next]) {

                    visited[next] = true;

                    q.push(next);
                }
            }
        }

        components.push_back(component);
    }

    cout << "Connected components: "
         << components.size() << '\n';
}

// Returns the accepted building list.
const vector<string>& CampusGraph::getBuildings() const {

    return buildings;
}