/*
// Mangrove Project
// IChecker.hpp
// Description: Interface class for checker
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_ICHECKER_HPP
#define MANGROVE_ICHECKER_HPP

#include <memory>
#include <string>
#include <vector>
#include <typeindex>

class Plan;
class Stand;

enum class WarningImportance {
    NONE = 0,
    MINOR = 1,
    MAJOR = 2,
    CRITICAL = 3,
    FATAL = 4,
};

struct Warning {
    std::string message;
    std::type_index type;
    WarningImportance importance = WarningImportance::NONE;
    std::vector<std::shared_ptr<Stand>> involvedStands;
};

class IChecker {
public:
    virtual ~IChecker() = default;

    virtual void setPlan(const std::shared_ptr<Plan> &plan) = 0;

    virtual void addStand(const std::shared_ptr<Stand>& stand) = 0;
};

#endif //MANGROVE_ICHECKER_HPP