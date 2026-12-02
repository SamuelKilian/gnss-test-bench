#ifndef GNSS_DATA_H
#define GNSS_DATA_H

typedef struct {
    double latitude;
    double longitude;
    double speed_knots; // vitesse en noeuds
    double course;
    int valid;
} GNSSData;

#endif
