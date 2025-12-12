#ifndef ANOMALY_DETECTOR_H
#define ANOMALY_DETECTOR_H

#include <vector>
#include <cmath>
#include <algorithm>

struct Point {
    double lat;
    double lon;
};

class AnomalyDetector {
public:
    AnomalyDetector();
    ~AnomalyDetector();

    // Calculates the anomaly score for a new track based on historical data.
    // Returns a score between 0.0 (normal) and 1.0+ (anomalous).
    double calculate_anomaly_score(const std::vector<std::vector<Point>>& old_tracks, const std::vector<Point>& new_track);

private:
    // Helper to calculate Haversine distance in meters
    double haversine_distance(const Point& p1, const Point& p2);
    
    // Constants
    const double EARTH_RADIUS_KM = 6371.0;
};

#endif // ANOMALY_DETECTOR_H
