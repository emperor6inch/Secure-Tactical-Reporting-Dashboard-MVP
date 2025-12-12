#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "anomaly_detector.h"

namespace py = pybind11;

PYBIND11_MODULE(anomaly_detector, m) {
    m.doc() = "High-speed geospatial anomaly detector plugin";

    py::class_<Point>(m, "Point")
        .def(py::init<double, double>())
        .def_readwrite("lat", &Point::lat)
        .def_readwrite("lon", &Point::lon);

    py::class_<AnomalyDetector>(m, "AnomalyDetector")
        .def(py::init<>())
        .def("calculate_anomaly_score", &AnomalyDetector::calculate_anomaly_score, 
             "Calculate anomaly score for a track compared to history");
}
