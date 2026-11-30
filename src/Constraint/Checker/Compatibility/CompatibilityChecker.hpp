/*
// Mangrove Project
// CompatibilityChecker.hpp
// Description: CompatibilityChecker class use to check if stand is compatible to near stands
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_COMPATIBILITYCHECKER_HPP
#define MANGROVE_COMPATIBILITYCHECKER_HPP

#include "AChecker.hpp"

class CompatibilityChecker : public AChecker {
public:
    void addStand(const std::shared_ptr<Stand>& stand) override;

    void removeIncompatibleStand(const std::shared_ptr<Stand>& stand, const std::shared_ptr<Stand>& removedStand) const;
};

#endif //MANGROVE_COMPATIBILITYCHECKER_HPP
