#include "uci/uci.h"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "core/board.h"
#include "movegen/movegen.h"
#include "search/search.h"

namespace {

constexpr const char* ENGINE_NAME = "chess-analysis";

std::string join(std::vector<std::string>::const_iterator first, std::vector<std::string>::const_iterator last) {
    std::string joined;
    for (auto iterator = first; iterator != last; ++iterator) {
        if (!joined.empty()) joined += ' ';
        joined += *iterator;
    }
    return joined;
}

// The text "e2e4" does not say whether the move is a capture or castling, so we find it among the legal moves.
bool play_move_from_text(Board& board, const std::string& text) {
    MoveList legal_moves;
    generate_legal_moves(board, legal_moves);
    for (Move move : legal_moves) {
        if (move.to_uci_string() == text) {
            board.make_move(move);
            return true;
        }
    }
    return false;
}

// "position startpos moves e2e4 e7e5" or "position fen <FEN> moves ..."; the "moves" part is optional.
// If anything is invalid, the current position stays unchanged.
void handle_position(Board& board, std::istringstream& arguments) {
    std::vector<std::string> tokens;
    for (std::string token; arguments >> token;) tokens.push_back(token);
    if (tokens.empty()) return;

    const auto moves_marker = std::find(tokens.begin(), tokens.end(), "moves");
    std::string fen;
    if (tokens[0] == "startpos") fen = START_FEN;
    else if (tokens[0] == "fen") fen = join(tokens.begin() + 1, moves_marker);
    else return;

    Board new_board;
    if (!new_board.set_fen(fen)) return;
    if (moves_marker != tokens.end()) {
        for (auto iterator = moves_marker + 1; iterator != tokens.end(); ++iterator) {
            if (!play_move_from_text(new_board, *iterator)) return;
        }
    }
    board = new_board;
}

// Only "go depth N" is understood so far. Without it, or with a time control, the default depth is used.
void handle_go(Board& board, std::istringstream& arguments, std::ostream& output) {
    SearchOptions options;
    for (std::string token; arguments >> token;) {
        int requested_depth = 0;
        if (token == "depth" && arguments >> requested_depth && requested_depth > 0) options.depth = requested_depth;
    }

    const SearchResult result = search(board, options);
    output << "info depth " << result.depth << " score " << format_score(result.score) << " nodes " << result.nodes
           << " time " << static_cast<std::uint64_t>(result.seconds * 1000);
    if (result.seconds > 0) output << " nps " << static_cast<std::uint64_t>(result.nodes / result.seconds);
    output << "\nbestmove " << (result.best_move == Move() ? "0000" : result.best_move.to_uci_string()) << '\n'
           << std::flush;
}

}

void run_uci_loop(std::istream& input, std::ostream& output) {
    Board board;
    board.set_fen(START_FEN);

    std::string line;
    while (std::getline(input, line)) {
        std::istringstream arguments(line);
        std::string command;
        arguments >> command;

        if (command == "uci") {
            output << "id name " << ENGINE_NAME << "\nuciok\n" << std::flush;
        } else if (command == "isready") {
            output << "readyok\n" << std::flush;
        } else if (command == "ucinewgame") {
            board.set_fen(START_FEN);
        } else if (command == "position") {
            handle_position(board, arguments);
        } else if (command == "go") {
            handle_go(board, arguments, output);
        } else if (command == "quit") {
            return;
        }
    }
}
