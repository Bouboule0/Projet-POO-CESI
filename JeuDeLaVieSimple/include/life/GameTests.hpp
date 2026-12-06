#pragma once

#include "life/Grid.hpp"

#include <cstddef>
#include <iosfwd>

namespace life {

[[nodiscard]] bool testGridAfterIterations(const Grid& initial,
                                           const Grid& expected,
                                           std::size_t iterations);
[[nodiscard]] bool runGameTests(std::ostream& output);

} // namespace life
