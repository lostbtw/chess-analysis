#include "search/search.h"

#include <chrono>
#include <string>

#include "eval/evaluation.h"
#include "movegen/movegen.h"

namespace {

struct SearchContext {
    std::uint64_t nodes = 0;
};

bool is_in_check(const Board& board) {
    const Color side = board.side_to_move();
    return board.is_square_attacked(board.king_square(side), ~side);
}

int negamax(Board& board, int depth, int alpha, int beta, int ply, SearchContext& context) {
    ++context.nodes;
    if (depth == 0) return evaluate(board);

    MoveList moves;
    generate_legal_moves(board, moves);
    if (moves.size() == 0) return is_in_check(board) ? -MATE_SCORE + ply : 0;

    for (Move move : moves) {
        board.make_move(move);
        const int score = -negamax(board, depth - 1, -beta, -alpha, ply + 1, context);
        board.unmake_move();

        if (score >= beta) return beta;
        if (score > alpha) alpha = score;
    }
    return alpha;
}

}

SearchResult search(Board& board, const SearchOptions& options) {
    const auto start_time = std::chrono::steady_clock::now();

    SearchResult result;
    result.depth = options.depth;
    SearchContext context;
    ++context.nodes;

    MoveList moves;
    generate_legal_moves(board, moves);
    if (moves.size() == 0) {
        result.score = is_in_check(board) ? -MATE_SCORE : 0;
    } else {
        int alpha = -SCORE_INFINITY;
        for (Move move : moves) {
            board.make_move(move);
            const int score = -negamax(board, options.depth - 1, -SCORE_INFINITY, -alpha, 1, context);
            board.unmake_move();

            if (score > alpha) {
                alpha = score;
                result.best_move = move;
            }
        }
        result.score = alpha;
    }

    result.nodes = context.nodes;
    result.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start_time).count();
    return result;
}

std::string format_score(int score) {
    if (score >= MATE_SCORE - 1000) return "mate " + std::to_string((MATE_SCORE - score + 1) / 2);
    if (score <= -MATE_SCORE + 1000) return "mate -" + std::to_string((MATE_SCORE + score + 1) / 2);
    return "cp " + std::to_string(score);
}
