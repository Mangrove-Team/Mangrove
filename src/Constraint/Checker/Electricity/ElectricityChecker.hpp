/*
// Mangrove Project
// ElectricityChecker.hpp
// Description: ElectricityChecker class use to check electricity in the plan
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_ELECTRICITYCHECKER_HPP
#define MANGROVE_ELECTRICITYCHECKER_HPP

#include "AChecker.hpp"

class ElectricityChecker : public AChecker {
public:
    void addStand(const std::shared_ptr<Stand>& stand) override;
};

#endif //MANGROVE_ELECTRICITYCHECKER_HPP
