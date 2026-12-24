# GNSS Software Test Bench

A lightweight C/C++ software test bench for GNSS data simulation, NMEA 0183 parsing, and automated validation.

## Overview

The GNSS Software Test Bench is a modular software project designed to simulate GNSS navigation messages, parse NMEA 0183 sentences, and validate extracted positioning data.

The project currently focuses on RMC (Recommended Minimum Navigation Information) messages and provides simulated test scenarios to evaluate parser and validation behavior without requiring physical GNSS hardware.

## Features

- **NMEA 0183 Simulation:** Generate synthetic RMC navigation sentences.
- **NMEA Parser:** Parse RMC messages and extract latitude, longitude, speed, and course.
- **Checksum Verification:** Validate NMEA sentence integrity using XOR checksums.
- **GNSS Data Validation:** Check geographic boundaries, speed, course, and data validity.
- **Automated Testing:** Execute unit tests covering valid inputs, invalid data, and edge cases.
- **Modular Architecture:** Separate simulation, parsing, validation, and test execution components.

## Architecture

```text
                GNSS Simulator
                      |
                      v
              NMEA 0183 Sentences
                      |
                      v
               NMEA Parser (C)
                      |
                      v
                 GNSSData
                      |
                      v
              GNSS Validator (C++)
                      |
                      v
               Test Results
```

The project combines C and C++ to separate low-level message parsing from higher-level simulation, validation, and test orchestration.

## Technologies

| Category | Technologies |
|---|---|
| Programming Languages | C11, C++17 |
| Build System | CMake |
| Compiler | GCC / G++ |
| Protocol | NMEA 0183 |
| Version Control | Git, GitHub |

## Project Structure

```text
gnss-test-bench/
├── CMakeLists.txt
├── include/
│   ├── gnss_data.h
│   ├── nmea_parser.h
│   ├── gnss_simulator.hpp
│   ├── validator.hpp
│   ├── test_runner.hpp
│   └── test_cases.hpp
├── src/
│   ├── c/
│   │   └── nmea_parser.c
│   └── cpp/
│       ├── main.cpp
│       ├── gnss_simulator.cpp
│       ├── validator.cpp
│       └── test_runner.cpp
├── tests/
│   └── test_cases.cpp
└── docs/
    └── architecture.md
```

## Getting Started

### Prerequisites

- GCC and G++ with C11 and C++17 support
- CMake 3.16 or later
- Linux or WSL2 environment

### Build

Clone the repository:

```bash
git clone https://github.com/SamuelKilian/gnss-test-bench.git
cd gnss-test-bench
```

Configure the project:

```bash
cmake -S . -B build
```

Compile:

```bash
cmake --build build
```

### Run

```bash
./build/gnss_test_bench
```

## Testing

The project includes two levels of testing:

**Simulation scenarios**
- Valid GNSS data
- Invalid latitude
- Negative speed
- Invalid checksum
- Missing data
- Invalid GNSS status

**Unit tests**

The unit tests independently verify parser and validator behavior, including invalid coordinates, negative speed, NaN values, infinite values, and boundary conditions.

Run the executable to display the test results and summary.

## Project Scope

This is a software-only simulation and validation environment. It currently uses synthetic NMEA messages rather than live satellite signals or physical GNSS receivers.

The architecture is designed to support future extensions, including additional NMEA message types and alternative GNSS data sources.


[GitHub](https://github.com/SamuelKilian)