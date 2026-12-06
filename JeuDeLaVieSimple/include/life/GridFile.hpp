#pragma once

#include "life/Grid.hpp"

#include <filesystem>

namespace life {

// Reads and writes the plain-text grid format used by the assignment.
class GridFile {
public:
    [[nodiscard]] static Grid load(const std::filesystem::path& path);
    static void save(const Grid& grid, const std::filesystem::path& path);
};

} // namespace life
