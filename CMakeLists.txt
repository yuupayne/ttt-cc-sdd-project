cmake_minimum_required(VERSION 3.20)

project(tic_tac_toe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tic_tac_toe_core INTERFACE)
target_include_directories(tic_tac_toe_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_executable(tic_tac_toe
    src/main.cpp
)
target_link_libraries(tic_tac_toe PRIVATE tic_tac_toe_core)

include(CTest)

if(BUILD_TESTING)
    add_executable(tic_tac_toe_tests
        tests/smoke_test.cpp
    )
    target_link_libraries(tic_tac_toe_tests PRIVATE tic_tac_toe_core)

    add_test(NAME tic_tac_toe_smoke COMMAND tic_tac_toe_tests)
endif()
