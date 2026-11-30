/*
// Mangrove Project
// ElectricalOutlet.hpp
// Description: class for electrical outlet object
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_ELECTRICALOUTLET_HPP
#define MANGROVE_ELECTRICALOUTLET_HPP

#include "AObject.hpp"

class ElectricalOutlet : public AObject {
public:
    ElectricalOutlet(float x, float y, float watt, unsigned short pin);

    [[nodiscard]] float getWatt() const;
    [[nodiscard]] unsigned short getPinNb() const;

    void setWatt(float watt);
    void setPinNb(unsigned short pin);

private:
    float _watt;
    unsigned short _pinNb;
};

#endif //MANGROVE_ELECTRICALOUTLET_HPP
