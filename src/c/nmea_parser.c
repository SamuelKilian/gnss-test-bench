#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "nmea_parser.h"

#define NMEA_MAX_LENGTH 255
#define RMC_FIELD_COUNT 12

static int validate_checksum(const char *sentence)
{
    const char *star = strchr(sentence, '*');

    if (star == NULL || star[1] == '\0' ||
        star[2] == '\0' || star[3] != '\0')
        return 0;

    unsigned char checksum = 0;

    for (const char *p = sentence + 1; p < star; ++p)
        checksum ^= (unsigned char)*p;

    if (!isxdigit((unsigned char)star[1]) ||
        !isxdigit((unsigned char)star[2]))
        return 0;

    char hex[3] = { star[1], star[2], '\0' };
    char *end = NULL;

    unsigned long expected = strtoul(hex, &end, 16);

    return *end == '\0' && checksum == expected;
}

static int parse_double(const char *value, double *result)
{
    if (value == NULL || *value == '\0')
        return 0;

    errno = 0;
    char *end = NULL;

    double parsed = strtod(value, &end);

    if (errno == ERANGE || end == value || *end != '\0' ||
        !isfinite(parsed))
        return 0;

    *result = parsed;
    return 1;
}

static int convert_coordinate(
    const char *value,
    char direction,
    double max_degrees,
    double *result)
{
    double raw;

    if (!parse_double(value, &raw) || raw < 0.0)
        return 0;

    if (direction != 'N' && direction != 'S' &&
        direction != 'E' && direction != 'W')
        return 0;

    int degrees = (int)(raw / 100.0);
    double minutes = raw - degrees * 100.0;

    if (minutes < 0.0 || minutes >= 60.0 ||
        degrees > max_degrees ||
        (degrees == max_degrees && minutes != 0.0))
        return 0;

    double decimal = degrees + minutes / 60.0;

    if (direction == 'S' || direction == 'W')
        decimal = -decimal;

    *result = decimal;
    return 1;
}

static int split_fields(
    char *sentence,
    char *fields[RMC_FIELD_COUNT])
{
    int count = 0;
    fields[count++] = sentence;

    for (char *p = sentence; *p != '\0'; ++p)
    {
        if (*p == ',')
        {
            *p = '\0';

            if (count >= RMC_FIELD_COUNT)
                return -1;

            fields[count++] = p + 1;
        }
    }

    return count;
}

NMEAParserStatus nmea_parse_rmc(
    const char *sentence,
    GNSSData *data)
{
    if (sentence == NULL || data == NULL)
        return NMEA_PARSE_INVALID_ARGUMENT;

    memset(data, 0, sizeof(*data));

    size_t length = strlen(sentence);

    if (length < 10 || length > NMEA_MAX_LENGTH ||
        sentence[0] != '$')
        return NMEA_PARSE_INVALID_FORMAT;

    if (!validate_checksum(sentence))
        return NMEA_PARSE_INVALID_CHECKSUM;

    const char *star = strchr(sentence, '*');

    char buffer[NMEA_MAX_LENGTH + 1];

    size_t payload_length = (size_t)(star - sentence - 1);

    memcpy(buffer, sentence + 1, payload_length);
    buffer[payload_length] = '\0';

    char *fields[RMC_FIELD_COUNT];

    int count = split_fields(buffer, fields);

    if (count != RMC_FIELD_COUNT)
        return NMEA_PARSE_INVALID_FORMAT;

    if (strcmp(fields[0], "GPRMC") != 0 &&
        strcmp(fields[0], "GNRMC") != 0)
        return NMEA_PARSE_INVALID_FORMAT;

    if (fields[2][0] != 'A' || fields[2][1] != '\0')
        return NMEA_PARSE_INVALID_FORMAT;

    double latitude, longitude, speed, course;

    if (!convert_coordinate(
            fields[3], fields[4][0], 90.0, &latitude) ||
        fields[4][1] != '\0')
        return NMEA_PARSE_INVALID_FORMAT;

    if (!convert_coordinate(
            fields[5], fields[6][0], 180.0, &longitude) ||
        fields[6][1] != '\0')
        return NMEA_PARSE_INVALID_FORMAT;

    if (!parse_double(fields[7], &speed) || speed < 0.0)
        return NMEA_PARSE_INVALID_FORMAT;

    if (!parse_double(fields[8], &course) ||
        course < 0.0 || course >= 360.0)
        return NMEA_PARSE_INVALID_FORMAT;

    data->latitude = latitude;
    data->longitude = longitude;
    data->speed_knots = speed;
    data->course = course;
    data->valid = 1;

    return NMEA_PARSE_OK;
}
