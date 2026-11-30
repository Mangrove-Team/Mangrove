# Backend constraints

This document describes the backend of Mangrove application : how constraints are stored on stands, how
their rules are checked, and how to add a new constraint using the existing interfaces.

## General model

```text
Plan
├── Stands
│   ├── Transform       (created automatically for every Stand)
│   └── other constraints (Compatibility, Electricity, ...)
├── plan objects
└── Warning             (result of a check)

IConstraint ← AConstraint ← concrete constraint
IChecker    ← AChecker    ← concrete checker
```

- A `Stand` stores at most one constraint of each concrete type. Constraints are indexed by
  `std::type_index` (`typeid(T)`), and `getConstraint<T>()` retrieves an instance.
- `AConstraint` provides the name, dynamic type, a weak link to its owning stand, and a default
  empty implementation of `getDataInfo()`. A concrete constraint provides its checker and domain
  data.
- An `AChecker` knows the `Plan` it is associated with. `addStand(stand)` is the default entry
  point for checking or recalculating a rule for a stand. A checker can also expose custom methods
  for specific checks or updates when the rule needs them; for example,
  `CompatibilityChecker::removeIncompatibleStand` handles removing a specific incompatibility and
  its related warning.
- A violated rule is represented by a `Warning` added to the plan: message, checker type,
  importance (`MINOR`, `MAJOR`, `CRITICAL`, `FATAL`, etc.), and involved stands. 

## Current lifecycle

1. `Stand` creates its `Transform` constraint in `Stand::Stand`.
2. `Plan::addStand` marks the stand as placed, associates it with the plan, then sets the parent
   stand and plan on each existing constraint's checker before calling `checker->addStand(stand)`
   as the default check entry point.
3. If a constraint is added after its stand has been placed, `Stand::addConstraint<T>()` sets the
   parent stand, associates the checker with the plan, and immediately calls
   `checker->addStand(stand)` as the default check entry point.
4. When constraint data changes later, its mutator should request another check, usually with
   `checker->addStand(getParentStand())`.
5. The checker reads the required constraint data and geometry, then adds or updates the plan's
   `Warning` objects.

Stands should normally be created with `std::make_shared<Stand>(...)` before constraints are
added: `addConstraint` uses `weak_from_this()` to establish the owning-stand link.

## Adding a constraint

Suggested file layout (adapt names and data to the rule):

```text
src/Constraint/Constraint/MyRule/
    MyRule.hpp
    MyRule.cpp
src/Constraint/Checker/MyRule/
    MyRuleChecker.hpp
    MyRuleChecker.cpp
```

### 1. Model the rule data

Create a concrete class derived from `AConstraint`. It exposes the required data, sets a readable
name, and returns its checker. Mutations that can change the rule's result should rerun the check.

```cpp
#include "AConstraint.hpp"
#include "MyRuleChecker.hpp"

class MyRule : public AConstraint {
public:
    explicit MyRule(int limit);

    [[nodiscard]] int getLimit() const;
    void setLimit(int limit);
    [[nodiscard]] std::shared_ptr<AChecker> getChecker() const override;
    [[nodiscard]] std::string getDataInfo() const override;

    inline static const auto checker = std::make_shared<MyRuleChecker>();

private:
    int _limit;
};
```

Set `_name` in the constructor. In `setLimit`, update `_limit` and request a new check with
`checker->addStand(getParentStand())`. `getParentStand()` is provided by `AConstraint` as a
`protected` method. Validate inputs too, if the rule has bounds (for example, if a negative limit
is invalid).

`AConstraint::getType()` uses the dynamic type (`typeid(*this)`), so
`Stand::addConstraint<MyRule>(...)` and `getConstraint<MyRule>()` can find the constraint without
registering an additional identifier. If the stand already has a constraint of that type,
`addConstraint` returns `nullptr`; `getConstraint<T>()` also returns `nullptr` when no such
constraint exists.

### 2. Implement the checker

Derive the checker from `AChecker` and override `addStand`:

```cpp
class MyRuleChecker : public AChecker {
public:
    void addStand(const std::shared_ptr<Stand>& stand) override;
};
```

In its implementation, retrieve the data with `stand->getConstraint<MyRule>()`, then read any
other required information from the stand or `_plan`. For every violation, create a `Warning` and
call `_plan->addWarning(...)`. At minimum, set:

- a useful message;
- `typeid(MyRuleChecker)` as `Warning::type`, to identify warnings produced by this checker;
- an appropriate importance;
- every affected stand in `involvedStands`.

`addStand` is the default general-purpose check method, not the only permitted checker API. Add
custom checker methods when a rule needs a more specific operation (for example, removing a
particular incompatibility), and call them from the relevant constraint mutator. Whether the
default or a custom method is used, handle previous warnings for the affected stands so a warning
does not remain after the violation has been resolved. Avoid erasing entries while iterating over
the same collection: first collect the warnings to remove, then erase them.

### 3. Wire the constraint into the build

Add the required includes and include directories to `CMakeLists.txt`, then add both `.cpp` files
to the `Mangrove` target. The `Stand::addConstraint` and `Stand::getConstraint` templates are
defined in `src/Stand/Stand.tpp`; no per-type registration is needed.

Add the constraint like this:

```cpp
const auto stand = std::make_shared<Stand>("Stand A");
const auto rule = stand->addConstraint<MyRule>(42);
plan->addStand(stand);
```

If the stand is already in the plan, `addConstraint` now associates the checker with the plan and
triggers its initial check automatically. Subsequent changes to the constraint's data still need
to trigger the checker from the relevant mutator.
