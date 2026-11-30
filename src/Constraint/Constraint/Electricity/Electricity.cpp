/*
// Mangrove Project
// Electricity.cpp
// Description: Electricity constraint class that represents the electricity consumption of a stand
// Copyright (c) Mangrove. All rights reserved.
*/

#include "Electricity.hpp"

Electricity::Electricity(const float watt): _watt(watt) {
    _name = "Electricity";
}

float Electricity::getWatt() const {
    return _watt;
}

std::shared_ptr<AChecker> Electricity::getChecker() const {
    return checker;
}

std::string Electricity::getDataInfo() const {
    return std::to_string(_watt) + "W";
}
