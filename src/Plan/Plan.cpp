/*
// Mangrove Project
// Plan.cpp
// Description: Plan class that represents a collection of stands and their constraints
// Copyright (c) Mangrove. All rights reserved.
*/

#include "Plan.hpp"

const std::vector<std::shared_ptr<Stand>>& Plan::getStands() const {
    return _stands;
}

const std::vector<std::shared_ptr<Warning> > &Plan::getWarnings() const {
    return _warnings;
}

void Plan::addStand(const std::shared_ptr<Stand>& stand) {
    const auto self = weak_from_this().lock();

    stand->setIsPlaced(true);
    stand->_plan = self;
    _stands.push_back(stand);

    for (const auto &constraint: stand->getConstraints() | std::views::values) {
        constraint->setParentStand(stand);
        constraint->getChecker()->setPlan(self);
        constraint->getChecker()->addStand(stand);
    }
}

void Plan::addWarning(const std::shared_ptr<Warning> &warning) {
    _warnings.push_back(warning);
}

const std::vector<std::shared_ptr<AObject>>& Plan::getObjects() const {
    return _objects;
}

void Plan::removeStand(const std::shared_ptr<Stand> &stand) {
    std::erase(_stands, stand);

    for (const auto& warning: _warnings)
        if (const auto& involvedStand = warning->involvedStands; std::ranges::find(involvedStand, stand) != involvedStand.end())
            removeWarning(warning);
}

void Plan::removeWarning(const std::shared_ptr<Warning> &warning) {
    std::erase(_warnings, warning);
}
