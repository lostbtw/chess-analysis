#include <algorithm>
#include <iostream>
#include <string>

#include "eval/evaluation.h"
#include "movegen/movegen.h"
#include "search/search.h"

static int failures = 0;

static void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL " << message << '\n';
        ++failures;
    }
}

static Board board_from(const std::string& fen) {
    Board board;
    if (!board.set_fen(fen)) {
        std::cerr << "FAIL bad test FEN: " << fen << '\n';
        ++failures;
    }
    return board;
}

// Reference implementation without pruning: looks at every move, so it is slow but obviously correct.
static int plain_minimax(Board& board, int depth, int ply) {
    if (depth == 0) return evaluate(board);

    MoveList moves;
    generate_legal_moves(board, moves);
    if (moves.size() == 0) {
        const Color side = board.side_to_move();
        const bool in_check = board.is_square_attacked(board.king_square(side), ~side);
        return in_check ? -MATE_SCORE + ply : 0;
    }

    int best_score = -SCORE_INFINITY;
    for (Move move : moves) {
        board.make_move(move);
        best_score = std::max(best_score, -plain_minimax(board, depth - 1, ply + 1));
        board.unmake_move();
    }
    return best_score;
}

static void check_matches_plain_minimax(const std::string& fen, int depth) {
    Board board = board_from(fen);
    const SearchResult result = search(board, {depth});
    const int expected_score = plain_minimax(board, depth, 0);
    expect(result.score == expected_score, "alpha-beta score differs from plain minimax: " + fen + " depth " +
                                               std::to_string(depth) + ", expected " + std::to_string(expected_score) +
                                               ", got " + std::to_string(result.score));
    expect(board.fen() == fen, "board changed by search: " + fen);
}

static void check_finds_mate_in_one() {
    Board board = board_from("6k1/5ppp/8/8/8/8/5PPP/R5K1 w - - 0 1");
    const SearchResult result = search(board, {2});
    expect(result.best_move.to_uci_string() == "a1a8", "mate in one: expected a1a8, got " + result.best_move.to_uci_string());
    expect(result.score == MATE_SCORE - 1, "mate in one: wrong score " + std::to_string(result.score));
}

static void check_finds_mate_in_two() {
    Board board = board_from("7k/8/5K2/8/8/8/8/6R1 w - - 0 1");
    const SearchResult result = search(board, {4});
    expect(result.score == MATE_SCORE - 3, "mate in two: wrong score " + std::to_string(result.score));
}

static void check_prefers_faster_mate() {
    Board board = board_from("6k1/5ppp/8/8/8/8/5PPP/R5K1 w - - 0 1");
    const int score_at_depth_two = search(board, {2}).score;
    const int score_at_depth_four = search(board, {4}).score;
    expect(score_at_depth_two == score_at_depth_four, "deeper search must not change the score of the fastest mate");
}

static void check_recognizes_being_mated() {
    Board board = board_from("R5k1/5ppp/8/8/8/8/5PPP/6K1 b - - 0 1");
    const SearchResult result = search(board, {3});
    expect(result.score == -MATE_SCORE, "checkmated side: wrong score " + std::to_string(result.score));
    expect(result.best_move == Move(), "checkmated side must have no best move");
}

static void check_stalemate_is_draw() {
    Board board = board_from("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1");
    const SearchResult result = search(board, {3});
    expect(result.score == 0, "stalemate: wrong score " + std::to_string(result.score));
}

static void check_wins_free_queen() {
    Board board = board_from("4k3/8/8/3q4/8/8/8/3QK3 w - - 0 1");
    const SearchResult result = search(board, {2});
    expect(result.best_move.to_uci_string() == "d1d5", "free queen: expected d1d5, got " + result.best_move.to_uci_string());
}

static void check_prunes_nodes() {
    Board board = board_from(START_FEN);
    const SearchResult result = search(board, {4});
    expect(result.nodes < 206604, "alpha-beta should visit fewer nodes than the 206604 of plain minimax at depth 4");
}

int main() {
    check_finds_mate_in_one();
    check_finds_mate_in_two();
    check_prefers_faster_mate();
    check_recognizes_being_mated();
    check_stalemate_is_draw();
    check_wins_free_queen();
    check_prunes_nodes();

    check_matches_plain_minimax(START_FEN, 3);
    check_matches_plain_minimax("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1", 3);
    check_matches_plain_minimax("8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1", 4);
    check_matches_plain_minimax("r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1", 3);
    check_matches_plain_minimax("rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8", 3);

    if (failures == 0) std::cout << "All search tests passed.\n";
    return failures == 0 ? 0 : 1;
}
