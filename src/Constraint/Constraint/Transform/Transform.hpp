/*
// Mangrove Project
// Transform.hpp
// Description: Transform constraint class that represents stand position and delimitation in a plan
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_TRANSFORM_HPP
#define MANGROVE_TRANSFORM_HPP

#include "AConstraint.hpp"
#include "TransformChecker.hpp"

class Transform : public AConstraint {
public:
    explicit Transform();
    ~Transform() override = default;

    [[nodiscard]] const Polygon& getDelimitation() const;

    void addPoint();
    void translate(int x, int y);
    void changePoint(int index, int x, int y);

    [[nodiscard]] std::shared_ptr<AChecker> getChecker() const override;

    [[nodiscard]] std::string getDataInfo() const override;

    inline static const auto checker = std::make_shared<TransformChecker>();

private:
    Polygon _delimitation;
};

#endif //MANGROVE_TRANSFORM_HPP
