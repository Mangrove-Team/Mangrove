/*
// Mangrove Project
// Object.hpp
// Description: Abstract class for object
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_OBJECT_HPP
#define MANGROVE_OBJECT_HPP

#include <memory>
#include <ostream>

#include "IObject.hpp"

class AObject : public IObject{
public:
    explicit AObject(float x, float y);

    [[nodiscard]] float getX() const;
    [[nodiscard]] float getY() const;
    [[nodiscard]] std::type_index getType() const override;
    [[nodiscard]] const std::string& getName() const override;

    void setPosition(float x, float y);

protected:
    std::string _name;

private:
    float _x;
    float _y;
    std::type_index _type;
};

inline std::ostream &operator<<(std::ostream &os, const std::shared_ptr<AObject>& obj) {
    return os << obj->getName() << " ("  << obj->getX() << ":" << obj->getY() << ")" << std::endl;
}

#endif //MANGROVE_OBJECT_HPP
