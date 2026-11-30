/*
// Mangrove Project
// TransformChecker.hpp
// Description: TransformChecker class use to check if stands overlap
// Copyright (c) Mangrove. All rights reserved.
*/

#ifndef MANGROVE_TRANSFORMCHECKER_HPP
#define MANGROVE_TRANSFORMCHECKER_HPP

#include <boost/geometry.hpp>

#include "AChecker.hpp"

namespace bg = boost::geometry;
namespace bgi = boost::geometry::index;

using Point = bg::model::d2::point_xy<int>;
using Polygon = bg::model::polygon<Point>;

using Box = bg::model::box<Point>;

using RTreeValue = std::pair<Box, std::shared_ptr<Stand>>;
using RTree = bgi::rtree<RTreeValue, bgi::quadratic<16>>;

class TransformChecker : public AChecker {
public:
     void addStand(const std::shared_ptr<Stand>& stand) override;

private:
     void checkStand(const std::shared_ptr<Stand>& stand, const Polygon& delimitation, Box box) const;

     RTree _tree;
     std::unordered_map<std::shared_ptr<Stand>, Polygon> _stands;
};

#endif //MANGROVE_TRANSFORMCHECKER_HPP
