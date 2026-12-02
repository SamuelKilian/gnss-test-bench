#include "validator.hpp"

#include <cmath>

bool validate_gnss_data(
    const GNSSData& data,
    std::string& error_message)
{
    if (!data.valid)
    {
        error_message = "GNSS data is marked as invalid";
        return false;
    }

    if (!std::isfinite(data.latitude) ||
        data.latitude < -90.0 ||
        data.latitude > 90.0)
    {
        error_message = "Invalid latitude";
        return false;
    }

    if (!std::isfinite(data.longitude) ||
        data.longitude < -180.0 ||
        data.longitude > 180.0)
    {
        error_message = "Invalid longitude";
        return false;
    }

    if (!std::isfinite(data.speed_knots) ||
        data.speed_knots < 0.0)
    {
        error_message = "Invalid speed";
        return false;
    }

    if (!std::isfinite(data.course) ||
        data.course < 0.0 ||
        data.course >= 360.0)
    {
        error_message = "Invalid course";
        return false;
    }

    error_message.clear();
    return true;
}
