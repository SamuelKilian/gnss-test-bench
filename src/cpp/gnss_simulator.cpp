#include "gnss_simulator.hpp"

#include <cstdio>
#include <string>
#include <vector>

static unsigned char calculate_checksum(const std::string& payload)
{
    unsigned char checksum = 0;

    for (unsigned char c : payload)
        checksum ^= c;

    return checksum;
}

static std::string build_sentence(const std::string& payload)
{
    char checksum[3];

    std::snprintf(
        checksum,
        sizeof(checksum),
        "%02X",
        calculate_checksum(payload)
    );

    return "$" + payload + "*" + checksum;
}

std::vector<SimulatedSentence> generate_test_sentences()
{
    std::vector<SimulatedSentence> sentences;

    // 1. Valid GNSS data
    sentences.push_back({
        "Valid data",
        build_sentence(
            "GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W"
        ),
        ScenarioExpectation::Accepted
    });

    // 2. Invalid latitude
    sentences.push_back({
        "Invalid latitude",
        build_sentence(
            "GPRMC,123519,A,9907.038,N,01131.000,E,022.4,084.4,230394,003.1,W"
        ),
        ScenarioExpectation::Rejected
    });

    // 3. Negative speed
    sentences.push_back({
        "Negative speed",
        build_sentence(
            "GPRMC,123519,A,4807.038,N,01131.000,E,-5.0,084.4,230394,003.1,W"
        ),
        ScenarioExpectation::Rejected
    });

    // 4. Invalid checksum
    std::string corrupted = build_sentence(
        "GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W"
    );

    corrupted.back() =
        (corrupted.back() == '0') ? '1' : '0';

    sentences.push_back({
        "Invalid checksum",
        corrupted,
        ScenarioExpectation::Rejected
    });

    // 5. Missing data
    sentences.push_back({
        "Missing data",
        build_sentence(
            "GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1"
        ),
        ScenarioExpectation::Rejected
    });

    // 6. Invalid GNSS status
    sentences.push_back({
        "Invalid status",
        build_sentence(
            "GPRMC,123519,V,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W"
        ),
        ScenarioExpectation::Rejected
    });

    return sentences;
}
