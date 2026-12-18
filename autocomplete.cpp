#include <iostream>
#include <cctype>
#include <fstream>
#include <sstream>
#include "autocomplete.h"

using namespace std;

std::string lowercase(std::string s) {
    for (char& c : s)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// Splits one CSV line on commas. buildings.csv has no quoted fields.
static vector<string> splitCsvLine(const string& line) {
    vector<string> fields;
    stringstream ss(line);
    string field;
    while (getline(ss, field, ',')) fields.push_back(field);
    if (!line.empty() && line.back() == ',') fields.push_back("");   // empty last field
    return fields;
}
 
// Shuffles v the same way on every computer and compiler (Fisher-Yates with a
// fixed-seed generator), so the tree always comes out the same.
static void deterministicShuffle(vector<NameEntry>& v) {
    unsigned int state = 2026;   // change the seed to get a different (but repeatable) tree
    for (int i = static_cast<int>(v.size()) - 1; i > 0; --i) {
        state = state * 1103515245u + 12345u;
        int j = static_cast<int>((state >> 16) % static_cast<unsigned int>(i + 1));
        swap(v[i], v[j]);
    }
}
 
// Reads buildings.csv (name,abbreviation,entrance_node,on_campus,lat,lon).
// A building's id is its row number, starting at 0 after the header.
// The file is close to alphabetical order, and inserting sorted keys into a BST builds
// a long chain, so the entries are shuffled before they are inserted.
bool BuildingAutoComplete::buildAutoCompleteTree(const string &filename) {
    ifstream in(filename);
    if (!in) {
        cerr << "Cannot open " << filename << endl;
        return false;
    }
 
    vector<NameEntry> entries;
    string line;
    getline(in, line);  // skip the header
    int id = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // Handle Windows line endings
        if (line.empty()) continue;
        vector<string> fields = splitCsvLine(line);
        entries.push_back({lowercase(fields[0]), id, fields[0], fields[1]});              // name
        if (fields.size() > 1 && !fields[1].empty())
            entries.push_back({lowercase(fields[1]), id, fields[0], fields[1]});          // abbreviation
        id++;
    }
 
    deterministicShuffle(entries);
    for (const NameEntry& e : entries) insert(e);
    return true;
}


static bool hasPrefix(const string& s, const string& prefix) {
    return s.compare(0, prefix.size(), prefix) == 0;
}

void BuildingAutoComplete::startingWith(const string prefix, vector<NameEntry> &buildings, int limit) const {
    if (limit <= 0) {
        return;
    }
    startingWith(root, lowercase(prefix), buildings, limit);
}

void BuildingAutoComplete::startingWith(const BinaryTreeNode<NameEntry> *node, const string &prefix,
                                        vector<NameEntry> &buildings, int limit) const {
    if (node == nullptr || static_cast<int>(buildings.size()) >= limit) {
        return;
    }

    const string &key = node->info.key;
    bool matches = hasPrefix(key, prefix);

    if (matches || prefix < key) {
        startingWith(node->left, prefix, buildings, limit);
    }

    if (matches && static_cast<int>(buildings.size()) < limit) {
        bool alreadyAdded = false;
        for (const NameEntry &e : buildings){
            if (e.buildingId == node->info.buildingId) {
                alreadyAdded = true;
                break;
            }
        }
        if (!alreadyAdded) {
            buildings.push_back(node->info);
        }
    }

    if (matches || key < prefix) {
        startingWith(node->right, prefix, buildings, limit);
    }
}
