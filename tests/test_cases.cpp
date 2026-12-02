#include "test_cases.hpp"

#include "nmea_parser.h"
#include "validator.hpp"

#include <iostream>
#include <limits>
#include <string>

static int passed = 0;
static int failed = 0;

static void check_test(
    const std::string& name,
    bool condition)
{
    if (condition)
    {
        std::cout << "[PASS] " << name << '\n';
        passed++;
    }
    else
    {
        std::cout << "[FAIL] " << name << '\n';
        failed++;
    }
}

bool run_unit_tests()
{
    passed = 0;
    failed = 0;

    std::cout << "\n=== UNIT TESTS ===\n\n";

    // 1. Parser: valid NMEA sentence
    const char* valid_sentence =
        "$GPRMC,123519,A,4807.038,N,01131.000,E,"
        "022.4,084.4,230394,003.1,W*6A";

    GNSSData data{};

    NMEAParserStatus status =
        nmea_parse_rmc(valid_sentence, &data);

    check_test(
        "Parser accepts valid NMEA sentence",
        status == NMEA_PARSE_OK
    );

    check_test(
        "Parser extracts valid latitude",
        data.valid && data.latitude > 48.0 &&
        data.latitude < 49.0
    );

    // 2. Parser: invalid checksum
    const char* invalid_checksum =
        "$GPRMC,123519,A,4807.038,N,01131.000,E,"
        "022.4,084.4,230394,003.1,W*00";

    status = nmea_parse_rmc(invalid_checksum, &data);

    check_test(
        "Parser rejects invalid checksum",
        status == NMEA_PARSE_INVALID_CHECKSUM
    );

    // 3. Parser: null argument
    status = nmea_parse_rmc(nullptr, &data);

    check_test(
        "Parser rejects null input",
        status == NMEA_PARSE_INVALID_ARGUMENT
    );

    // 4. Validator: valid data
    GNSSData valid_data{
        48.1173,
        11.5167,
        22.4,
        84.4,
        1
    };

    std::string error_message;

    bool valid = validate_gnss_data(
        valid_data,
        error_message
    );

    check_test(
        "Validator accepts valid GNSS data",
        valid
    );

    // 5. Validator: invalid latitude
    GNSSData invalid_data{
        95.0,
        11.5167,
        22.4,
        84.4,
        1
    };

    valid = validate_gnss_data(invalid_data, error_message);

    check_test(
        "Validator rejects invalid latitude",
        !valid
    );

    // 6. Validator: negative speed
    invalid_data = {
        48.1173,
        11.5167,
        -5.0,
        84.4,
        1
    };

    valid = validate_gnss_data(invalid_data, error_message);

    check_test(
        "Validator rejects negative speed",
        !valid
    );

    // 7. Validator: invalid longitude
    invalid_data = {
        48.1173,
        181.0,
        22.4,
        84.4,
        1
    };

    valid = validate_gnss_data(invalid_data, error_message);

    check_test(
        "Validator rejects longitude above 180",
        !valid
    );

    // 8. Validator: invalid course
    invalid_data = {
        48.1173,
        11.5167,
        22.4,
        360.0,
        1
    };

    valid = validate_gnss_data(invalid_data, error_message);

    check_test(
        "Validator rejects course equal to 360",
        !valid
    );

    // 9. Validator: NaN speed
    invalid_data = {
        48.1173,
        11.5167,
        std::numeric_limits<double>::quiet_NaN(),
        84.4,
        1
    };

    valid = validate_gnss_data(invalid_data, error_message);

    check_test(
        "Validator rejects NaN speed",
        !valid
    );

    // 10. Validator: infinite longitude
    invalid_data = {
        48.1173,
        std::numeric_limits<double>::infinity(),
        22.4,
        84.4,
        1
    };

    valid = validate_gnss_data(invalid_data, error_message);

    check_test(
        "Validator rejects infinite longitude",
        !valid
    );

    // 11. Validator: invalid status flag
    invalid_data = {
        48.1173,
        11.5167,
        22.4,
        84.4,
        0
    };

    valid = validate_gnss_data(invalid_data, error_message);

    check_test(
        "Validator rejects data marked as invalid",
        !valid
    );

    // 12. Validator: valid negative coordinates
    GNSSData southern_position{
        -33.8688,
        -151.2093,
        0.0,
        359.9,
        1
    };

    valid = validate_gnss_data(
        southern_position,
        error_message
    );

    check_test(
        "Validator accepts southern and western coordinates",
        valid
    );

    // 13. Validator: zero speed
    GNSSData stationary_position{
        48.1173,
        11.5167,
        0.0,
        0.0,
        1
    };

    valid = validate_gnss_data(
        stationary_position,
        error_message
    );

    check_test(
        "Validator accepts zero speed",
        valid
    );

    std::cout << "\n=== UNIT TEST SUMMARY ===\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0;
}
