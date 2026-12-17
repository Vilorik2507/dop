#include "OpticsPhysics.h"

#include <cmath>
#include <limits>

std::optional<double> refractAngle(
    double incidentAngle,
    double nIncident,
    double nTransmitted
) {
    if (!(nIncident > 0.0) ||
        !(nTransmitted > 0.0) ||
        !std::isfinite(incidentAngle) ||
        !std::isfinite(nIncident) ||
        !std::isfinite(nTransmitted)) {
        return std::nullopt;
    }

    const double sinTransmitted =
        (nIncident / nTransmitted) * std::sin(incidentAngle);

    if (std::abs(sinTransmitted) > 1.0) {
        return std::nullopt;
    }

    return std::asin(sinTransmitted);
}


double calculateLateralShift(
    double thickness,
    double incidentAngle,
    double refractedAngle
) {
    return thickness *
        (std::tan(refractedAngle) - std::tan(incidentAngle));
}


RayResult traceParallelPlate(
    double cameraY,
    double cameraDistance,
    double thickness,
    double objectDistance,
    double incidentAngle,
    double nAir,
    double nGlass
) {
    RayResult result;

    if (cameraDistance < 0.0 ||
        thickness < 0.0 ||
        objectDistance < 0.0 ||
        !std::isfinite(cameraY) ||
        !std::isfinite(cameraDistance) ||
        !std::isfinite(thickness) ||
        !std::isfinite(objectDistance)) {
        return result;
    }

    const auto angleInGlass =
        refractAngle(incidentAngle, nAir, nGlass);

    if (!angleInGlass)
        return result;

    const auto angleAfterGlass =
        refractAngle(*angleInGlass, nGlass, nAir);

    if (!angleAfterGlass)
        return result;

    const double slopeAir = std::tan(incidentAngle);
    const double slopeGlass = std::tan(*angleInGlass);

    result.incidentAngle = incidentAngle;
    result.glassAngle = *angleInGlass;
    result.exitAngle = *angleAfterGlass;

    result.yAtFront =
        cameraY + cameraDistance * slopeAir;

    result.yAtBack =
        result.yAtFront + thickness * slopeGlass;

    result.yAtObject =
        result.yAtBack + objectDistance * std::tan(*angleAfterGlass);

    result.yWithoutGlass =
        cameraY +
        (cameraDistance + thickness + objectDistance) * slopeAir;

    result.lateralShift =
        result.yAtObject - result.yWithoutGlass;

    result.success = true;

    return result;
}