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

void run_tests()
{
    const auto test_cases = generate_test_sentences();

    int accepted = 0;
    int rejected = 0;

    std::cout << "\n=== GNSS TEST BENCH ===\n\n";

    for (const auto& test : test_cases)
    {
        GNSSData data{};

        std::cout << "[" << test.name << "] ";

        NMEAParserStatus status =
            nmea_parse_rmc(test.sentence.c_str(), &data);

        if (status != NMEA_PARSE_OK)
        {
            std::cout << "REJECTED - Parser: "
                      << parser_status_to_string(status)
                      << '\n';

            rejected++;
            continue;
        }

        std::string error_message;

        if (!validate_gnss_data(data, error_message))
        {
            std::cout << "REJECTED - Validator: "
                      << error_message << '\n';

            rejected++;
            continue;
        }

        std::cout << "ACCEPTED\n";
        accepted++;
    }

    std::cout << "\n=== TEST SUMMARY ===\n";
    std::cout << "Total: " << test_cases.size() << '\n';
    std::cout << "Accepted: " << accepted << '\n';
    std::cout << "Rejected: " << rejected << '\n';
}
