#include <iostream>
#include <sstream>
#include <string>

#include "uci/uci.h"

static int failures = 0;

static std::string run_commands(const std::string& commands) {
    std::istringstream input(commands);
    std::ostringstream output;
    run_uci_loop(input, output);
    return output.str();
}

static void expect_contains(const std::string& commands, const std::string& expected_text) {
    const std::string output = run_commands(commands);
    if (output.find(expected_text) == std::string::npos) {
        std::cerr << "FAIL expected \"" << expected_text << "\" after:\n" << commands << "got:\n" << output << '\n';
        ++failures;
    }
}

int main() {
    expect_contains("uci\n", "uciok");
    expect_contains("isready\n", "readyok");

    expect_contains("position fen 6k1/5ppp/8/8/8/8/5PPP/R5K1 w - - 0 1\ngo depth 2\n", "bestmove a1a8");
    expect_contains("position startpos moves e2e4 e7e5 f1c4 b8c6 d1h5 g8f6\ngo depth 2\n", "bestmove h5f7");
    expect_contains("position startpos moves e2e4 e7e5 f1c4 b8c6 d1h5 g8f6\ngo depth 2\n", "score mate 1");

    expect_contains("position fen 6k1/5ppp/8/8/8/8/5PPP/R5K1 w - - 0 1\nposition startpos moves e2e5\ngo depth 2\n",
                    "bestmove a1a8");
    expect_contains("position fen 6k1/5ppp/8/8/8/8/5PPP/R5K1 w - - 0 1\nucinewgame\ngo depth 1\n", "bestmove ");

    expect_contains("position fen R5k1/5ppp/8/8/8/8/5PPP/6K1 b - - 0 1\ngo depth 3\n", "bestmove 0000");
    expect_contains("go depth 3\n", "info depth 3");
    expect_contains("go\n", "info depth 4");

    if (failures == 0) std::cout << "All UCI tests passed.\n";
    return failures == 0 ? 0 : 1;
}
