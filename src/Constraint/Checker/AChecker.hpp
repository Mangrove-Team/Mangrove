/*
// Mangrove Project
// AChecker.hpp
// Description: Abstract class for checker
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_ACHECKER_HPP
#define MANGROVE_ACHECKER_HPP

#include "IChecker.hpp"

class AChecker : public IChecker {
public:
    void setPlan(const std::shared_ptr<Plan> &plan) override;

    void addStand(const std::shared_ptr<Stand> &stand) override;

protected:
    std::shared_ptr<Plan> _plan = nullptr;
};

#endif //MANGROVE_ACHECKER_HPP
