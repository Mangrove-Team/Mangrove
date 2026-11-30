/*
// Mangrove Project
// ElectricalOutlet.cpp
// Description: class for electrical outlet object
// Copyright (c) Mangrove. All rights reserved.
*/

#include "ElectricalOutlet.hpp"

ElectricalOutlet::ElectricalOutlet(const float x, const float y, const float watt, const unsigned short pinNb)
    : AObject(x, y), _watt(watt), _pinNb(pinNb) {
    _name = "Electrical Outlet";
}

float ElectricalOutlet::getWatt() const {
    return _watt;
}

unsigned short ElectricalOutlet::getPinNb() const {
    return _pinNb;
}

void ElectricalOutlet::setWatt(const float watt) {
    _watt = watt;
}
void ElectricalOutlet::setPinNb(const unsigned short pin) {
    _pinNb = pin;
}
