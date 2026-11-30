/*
// Mangrove Project
// IConstraint.hpp
// Description: Interface for constraints
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_ICONSTRAINT_HPP
#define MANGROVE_ICONSTRAINT_HPP

#include <string>

#include "AChecker.hpp"

class Stand;

class IConstraint {
public:
    virtual ~IConstraint() = default;

    [[nodiscard]] virtual std::type_index getType() const = 0;
    [[nodiscard]] virtual const std::string& getName() const = 0;
    [[nodiscard]] virtual std::shared_ptr<AChecker> getChecker() const = 0;

    [[nodiscard]] virtual std::string getDataInfo() const = 0;

    virtual void setParentStand(const std::shared_ptr<Stand> &parentStand) = 0;
};

#endif //MANGROVE_ICONSTRAINT_HPP
