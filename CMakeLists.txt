cmake_minimum_required(VERSION 4.2)
project(SPICE_GRRL)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include(CTest)

add_executable(SPICE_GRRL
        main.cpp
        SpiceLexer.hpp
        SpiceToken.hpp
        SpiceLexer.cpp
)

# Test lexer against very simple netlist file.
add_test(
        NAME "Basic netlist lexer test"
        COMMAND ./SPICE_GRRL ../Tests/test0.netlist
)