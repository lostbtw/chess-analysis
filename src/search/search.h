#pragma once

#include <cstdint>

#include "core/board.h"

// Scores are in centipawns from the point of view of the side to move.
// A mate found `ply` half-moves from the root scores MATE_SCORE - ply, so faster mates score higher.
constexpr int MATE_SCORE = 100000;
constexpr int SCORE_INFINITY = 200000;

struct SearchOptions {
    int depth = 4;
};

struct SearchResult {
    // Move() when the side to move has no legal move.
    Move best_move;
    int score = 0;
    int depth = 0;
    std::uint64_t nodes = 0;
    double seconds = 0.0;
};

SearchResult search(Board& board, const SearchOptions& options);
