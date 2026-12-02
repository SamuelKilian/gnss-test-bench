#ifndef VALIDATOR_HPP
#define VALIDATOR_HPP

#include "gnss_data.h"

#include <string>

bool validate_gnss_data(
    const GNSSData& data,
    std::string& error_message
);

#endif
