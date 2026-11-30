/*
// Mangrove Project
// IObject.hpp
// Description: Interface class for object
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_IOBJECT_HPP
#define MANGROVE_IOBJECT_HPP

#include <string>
#include <typeindex>

class IObject {
public:
    virtual ~IObject() = default;

    [[nodiscard]] virtual std::type_index getType() const = 0;
    [[nodiscard]] virtual const std::string& getName() const = 0;
};

#endif //MANGROVE_IOBJECT_HPP