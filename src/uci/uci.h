#pragma once

#include <iosfwd>

// Reads Universal Chess Interface commands line by line and answers on `output`.
// Returns after the "quit" command or when the input ends.
void run_uci_loop(std::istream& input, std::ostream& output);
