#include "anomaly_detector.h"
#include <limits>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

AnomalyDetector::AnomalyDetector() {}

AnomalyDetector::~AnomalyDetector() {}

double AnomalyDetector::haversine_distance(const Point& p1, const Point& p2) {
    double dLat = (p2.lat - p1.lat) * M_PI / 180.0;
    double dLon = (p2.lon - p1.lon) * M_PI / 180.0;

    double lat1 = p1.lat * M_PI / 180.0;
    double lat2 = p2.lat * M_PI / 180.0;

    double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
               std::sin(dLon / 2) * std::sin(dLon / 2) * std::cos(lat1) * std::cos(lat2);
    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));

    return EARTH_RADIUS_KM * c * 1000.0; // Return in meters
}

double AnomalyDetector::calculate_anomaly_score(const std::vector<std::vector<Point>>& old_tracks, const std::vector<Point>& new_track) {
    if (old_tracks.empty() || new_track.empty()) {
        return 0.0;
    }

    double total_min_distance = 0.0;

    // For each point in the new track, find the distance to the nearest point in ANY old track.
    // This is a simplified "Hausdorff-like" metric for deviation.
    // Optimization: In a real production system, we would use a spatial index (KD-Tree or R-Tree).
    // For MVP with "massive" datasets, we'll stick to O(N*M) for now but keep it cache-friendly if possible.
    
    for (const auto& new_point : new_track) {
        double min_dist_for_point = std::numeric_limits<double>::max();

        for (const auto& old_track : old_tracks) {
            for (const auto& old_point : old_track) {
                double dist = haversine_distance(new_point, old_point);
                if (dist < min_dist_for_point) {
                    min_dist_for_point = dist;
                }
            }
        }
        total_min_distance += min_dist_for_point;
    }

    double average_deviation = total_min_distance / new_track.size();

    // Normalize score. 
    // Let's assume a deviation of > 1000 meters is highly anomalous (1.0).
    // This threshold should be tunable.
    double threshold_meters = 1000.0; 
    double score = average_deviation / threshold_meters;

    return score;
}
