/*
// Mangrove Project
// Stand.hpp
// Description: Stand class that represents a stand in a plan and contains its constraints
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_STAND_TPP
#define MANGROVE_STAND_TPP

template<typename T>
std::shared_ptr<T> Stand::getConstraint() const {
    static_assert(std::is_base_of_v<AConstraint, T>, "T must be a AConstraint");

    const auto it = _constraints.find(std::type_index(typeid(T)));

    if (it == _constraints.end())
        return nullptr;
    return std::static_pointer_cast<T>(it->second);
}

template<typename T, typename... Args>
std::shared_ptr<T> Stand::addConstraint(Args &&... args) {
    static_assert(std::is_base_of_v<AConstraint, T>, "T must be a AConstraint");

    if (_constraints.contains(std::type_index(typeid(T))))
        return nullptr;

    const std::shared_ptr<T> c = std::make_shared<T>(std::forward<Args>(args)...);

    c->setParentStand(weak_from_this().lock());
    _constraints.emplace(c->getType(), c);

    if (_isPlaced) {
        if (const auto plan = _plan.lock()) {
            const auto checker = c->getChecker();
            checker->setPlan(plan);
            checker->addStand(weak_from_this().lock());
        }
    }

    return c;
}

#endif //MANGROVE_STAND_TPP
