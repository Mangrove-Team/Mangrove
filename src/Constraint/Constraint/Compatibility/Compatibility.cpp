/*
// Mangrove Project
// Compatibility.cpp
// Description: Compatibility constraint class that represents the compatibility with other stands in a plan
// Copyright (c) Mangrove. All rights reserved.
*/

#include "Compatibility.hpp"

Compatibility::Compatibility() {
    _name = "Compatibility";
}

const std::map<std::shared_ptr<Stand>, unsigned int>& Compatibility::getIncompatibleStands() const {
    return _incompatibleStands;
}

void Compatibility::addIncompatibleStand(const std::shared_ptr<Stand>& stand, const unsigned int& distance) {
    if (_incompatibleStands.contains(stand))
        return;
    _incompatibleStands.insert({stand, distance});
    checker->addStand(getParentStand());
}

void Compatibility::removeIncompatibleStand(const std::shared_ptr<Stand>& stand) {
    _incompatibleStands.erase(stand);
    checker->removeIncompatibleStand(getParentStand(), stand);
}

std::shared_ptr<AChecker> Compatibility::getChecker() const {
    return checker;
}

std::string Compatibility::getDataInfo() const {
    bool first = true;
    std::string dataInfo;

    for (const auto& [stands, distance]: _incompatibleStands) {
        if (!first)
            dataInfo += ", ";
        first = false;
        dataInfo += stands->getName() + ": " + std::to_string(distance) + "cm";
    }
    return dataInfo;
}
