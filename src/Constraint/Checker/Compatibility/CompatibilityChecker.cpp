/*
// Mangrove Project
// CompatibilityChecker.cpp
// Description: CompatibilityChecker class use to check if stand is compatible to near stands
// Copyright (c) Mangrove. All rights reserved.
*/

#include "Plan.hpp"
#include "Transform.hpp"
#include "Compatibility.hpp"
#include "CompatibilityChecker.hpp"

static std::shared_ptr<Warning> checkBetweenToStand(const std::map<std::shared_ptr<Stand>, unsigned int>& incompatibleStands, const Polygon& delimitation, const std::shared_ptr<Stand>& stand) {
    const auto transform = stand->getConstraint<Transform>();

    if (incompatibleStands.contains(stand) && boost::geometry::distance(delimitation, transform->getDelimitation()) < incompatibleStands.at(stand)) {
        Warning warning = {.message = "Stand close to an incompatible Stand", .type = typeid(CompatibilityChecker), .importance = WarningImportance::MAJOR};
        return std::make_shared<Warning>(warning);
    }
    return nullptr;
}

void CompatibilityChecker::addStand(const std::shared_ptr<Stand>& stand) {
    if (!stand || !stand->isPlaced())
        return;
    const auto& compatibility = stand->getConstraint<Compatibility>();
    const auto& delimitation = stand->getConstraint<Transform>()->getDelimitation();
    const auto& incompatibleStands = compatibility->getIncompatibleStands();

    for (const auto& other : _plan->getStands()) {
        if (other == stand)
            continue;
        if (auto warning = checkBetweenToStand(incompatibleStands, delimitation, other); warning != nullptr) {
            warning->involvedStands = {other, stand};
            _plan->addWarning(warning);
        }
    }
}

void CompatibilityChecker::removeIncompatibleStand(const std::shared_ptr<Stand>& stand, const std::shared_ptr<Stand>& removedStand) const {
    if (_plan == nullptr)
        return;

    const auto& type = std::type_index(typeid(CompatibilityChecker));

    for (const auto& warning : _plan->getWarnings())
        if (warning->type == type)
            if (const auto& stands = warning->involvedStands; std::ranges::contains(stands, stand) && std::ranges::contains(stands, removedStand))
                _plan->removeWarning(warning);
}
