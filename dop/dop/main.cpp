#include "Graphics.h"
#include "OpticsPhysics.h"

#include <iostream>
#include <cmath>


void testRefractAngle() {
    std::cout << "\n--- Test: refractAngle ---\n";

    const double angle = 30.0 * 3.14159265358979323846 / 180.0;

    const auto result = refractAngle(angle, 1.0, 1.5);

    if (result) {
        std::cout << "Incident angle: 30 degrees\n";
        std::cout << "Refracted angle: "
                  << *result * 180.0 / 3.14159265358979323846
                  << " degrees\n";
    }
    else {
        std::cout << "Refraction failed\n";
    }
}


void testCalculateLateralShift() {
    std::cout << "\n--- Test: calculateLateralShift ---\n";

    const double thickness = 0.8;
    const double incidentAngle = 30.0 * 3.14159265358979323846 / 180.0;
    const double refractedAngle = 19.47 * 3.14159265358979323846 / 180.0;

    const double shift = calculateLateralShift(
        thickness,
        incidentAngle,
        refractedAngle
    );

    std::cout << "Lateral shift: " << shift << " m\n";
}


void testTraceParallelPlate() {
    std::cout << "\n--- Test: traceParallelPlate ---\n";

    const double angle = 30.0 * 3.14159265358979323846 / 180.0;

    const RayResult result = traceParallelPlate(
        0.0,    // cameraY
        2.0,    // cameraDistance
        0.8,    // thickness
        3.0,    // objectDistance
        angle,  // incidentAngle
        1.0,    // nAir
        1.5     // nGlass
    );

    if (result.success) {
        const double degrees = 180.0 / 3.14159265358979323846;

        std::cout << "Incident angle: "
                  << result.incidentAngle * degrees << " degrees\n";

        std::cout << "Glass angle: "
                  << result.glassAngle * degrees << " degrees\n";

        std::cout << "Exit angle: "
                  << result.exitAngle * degrees << " degrees\n";

        std::cout << "Lateral shift: "
                  << result.lateralShift << " m\n";
    }
    else {
        std::cout << "Ray tracing failed\n";
    }
}


void runPhysicsTests() {
    testRefractAngle();
    testCalculateLateralShift();
    testTraceParallelPlate();

    std::cout << "\nAll tests finished.\n";
}



int main() {


    runPhysicsTests();

    // Основное приложение:
    OpticsGraphics app;
    app.run();

    return 0;
}