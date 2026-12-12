cmake_minimum_required(VERSION 3.16)
project(chess_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)          # C++20: <bit> gives us std::popcount / std::countr_zero
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Engine core as a library, so the executable and the tests share the same code.
add_library(engine
  src/core/bitboard.cpp
  src/core/board.cpp
  src/core/move.cpp
  src/movegen/attacks.cpp
  src/movegen/movegen.cpp
  src/movegen/perft.cpp
  src/eval/evaluation.cpp
  src/search/bench.cpp
  src/search/search.cpp
  src/uci/uci.cpp
)
target_include_directories(engine PUBLIC src)

add_executable(chess src/main.cpp)
target_link_libraries(chess PRIVATE engine)

enable_testing()
add_executable(test_board tests/test_board.cpp)
target_link_libraries(test_board PRIVATE engine)
add_test(NAME board COMMAND test_board)

add_executable(test_make_move tests/test_make_move.cpp)
target_link_libraries(test_make_move PRIVATE engine)
add_test(NAME make_move COMMAND test_make_move)

add_executable(test_movegen tests/test_movegen.cpp)
target_link_libraries(test_movegen PRIVATE engine)
add_test(NAME movegen COMMAND test_movegen)

add_executable(test_perft tests/test_perft.cpp)
target_link_libraries(test_perft PRIVATE engine)
add_test(NAME perft COMMAND test_perft)

add_executable(test_evaluation tests/test_evaluation.cpp)
target_link_libraries(test_evaluation PRIVATE engine)
add_test(NAME evaluation COMMAND test_evaluation)

add_executable(test_search tests/test_search.cpp)
target_link_libraries(test_search PRIVATE engine)
add_test(NAME search COMMAND test_search)

add_executable(test_uci tests/test_uci.cpp)
target_link_libraries(test_uci PRIVATE engine)
add_test(NAME uci COMMAND test_uci)

add_executable(test_attacks tests/test_attacks.cpp)
target_link_libraries(test_attacks PRIVATE engine)
add_test(NAME attacks COMMAND test_attacks)
