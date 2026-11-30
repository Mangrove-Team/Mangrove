/*
// Mangrove Project
// Stand.hpp
// Description: Stand class that represents a stand in a plan and contains its constraints
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_STAND_HPP
#define MANGROVE_STAND_HPP

#include <map>
#include <memory>
#include <ranges>
#include <ostream>

#include "AConstraint.hpp"

class Plan;

class Stand : public std::enable_shared_from_this<Stand> {
public:
    explicit Stand(std::string name);
    ~Stand() = default;

    [[nodiscard]] bool isPlaced() const;
    [[nodiscard]] const std::string& getName() const;
    template<typename T>
    [[nodiscard]] std::shared_ptr<T> getConstraint() const;
    [[nodiscard]] const std::map<std::type_index, std::shared_ptr<AConstraint>>& getConstraints() const;

    void setIsPlaced(bool value);
    void setName(const std::string& name);
    template<typename T, typename ... Args>
    std::shared_ptr<T> addConstraint(Args&& ... args);

private:
    friend class Plan;

    bool _isPlaced;
    std::string _name;
    std::weak_ptr<Plan> _plan;
    std::map<std::type_index, std::shared_ptr<AConstraint>> _constraints;
};

inline std::ostream& operator<<(std::ostream& os, const std::shared_ptr<Stand>& stand) {
    bool first = true;

    os << stand->getName() << ":\n";
    for (const auto &constraint: stand->getConstraints() | std::views::values) {
        if (!first)
            os << ",\n";
        first = false;
        os << constraint;
    }
    os << '\n';
    return os;
}

#include "Stand.tpp"

#endif //MANGROVE_STAND_HPP
