cmake_minimum_required(VERSION 3.16)

project(GNSS_Test_Bench
    VERSION 1.0
    LANGUAGES C CXX
)

include(CTest)

# C language configuration
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# C++ language configuration
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Header files location
include_directories(include)

# Executable and source files
add_executable(gnss_test_bench
    src/c/nmea_parser.c
    src/cpp/main.cpp
    src/cpp/gnss_simulator.cpp
    src/cpp/validator.cpp
    src/cpp/test_runner.cpp
    tests/test_cases.cpp
)

if(BUILD_TESTING)
    add_test(NAME gnss_test_bench COMMAND gnss_test_bench)
endif()

# Compiler warnings
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic")
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
endif()
