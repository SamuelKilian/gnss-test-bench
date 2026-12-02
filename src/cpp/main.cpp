#include "test_runner.hpp"
#include "test_cases.hpp"

#include <iostream>

int main()
{
    std::cout << "Starting GNSS Software Test Bench...\n";

    run_tests();

    const bool tests_passed = run_unit_tests();

    std::cout << "\nTest bench execution completed.\n";

    return tests_passed ? 0 : 1;
}
