cmake_minimum_required(VERSION 3.22)
project(BlackJackSolverC++ LANGUAGES CXX)
enable_testing()

#name for library and location of sourcecode
add_library(blackJackSolver
    src/card.cpp
    src/deck.cpp
    src/agentParent.cpp
    )

#location of header files
target_include_directories(blackJackSolver PUBLIC include)
target_compile_features(blackJackSolver PUBLIC cxx_std_23)
target_compile_options(blackJackSolver PRIVATE -Wall -Wextra)

#google test download
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

#location of tests
add_executable(solver_tests 
    test/test_card.cpp
    test/test_deck.cpp
    test/test_agent_parent.cpp
    )

target_link_libraries(solver_tests PRIVATE blackJackSolver GTest::gtest_main)
include(GoogleTest) 
gtest_discover_tests(solver_tests)