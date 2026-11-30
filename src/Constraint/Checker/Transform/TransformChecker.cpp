/*
// Mangrove Project
// TransformChecker.cpp
// Description: TransformChecker class use to check if stands overlap
// Copyright (c) Mangrove. All rights reserved.
*/

#include "Plan.hpp"
#include "Transform.hpp"
#include "TransformChecker.hpp"

static bool hasSurfaceOverlap(const Polygon& a, const Polygon& b) {
    return bg::overlaps(a, b) || bg::within(a, b) || bg::within(b, a);
}

void TransformChecker::checkStand(const std::shared_ptr<Stand>& stand, const Polygon& delimitation, const Box box) const {
    std::vector<RTreeValue> candidates;

    for (const auto& warnings = _plan->getWarnings(); const auto& warning : warnings)
        if (warning->type == typeid(TransformChecker))
            if (const auto& involvedStand = warning->involvedStands; std::ranges::find(involvedStand, stand) != involvedStand.end())
                _plan->removeWarning(warning);

    _tree.query(bgi::intersects(box), std::back_inserter(candidates));

    for (const auto &val: candidates | std::views::values) {
        if (stand != val && hasSurfaceOverlap(delimitation, _stands.at(val))) {
            const auto& warning = std::make_shared<Warning>(
                Warning {
                    .message = "Stands overlap",
                    .type = std::type_index(typeid(TransformChecker)),
                    .importance = WarningImportance::FATAL,
                    .involvedStands = {stand, val}
                });
            _plan->addWarning(warning);
        }
    }
}

void TransformChecker::addStand(const std::shared_ptr<Stand>& stand) {
    if (!stand || !stand->isPlaced())
        return;

    Box box;
    const auto& delimitation = stand->getConstraint<Transform>()->getDelimitation();

    bg::envelope(delimitation, box);

    if (_stands.contains(stand)) {
        Box oldBox;

        bg::envelope(_stands[stand], oldBox);
        _tree.remove({oldBox, stand});
        _stands[stand] = delimitation;
    } else
        _stands.emplace(stand, delimitation);
    _tree.insert({box, stand});
    checkStand(stand, delimitation, box);
}
