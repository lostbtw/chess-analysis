# chess-analysis

A chess engine in C++ with an interpretable evaluation: every score is split into named terms, so you can see why a position is good or bad.

Engineering thesis project, Lodz University of Technology.

## Features

- Bitboard board representation, FEN input and output
- Legal move generation, checked with perft against reference node counts
- Evaluation as a sum of named terms (material, piece-square tables)
- Browser board viewer that shows the evaluation breakdown and legal moves

## Build

Requires a C++20 compiler and CMake. Ninja is optional.

```
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build
```

## Usage

```
chess [FEN]               print the position
chess perft DEPTH [FEN]   count nodes, split by first move
chess eval [FEN]          evaluation split into terms, as JSON
```

Example:

```
> chess eval
{"fen": "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", "side_to_move": "white", ...,
 "terms": [{"name": "material", "value": 0}, {"name": "piece_square_tables", "value": 0}], "total": 0, ...}
```

Scores are in centipawns (100 = one pawn) from White's point of view.

## Board viewer

```
python tools/board_viewer/server.py
```

Then open http://localhost:8000. A position can be passed as `?fen=...`. The page needs internet access to load the chessground library.
