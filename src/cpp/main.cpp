#include "test_runner.hpp"
#include "test_cases.hpp"

#include <cstdlib>
#include <iostream>

int main()
{
    std::cout << "Starting GNSS Software Test Bench...\n";

    const bool scenarios_passed = run_tests();

    const bool tests_passed = run_unit_tests();

    std::cout << "\nTest bench execution completed.\n";

    return scenarios_passed && tests_passed
        ? EXIT_SUCCESS
        : EXIT_FAILURE;
}
