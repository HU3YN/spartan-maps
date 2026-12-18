#ifndef AUTOCOMPLETE_H
#define AUTOCOMPLETE_H

#include <iostream>
#include <vector>
#include <string>
#include "binarySearchTree.h"



struct NameEntry {
    std::string key;
    int buildingId;
    std::string buildingName;
    std::string buildingAbbreviation;

    bool operator<(const NameEntry& o) const {
        return key < o.key || (key == o.key && buildingId < o.buildingId);
    }
    bool operator==(const NameEntry& o) const {
        return key == o.key && buildingId == o.buildingId;
    }
};

class BuildingAutoComplete : public BinarySearchTree<NameEntry> {
    void startingWith(const BinaryTreeNode<NameEntry> *node, const std::string &prefix,
                      std::vector<NameEntry> &buildings, int limit) const;
public:
    bool buildAutoCompleteTree(const std::string &filename);

    void startingWith(const std::string prefix, std::vector<NameEntry> &buildings, int limit) const;
};


#endif // AUTOCOMPLETE_H