/*
// Mangrove Project
// Compatibility.hpp
// Description: Compatibility constraint class that represents the compatibility with other stands in a plan
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_COMPATIBILITY_HPP
#define MANGROVE_COMPATIBILITY_HPP

#include "Stand.hpp"
#include "CompatibilityChecker.hpp"

class Compatibility : public AConstraint {
public:
    explicit Compatibility();

    [[nodiscard]] const std::map<std::shared_ptr<Stand>, unsigned int>& getIncompatibleStands() const;

    void addIncompatibleStand(const std::shared_ptr<Stand>& stand, const unsigned int& distance);

    void removeIncompatibleStand(const std::shared_ptr<Stand>& stand);

    [[nodiscard]] std::shared_ptr<AChecker> getChecker() const override;

    [[nodiscard]] std::string getDataInfo() const override;

    inline static const auto checker = std::make_shared<CompatibilityChecker>();

private:
    std::map<std::shared_ptr<Stand>, unsigned int> _incompatibleStands;
};

#endif //MANGROVE_COMPATIBILITY_HPP
