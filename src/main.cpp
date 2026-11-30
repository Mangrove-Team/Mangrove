/*
// Mangrove Project
// main.cpp
// Description: temporary main
// Copyright (c) Mangrove. All rights reserved.
*/

#include <ostream>

#include "Plan.hpp"
#include "Transform.hpp"
#include "Compatibility.hpp"
#include "ElectricalOutlet.hpp"

int main() {
    const auto plan = std::make_shared<Plan>();

    const auto stand1 = std::make_shared<Stand>("Stand 1");

    plan->addStand(stand1);
    std::cout << plan << std::endl;

    const auto stand2 = std::make_shared<Stand>("Stand 2");

    plan->addObject<ElectricalOutlet>(0, 0, 0, 0);
    std::cout << plan << std::endl;

    stand2->getConstraint<Transform>()->translate(100, 100);
    stand2->addConstraint<Compatibility>()->addIncompatibleStand(stand1, 100);
    plan->addStand(stand2);
    std::cout << plan << std::endl;

    stand2->getConstraint<Compatibility>()->addIncompatibleStand(stand1, 100);
    std::cout << plan << std::endl;

    stand2->getConstraint<Compatibility>()->removeIncompatibleStand(stand1);
    std::cout << plan << std::endl;
    return 0;
}
