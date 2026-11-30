/*
// Mangrove Project
// Object.cpp
// Description: Abstract class for object
// Copyright (c) Mangrove. All rights reserved.
*/

#include "AObject.hpp"

AObject::AObject(const float x, const float y)
    : _x(x), _y(y), _type({typeid(*this)}) {}

float AObject::getX() const {
    return _x;
}
float AObject::getY() const {
    return _y;
}

std::type_index AObject::getType() const {
    return _type;
}

const std::string& AObject::getName() const {
    return _name;
}

void AObject::setPosition(const float x, const float y) {
    _x = x;
    _y = y;
}
