#include <iostream>
#include <vector>
#include "CNatureFractureGeneratorInterface.h"
#include "MyDefineClass.h"

int main() {
    // Create generator instance
    CNatureFracInterface* generator = createNatureFracsGenerator();

    if (!generator) {
        std::cerr << "Failed to create generator!" << std::endl;
        return 1;
    }

    // Set parameters
    CNatureFractureParams params;
    params.fractureCount = 100;           // Number of fractures

    // Length distribution parameters
    params.lengthDistributionType = 1;    // 0-Exponential, 1-Normal
    params.minLength = 10.0;              // Min length
    params.maxLength = 100.0;             // Max length
    params.averageLength = 40.0;          // Average length
    params.lengthStdDev = 10.0;           // Length Std Dev (for Normal distribution)

    // Angle distribution parameters (Azimuth)
    params.angleDistributionType = 0;     // 0-Uniform, 1-Normal
    params.minAngle = 0.0;                // Min angle
    params.maxAngle = 360.0;              // Max angle
    params.averageAngle = 45.0;           // Average angle (for Normal distribution)
    params.angleStdDev = 15.0;            // Angle Std Dev (for Normal distribution)

    // Dip distribution parameters
    params.dipDistributionType = 1;       // 0-Uniform, 1-Normal
    params.minDip = 0.0;                  // Min dip
    params.maxDip = 90.0;                 // Max dip
    params.avgDip = 45.0;                 // Average dip
    params.dipStdDev = 10.0;              // Dip Std Dev

    // Other geometric parameters
    params.depth = 2500.0;                // Depth
    params.heightToLengthRatio = 0.5;     // Height to length ratio

    // Set boundary (Rectangular boundary)
    CBoundaryConstraints boundary;
    boundary.hasPolygonBoundary = true;
    boundary.polygonPoints.push_back(CMyPoint(0, 0));
    boundary.polygonPoints.push_back(CMyPoint(1000, 0));
    boundary.polygonPoints.push_back(CMyPoint(1000, 1000));
    boundary.polygonPoints.push_back(CMyPoint(0, 1000));
    
    // Ensure counter-clockwise
    if (!generator->isPolAntiClockWise(boundary.polygonPoints)) {
        generator->SetPolAntiClockWise(boundary.polygonPoints);
    }

    // Generate fractures
    std::cout << "Generating fractures..." << std::endl;
    CNatureFractureResult result = generator->GenerateNatureFractures(params, boundary);

    // Output results
    std::cout << result.generationLog << std::endl;
    std::cout << "Generated " << result.validFractures << " valid fractures." << std::endl;
    std::cout << "Average Length: " << result.averageLength << std::endl;
    std::cout << "Average Angle: " << result.averageAngle << std::endl;

    // Release resources
    generator->release();

    return 0;
}
