#include "uci/uci.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "core/board.h"
#include "movegen/movegen.h"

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
        } else if (command == "quit") {
            return;
        }
    }
}
