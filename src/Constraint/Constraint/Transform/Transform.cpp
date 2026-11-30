/*
// Mangrove Project
// Transform.cpp
// Description: Transform constraint class that represents stand position and delimitation in a plan
// Copyright (c) Mangrove. All rights reserved.
*/

#include "Transform.hpp"

Transform::Transform() {
    _name = "Transform";

    bg::append(_delimitation, Point(0, 0));
    bg::append(_delimitation, Point(100, 0));
    bg::append(_delimitation, Point(100, 100));
    bg::append(_delimitation, Point(0, 100));

    bg::correct(_delimitation);
}

const Polygon &Transform::getDelimitation() const {
    return _delimitation;
}

void Transform::addPoint() {
    auto& ring = _delimitation.outer();

    const auto it = ring.end();

    const Point& p1 = *(it - 2);
    const Point& p2 = *(it - 1);

    const auto& newPoint = Point((bg::get<0>(p1) + bg::get<0>(p2)) / 2, (bg::get<1>(p1) + bg::get<1>(p2)) / 2);

    ring.insert(ring.end() - 1, newPoint);
    checker->addStand(getParentStand());
}

void Transform::translate(const int x, const int y) {
    for (auto& point: _delimitation.outer())
        point = Point(point.x() + x, point.y() + y);
    checker->addStand(getParentStand());
}

void Transform::changePoint(const int index, const int x, const int y) {
    if (index < 0 || index >= _delimitation.outer().size())
        throw std::out_of_range("Index out of range");
    _delimitation.outer()[index] = Point(x, y);
    checker->addStand(getParentStand());
}

std::shared_ptr<AChecker> Transform::getChecker() const {
    return checker;
}

std::string Transform::getDataInfo() const {
    bool first = true;
    std::string dataInfo;

    for (auto& point: _delimitation.outer()) {
        if (!first)
            dataInfo += ", ";
        first = false;
        dataInfo += "(" + std::to_string(point.x()) + ", " + std::to_string(point.y()) + ")";
    }
    return dataInfo;
}
