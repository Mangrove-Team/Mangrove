/*
// Mangrove Project
// AConstraint.cpp
// Description: Abstract class for constraints
// Copyright (c) Mangrove. All rights reserved.
*/

#include "AConstraint.hpp"

const std::string& AConstraint::getName() const {
    return _name;
}

std::type_index AConstraint::getType() const {
    return typeid(*this);
}

std::string AConstraint::getDataInfo() const {
    return "";
}

void AConstraint::setParentStand(const std::shared_ptr<Stand> &parentStand) {
    _parentStand = parentStand;
}

std::shared_ptr<Stand> AConstraint::getParentStand() const {
    return _parentStand.lock();
}
