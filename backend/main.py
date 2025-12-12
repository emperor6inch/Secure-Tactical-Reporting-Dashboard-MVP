from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
from typing import List, Optional
import math

app = FastAPI()

# Data Models
class Point(BaseModel):
    lat: float
    lon: float

class TrackRequest(BaseModel):
    old_tracks: List[List[Point]]
    new_track: List[Point]

# Try to import C++ extension, fallback to Python implementation if not built
try:
    import anomaly_detector
    print("Successfully loaded C++ Anomaly Detector extension.")
    USE_CPP = True
except ImportError:
    print("C++ extension not found. Using Python fallback for demonstration.")
    USE_CPP = False

# Python Fallback Implementation (Slow, for dev/demo only)
def python_calculate_anomaly_score(old_tracks, new_track):
    if not old_tracks or not new_track:
        return 0.0
    
    total_min_dist = 0.0
    EARTH_RADIUS_KM = 6371.0

    def haversine(p1, p2):
        dLat = math.radians(p2.lat - p1.lat)
        dLon = math.radians(p2.lon - p1.lon)
        lat1 = math.radians(p1.lat)
        lat2 = math.radians(p2.lat)
        a = math.sin(dLat/2)**2 + math.cos(lat1)*math.cos(lat2)*math.sin(dLon/2)**2
        c = 2 * math.atan2(math.sqrt(a), math.sqrt(1-a))
        return EARTH_RADIUS_KM * c * 1000.0

    for new_p in new_track:
        min_dist = float('inf')
        for old_track in old_tracks:
            for old_p in old_track:
                dist = haversine(new_p, old_p)
                if dist < min_dist:
                    min_dist = dist
        total_min_dist += min_dist
    
    avg_deviation = total_min_dist / len(new_track)
    return min(avg_deviation / 1000.0, 1.0) # Normalize 0-1 (clamped)

@app.post("/analyze")
async def analyze_track(data: TrackRequest):
    try:
        if USE_CPP:
            # Convert Pydantic models to C++ compatible structures if needed
            # The pybind11 module expects lists of Points.
            # We might need to map them explicitly if the binding doesn't auto-convert Pydantic.
            # For simplicity in this MVP, we assume the binding accepts dicts or we convert here.
            
            # Re-mapping to simple objects for the C++ binding if it expects specific classes
            detector = anomaly_detector.AnomalyDetector()
            
            # Convert to C++ Point objects
            cpp_old_tracks = []
            for track in data.old_tracks:
                cpp_track = [anomaly_detector.Point(p.lat, p.lon) for p in track]
                cpp_old_tracks.append(cpp_track)
            
            cpp_new_track = [anomaly_detector.Point(p.lat, p.lon) for p in data.new_track]
            
            score = detector.calculate_anomaly_score(cpp_old_tracks, cpp_new_track)
        else:
            score = python_calculate_anomaly_score(data.old_tracks, data.new_track)
        
        return {
            "anomaly_score": score,
            "status": "ANOMALY" if score > 0.8 else "NORMAL",
            "engine": "C++" if USE_CPP else "Python (Fallback)"
        }
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))

@app.get("/")
def health_check():
    return {"status": "operational", "engine": "C++" if USE_CPP else "Python (Fallback)"}
