/*
// Mangrove Project
// AChecker.cpp
// Description: Abstract class for checker
// Copyright (c) Mangrove. All rights reserved.
*/

#include "AChecker.hpp"

void AChecker::setPlan(const std::shared_ptr<Plan> &plan) {
    _plan = plan;
}

void AChecker::addStand(const std::shared_ptr<Stand>&) {}
