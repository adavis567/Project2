#include "CampusGraph.h"
#include "DepartmentTree.h"
#include "Facility.h"
#include "FileLoader.h"

#include <iostream>
#include <string>

using namespace std;

// Reads and trims a complete line.
static string readLine(const string& prompt) {

    cout << prompt;

    string value;

    getline(cin, value);

    return FileLoader::trim(value);
}

// Displays the required Final menu.
static void showMenu() {

    cout << "\n========== SMART CAMPUS NAVIGATION ==========\n"

         << "1. View all facilities\n"
         << "2. Search facility by ID\n"
         << "3. Search facility by name\n"
         << "4. Search facility by category\n"
         << "5. View campus graph\n"
         << "6. Display graph counts and degrees\n"
         << "7. Find reachable buildings (BFS)\n"
         << "8. Find shortest path (BFS)\n"
         << "9. Add department\n"
         << "10. Search department\n"
         << "11. Display department hierarchy\n"
         << "12. Preorder traversal\n"
         << "13. Postorder traversal\n"
         << "14. Level-order traversal\n"
         << "15. Department statistics\n"
         << "16. Facility category report\n"
         << "17. Graph connectivity report\n"
         << "0. Exit\n"

         << "Select an option: ";
}

// Main program.
int main(int argc, char* argv[]) {

    const string dataDirectory =
        (argc > 1 ? argv[1] : "data");

    const string separator =
        (dataDirectory.empty() ||
         dataDirectory.back() == '/' ||
         dataDirectory.back() == '\\')
        ? ""
        : "/";

    CampusGraph graph;

    DepartmentTree departments;

    FacilityDatabase facilities;

    cout << "Loading campus data from "
         << dataDirectory << "...\n\n";

    // Load files in the required order.
    graph.loadBuildings(
        dataDirectory + separator + "buildings.txt"
    );

    graph.loadConnections(
        dataDirectory + separator + "connections.txt"
    );

    facilities.loadFacilities(
        dataDirectory + separator + "facilities.txt",
        graph.getBuildings()
    );

    departments.loadDepartments(
        dataDirectory + separator + "departments.txt"
    );

    // Main menu loop.
    while (true) {

        showMenu();

        string choiceText;

        if (!getline(cin, choiceText))
            break;

        choiceText = FileLoader::trim(choiceText);

        int choice = -1;

        try {

            size_t used = 0;

            choice = stoi(choiceText, &used);

            if (used != choiceText.size())
                choice = -1;

        }
        catch (...) {

            choice = -1;
        }

        switch (choice) {

            case 1:

                facilities.displayAll();

                break;

            case 2: {

                string id = readLine("Enter facility ID: ");

                if (id.empty()) {

                    cout << "Facility ID cannot be blank.\n";

                    break;
                }

                facilities.searchByID(id);

                break;
            }

            case 3: {

                string name =
                    readLine("Enter complete facility name: ");

                if (name.empty()) {

                    cout << "Facility name cannot be blank.\n";

                    break;
                }

                facilities.searchByName(name);

                break;
            }

            case 4: {

                string category =
                    readLine("Enter category: ");

                if (category.empty()) {

                    cout << "Category cannot be blank.\n";

                    break;
                }

                facilities.searchByCategory(category);

                break;
            }

            case 5:

                graph.displayGraph();

                break;

            case 6:

                graph.displayStatistics();

                break;

            case 7: {

                string start =
                    readLine("Starting building: ");

                if (start.empty()) {

                    cout << "Building name cannot be blank.\n";

                    break;
                }

                graph.bfsReachable(start);

                break;
            }

            case 8: {

                string start =
                    readLine("Starting building: ");

                if (start.empty()) {

                    cout << "Starting building cannot be blank.\n";

                    break;
                }

                string destination =
                    readLine("Destination building: ");

                if (destination.empty()) {

                    cout << "Destination building cannot be blank.\n";

                    break;
                }

                graph.shortestPath(start, destination);

                break;
            }

            case 9: {

                string name =
                    readLine("New department name: ");

                if (name.empty()) {

                    cout << "Department name cannot be blank.\n";

                    break;
                }

                // An empty tree creates its root without a parent.
                if (departments.isEmpty()) {

                    if (departments.addDepartment(name)) {

                        cout << "Root department added successfully.\n";
                    }
                    else {

                        cout << "Department could not be added.\n";
                    }

                    break;
                }

                string parent =
                    readLine("Parent department name: ");

                if (parent.empty()) {

                    cout << "Parent department cannot be blank.\n";

                    break;
                }

                if (departments.addDepartment(name, parent)) {

                    cout << "Department added successfully.\n";
                }
                else {

                    cout << "Department was not added. "
                         << "Check for duplicate names and a valid parent.\n";
                }

                break;
            }

            case 10: {

                string name =
                    readLine("Department name: ");

                if (name.empty()) {

                    cout << "Department name cannot be blank.\n";

                    break;
                }

                departments.searchDepartment(name);

                break;
            }

            case 11:

                departments.displayHierarchy();

                break;

            case 12:

                departments.displayPreorder();

                break;

            case 13:

                departments.displayPostorder();

                break;

            case 14:

                departments.displayLevelOrder();

                break;

            case 15:

                departments.displayStatistics();

                break;

            case 16:

                facilities.categoryReport();

                break;

            case 17:

                graph.connectivityReport();

                break;

            case 0:

                cout << "Exiting Smart Campus Navigation System.\n";

                return 0;

            default:

                cout << "Invalid selection. Enter a number from 0 through 17.\n";

                break;
        }
    }

    return 0;
}