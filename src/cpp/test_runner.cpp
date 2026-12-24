#include "test_runner.hpp"

#include "gnss_simulator.hpp"
#include "validator.hpp"
#include "nmea_parser.h"

#include <iostream>
#include <string>

static const char* parser_status_to_string(NMEAParserStatus status)
{
    switch (status)
    {
        case NMEA_PARSE_OK:
            return "OK";

        case NMEA_PARSE_INVALID_ARGUMENT:
            return "Invalid argument";

        case NMEA_PARSE_INVALID_FORMAT:
            return "Invalid format";

        case NMEA_PARSE_INVALID_CHECKSUM:
            return "Invalid checksum";

        default:
            return "Unknown error";
    }
}

bool run_tests()
{
    const auto test_cases = generate_test_sentences();

    int passed = 0;
    int failed = 0;

    std::cout << "\n=== GNSS TEST BENCH ===\n\n";

    for (const auto& test : test_cases)
    {
        GNSSData data{};
        bool accepted = false;
        std::string result_detail;

        std::cout << "[" << test.name << "] ";

        NMEAParserStatus status =
            nmea_parse_rmc(test.sentence.c_str(), &data);

        if (status != NMEA_PARSE_OK)
        {
            result_detail = std::string("Parser: ") +
                            parser_status_to_string(status);
        }
        else
        {
            std::string error_message;

            if (!validate_gnss_data(data, error_message))
                result_detail = "Validator: " + error_message;
            else
                accepted = true;
        }

        const bool expected_accepted =
            test.expected_result == ScenarioExpectation::Accepted;
        const bool scenario_passed = accepted == expected_accepted;

        if (accepted)
            std::cout << "ACCEPTED";
        else
            std::cout << "REJECTED - " << result_detail;

        if (scenario_passed)
        {
            std::cout << " - PASS\n";
            passed++;
        }
        else
        {
            std::cout << " - FAIL (expected "
                      << (expected_accepted ? "ACCEPTED" : "REJECTED")
                      << ")\n";
            failed++;
        }
    }

    std::cout << "\n=== TEST SUMMARY ===\n";
    std::cout << "Total: " << test_cases.size() << '\n';
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0;
}
