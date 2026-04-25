#ifndef YANTRAFLOW_NAVIGATION_HPP
#define YANTRAFLOW_NAVIGATION_HPP

#include <cmath>

class NavigationMath {
public:
    static double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
        double dLat = (lat2 - lat1) * M_PI / 180.0;
        double dLon = (lon2 - lon1) * M_PI / 180.0;
        lat1 = (lat1) * M_PI / 180.0;
        lat2 = (lat2) * M_PI / 180.0;

        double a = pow(sin(dLat / 2), 2) + pow(sin(dLon / 2), 2) * cos(lat1) * cos(lat2);
        double rad = 6371000; // Earth radius in meters
        double c = 2 * asin(sqrt(a));
        return rad * c;
    }

    static double calculate_bearing(double lat1, double lon1, double lat2, double lon2) {
        lat1 = lat1 * M_PI / 180.0;
        lat2 = lat2 * M_PI / 180.0;
        double dLon = (lon2 - lon1) * M_PI / 180.0;

        double y = sin(dLon) * cos(lat2);
        double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(dLon);
        double brng = atan2(y, x);
        return fmod((brng * 180.0 / M_PI + 360.0), 360.0);
    }
};

#endif
