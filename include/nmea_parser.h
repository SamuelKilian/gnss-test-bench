#ifdef __cplusplus
extern "C" {
#endif

#ifndef NMEA_PARSER_H
#define NMEA_PARSER_H

#include "gnss_data.h"

typedef enum {
    NMEA_PARSE_OK = 0,
    NMEA_PARSE_INVALID_ARGUMENT,
    NMEA_PARSE_INVALID_FORMAT,
    NMEA_PARSE_INVALID_CHECKSUM
} NMEAParserStatus;

NMEAParserStatus nmea_parse_rmc(
    const char *sentence,
    GNSSData *data
);

#endif


#ifdef __cplusplus
}
#endif