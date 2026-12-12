#pragma once

#include <cstdint>
#include <iosfwd>

#include "search/search.h"

struct BenchResult {
    std::uint64_t nodes = 0;
    double seconds = 0.0;
};

// Searches a fixed set of positions and prints one line per position.
// The node count does not depend on the machine, so it is the main number for comparing two versions.
BenchResult run_bench(const SearchOptions& options, std::ostream& output);
