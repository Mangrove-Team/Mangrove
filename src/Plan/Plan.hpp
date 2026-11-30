/*
// Mangrove Project
// Plan.hpp
// Description: Plan class that represents a collection of stands and their constraints
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_PLAN_HPP
#define MANGROVE_PLAN_HPP

#include <memory>
#include <vector>

#include "Stand.hpp"
#include "AObject.hpp"

class AChecker;

class Plan : public std::enable_shared_from_this<Plan> {
public:
    Plan() = default;
    ~Plan() = default;

    template<typename T>
    [[nodiscard]] std::vector<std::shared_ptr<T>> getConstraints() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Stand>>& getStands() const;
    [[nodiscard]] const std::vector<std::shared_ptr<Warning>>& getWarnings() const;
    template<typename T>
    [[nodiscard]] std::vector<std::shared_ptr<Stand>> getStandsByConstraint() const;

    template<typename T>
    [[nodiscard]] const std::vector<std::shared_ptr<AObject>>& getObjects() const;
    [[nodiscard]] const std::vector<std::shared_ptr<AObject>>& getObjects() const;

    void addStand(const std::shared_ptr<Stand>& stand);
    void addWarning(const std::shared_ptr<Warning>& warning);

    template<typename T, typename ... Args>
    void addObject(Args&& ... args);

    void removeStand(const std::shared_ptr<Stand>& stand);
    void removeWarning(const std::shared_ptr<Warning>& warning);

private:
    std::vector<std::shared_ptr<Stand>> _stands;
    std::vector<std::shared_ptr<AObject>> _objects;
    std::vector<std::shared_ptr<Warning>> _warnings;
    std::vector<std::shared_ptr<AChecker>> _checkers;
};

inline std::ostream &operator<<(std::ostream &os, const WarningImportance type) {
    switch (type) {
        case WarningImportance::NONE:
            return os << "NONE";
        case WarningImportance::MINOR:
            return os << "MINOR";
        case WarningImportance::MAJOR:
            return os << "MAJOR";
        case WarningImportance::CRITICAL:
            return os << "CRITICAL";
        case WarningImportance::FATAL:
            return os << "FATAL";
        default:
            return os << "UNKNOWN";
    }
}

inline std::ostream &operator<<(std::ostream &os, const std::shared_ptr<Warning>& warning) {
    bool first = true;
    os << "IMPORTANCE: " << warning->importance << "\nINVOLVED STANDS: ";
    for (const auto& stand: warning->involvedStands) {
        if (!first)
            os << ", ";
        first = false;
        os << stand->getName();
    }
    return os << "\nMESSAGE: " << warning->message << "\n";
}

inline std::ostream &operator<<(std::ostream &os, const std::vector<std::shared_ptr<Warning>>& warnings) {
    if (warnings.empty())
        return os << "No Warnings\n";
    for (const auto& warning: warnings)
        os << warning << "\n";
    return os;
}

inline std::ostream &operator<<(std::ostream &os, const std::shared_ptr<Plan>& plan) {
    os << "------------------Plan------------------\n";

    bool first = true;

    for (const auto &stand: plan->getStands()) {
        if (!first)
            os << "\n";
        first = false;
        os << stand;
    }

    os << "\nObjects :\n";

    first = true;

    for (const auto& object : plan->getObjects()) {
        if (!first)
            os << "\n";
        first = false;
        os << object;
    }

    os << "\nWarnings :\n";

    first = true;

    for (const auto& warning : plan->getWarnings()) {
        if (!first)
            os << "\n";
        first = false;
        os << warning;
    }

    return os << "----------------------------------------\n";;
}

#include "Plan.tpp"

#endif //MANGROVE_PLAN_HPP
