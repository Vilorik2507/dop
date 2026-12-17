#pragma once

#include <optional>

struct RayResult {
    bool success = false;

    double incidentAngle = 0.0;
    double glassAngle = 0.0;
    double exitAngle = 0.0;

    double yAtFront = 0.0;
    double yAtBack = 0.0;
    double yAtObject = 0.0;
    double yWithoutGlass = 0.0;

    double lateralShift = 0.0;
};

std::optional<double> refractAngle(
    double incidentAngle,
    double nIncident,
    double nTransmitted
);

RayResult traceParallelPlate(
    double cameraY,
    double cameraDistance,
    double thickness,
    double objectDistance,
    double incidentAngle,
    double nAir,
    double nGlass
);

double calculateLateralShift(
    double thickness,
    double incidentAngle,
    double refractedAngle
);