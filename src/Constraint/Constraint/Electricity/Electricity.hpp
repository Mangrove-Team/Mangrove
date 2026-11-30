/*
// Mangrove Project
// Electricity.hpp
// Description: Electricity constraint class that represents the electricity consumption of a stand
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_ELECTRICITY_HPP
#define MANGROVE_ELECTRICITY_HPP

#include <ostream>

#include "AConstraint.hpp"
#include "ElectricityChecker.hpp"

class ElectricityChecker;

class Electricity : public AConstraint {
public:
    explicit Electricity(float watt = 10.0f);

    [[nodiscard]] float getWatt() const;

    [[nodiscard]] std::shared_ptr<AChecker> getChecker() const override;

    [[nodiscard]] std::string getDataInfo() const override;

    inline const static auto checker = std::make_shared<ElectricityChecker>();

private:
    float _watt;
};

#endif //MANGROVE_ELECTRICITY_HPP
