#include "Facility.h"
#include "FileLoader.h"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <algorithm>

using namespace std;

// Initializes the facility database.
FacilityDatabase::FacilityDatabase()
    : hashTable(101) {
}

// Validates normalized facility IDs.
bool FacilityDatabase::validID(const string& id) {

    if (id.size() != 4 || id[0] != 'F')
        return false;

    return isdigit(static_cast<unsigned char>(id[1])) &&
           isdigit(static_cast<unsigned char>(id[2])) &&
           isdigit(static_cast<unsigned char>(id[3]));
}

// Checks whether a category already exists.
bool FacilityDatabase::containsIgnoreCase(
    const vector<string>& values,
    const string& value
) {

    for (const string& item : values) {

        if (FileLoader::lower(item) ==
            FileLoader::lower(value)) {

            return true;
        }
    }

    return false;
}

// Loads facility records and inserts IDs into the hash table.
void FacilityDatabase::loadFacilities(
    const string& filename,
    const vector<string>& buildings
) {

    ifstream input(filename);

    size_t accepted = 0;

    size_t rejected = 0;

    if (!input) {

        cerr << "Error: could not open "
             << filename << ".\n";

        cout << filename
             << ": 0 accepted, 0 rejected"
             << " (hash capacity: " << hashTable.getCapacity()
             << ", entries: " << hashTable.getEntries()
             << ", collisions: " << hashTable.getCollisions()
             << ").\n";

        return;
    }

    string line;

    int lineNumber = 0;

    while (getline(input, line)) {

        ++lineNumber;

        if (FileLoader::isIgnoredLine(line))
            continue;

        vector<string> fields =
            FileLoader::split(line, '|');

        if (fields.size() != 4) {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": expected 4 fields.\n";

            ++rejected;

            continue;
        }

        string id = FileLoader::upper(fields[0]);

        string name = fields[1];

        string building = fields[2];

        string category = fields[3];

        if (!validID(id)) {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": invalid ID. Expected F followed by exactly three digits.\n";

            ++rejected;

            continue;
        }

        if (name.empty() || building.empty() || category.empty()) {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": empty required field.\n";

            ++rejected;

            continue;
        }

        bool buildingFound = false;

        for (const string& known : buildings) {

            if (FileLoader::lower(known) ==
                FileLoader::lower(building)) {

                building = known;

                buildingFound = true;

                break;
            }
        }

        if (!buildingFound) {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": unknown building " << building << ".\n";

            ++rejected;

            continue;
        }

        if (hashTable.contains(id)) {

            cerr << "Warning: " << filename
                 << " line " << lineNumber
                 << ": duplicate facility ID " << id << ".\n";

            ++rejected;

            continue;
        }

        size_t index = facilities.size();

        if (!hashTable.insert(id, index)) {

            ++rejected;

            continue;
        }

        facilities.push_back({
            id,
            name,
            building,
            category
        });

        if (!containsIgnoreCase(categories, category))
            categories.push_back(category);

        ++accepted;
    }

    cout << filename << ": "
         << accepted << " accepted, "
         << rejected << " rejected"
         << " (hash capacity: " << hashTable.getCapacity()
         << ", entries: " << hashTable.getEntries()
         << ", collisions: " << hashTable.getCollisions()
         << ").\n";
}

// Displays all facilities.
void FacilityDatabase::displayAll() const {

    cout << "\nAll Facilities\n";

    if (facilities.empty()) {

        cout << "No facilities loaded.\n";
        cout << "Total facilities: 0\n";

        return;
    }

    for (const Facility& f : facilities) {

        cout << f.id << " | "
             << f.name << " | "
             << f.building << " | "
             << f.category << '\n';
    }

    cout << "Total facilities: "
         << facilities.size() << '\n';
}

// Searches for a facility using the custom hash table.
void FacilityDatabase::searchByID(const string& inputID) const {

    string id = FileLoader::upper(
        FileLoader::trim(inputID)
    );

    if (!validID(id)) {

        cout << "Invalid format: an ID is F followed by exactly three digits.\n";

        return;
    }

    size_t index = 0;

    if (!hashTable.find(id, index)) {

        cout << "Not found: no facility with ID "
             << id << ".\n";

        return;
    }

    const Facility& f = facilities[index];

    cout << "Found: "
         << f.id << " | "
         << f.name << " | "
         << f.building << " | "
         << f.category << '\n';
}

// Searches for every exact facility name match.
void FacilityDatabase::searchByName(const string& name) const {

    string target = FileLoader::lower(
        FileLoader::trim(name)
    );

    size_t matches = 0;

    for (const Facility& f : facilities) {

        if (FileLoader::lower(f.name) == target) {

            cout << f.id << " | "
                 << f.name << " | "
                 << f.building << " | "
                 << f.category << '\n';

            ++matches;
        }
    }

    if (matches == 0)
        cout << "No facilities found with that name.\n";

    cout << "Matches: " << matches << '\n';
}

// Searches for facilities by complete category.
void FacilityDatabase::searchByCategory(
    const string& category
) const {

    string target = FileLoader::lower(
        FileLoader::trim(category)
    );

    size_t matches = 0;

    for (const Facility& f : facilities) {

        if (FileLoader::lower(f.category) == target) {

            cout << f.id << " | "
                 << f.name << " | "
                 << f.building << " | "
                 << f.category << '\n';

            ++matches;
        }
    }

    if (matches == 0)
        cout << "No facilities found in that category.\n";

    cout << "Matches: " << matches << '\n';
}

// Displays category counts and percentages.
void FacilityDatabase::categoryReport() const {

    cout << "\nFacility Category Report\n";

    if (facilities.empty()) {

        cout << "No facility categories are available.\n";
        cout << "Total facilities: 0\n";

        return;
    }

    cout << fixed << setprecision(1);

    for (const string& category : categories) {

        size_t count = 0;

        for (const Facility& f : facilities) {

            if (FileLoader::lower(f.category) ==
                FileLoader::lower(category)) {

                ++count;
            }
        }

        double percentage =
            static_cast<double>(count) /
            facilities.size() * 100.0;

        cout << category << ": "
             << count << " ("
             << percentage << "%)\n";
    }

    cout << "Total facilities: "
         << facilities.size() << '\n';
}

// Returns the accepted facilities.
const vector<Facility>& FacilityDatabase::getFacilities() const {

    return facilities;
}

size_t FacilityDatabase::getHashCapacity() const {
    return hashTable.getCapacity();
}

size_t FacilityDatabase::getHashEntries() const {
    return hashTable.getEntries();
}

size_t FacilityDatabase::getHashCollisions() const {
    return hashTable.getCollisions();
}