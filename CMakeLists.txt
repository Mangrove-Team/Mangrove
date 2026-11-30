cmake_minimum_required(VERSION 3.21)

project(Mangrove)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml Svg)
include(InstallRequiredSystemLibraries)
qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

add_executable(
        Mangrove
        src/main.cpp
        src/Plan/Plan.cpp
        src/Stand/Stand.cpp
        src/Plan/Object/AObject.cpp
        src/Constraint/Checker/AChecker.cpp
        src/Constraint/Constraint/AConstraint.cpp
        src/Constraint/Constraint/Transform/Transform.cpp
        src/Constraint/Constraint/Electricity/Electricity.cpp
        src/Plan/Object/ElectricalOutlet/ElectricalOutlet.cpp
        src/Constraint/Checker/Transform/TransformChecker.cpp
        src/Constraint/Constraint/Compatibility/Compatibility.cpp
        src/Constraint/Checker/Electricity/ElectricityChecker.cpp
        src/Constraint/Checker/Compatibility/CompatibilityChecker.cpp)

target_include_directories(Mangrove PRIVATE
        src/Plan
        src/Stand
        src/Constraint
        src/Plan/Object
        src/Constraint/Checker
        src/Constraint/Constraint
        src/Plan/Object/ElectricalOutlet
        src/Constraint/Checker/Transform
        src/Constraint/Checker/Electricity
        src/Constraint/Constraint/Transform
        src/Constraint/Checker/Compatibility
        src/Constraint/Constraint/Electricity
        src/Constraint/Constraint/Compatibility
)