/*
// Mangrove Project
// Plan.tpp
// Description: Plan class that represents a collection of stands and their constraints
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_PLAN_TPP
#define MANGROVE_PLAN_TPP

template<typename T>
std::vector<std::shared_ptr<Stand>> Plan::getStandsByConstraint() const {
    std::vector<std::shared_ptr<Stand>> stands;
    const auto type = std::type_index(typeid(T));

    for (const auto& stand : _stands)
        if (stand->getConstraints().contains(type))
            stands.push_back(stand);
    return stands;
}

template<typename T>
std::vector<std::shared_ptr<T>> Plan::getConstraints() const {
    std::vector<std::shared_ptr<T>> constraints;

    const auto type = std::type_index(typeid(T));

    for (const auto& stand : _stands)
        if (stand->getConstraints().contains(type))
            constraints.push_back(stand->getConstraint<T>());
    return constraints;
}

template<typename T, typename ... Args>
void Plan::addObject(Args&& ... args) {
    static_assert(std::is_base_of_v<AObject, T>, "T must be a AObject");
    const std::shared_ptr<AObject> c = std::make_shared<T>(std::forward<Args>(args)...);
    _objects.push_back(c);
}

template<typename T>
const std::vector<std::shared_ptr<AObject>>& Plan::getObjects() const {
    std::vector<std::shared_ptr<AObject>> objects;

    const auto type = std::type_index(typeid(T));

    for (const auto& object : _objects)
        if (object->getType() == type)
            objects.push_back(object);
    return objects;
}

#endif //MANGROVE_PLAN_TPP
