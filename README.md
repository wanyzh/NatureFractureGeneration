# Nature Fracture Generation

A high-performance C++ library for generating stochastic Discrete Fracture Networks (DFN). This library allows for the simulation of natural fractures based on statistical distributions of geometric parameters such as length, azimuth (angle), and dip, constrained by defined boundaries.

## Key Features

- **Stochastic Generation:** Generate fractures using various statistical distributions:
  - **Length:** Exponential, Normal.
  - **Azimuth (Angle):** Uniform, Normal.
  - **Dip:** Uniform, Normal.
- **Boundary Constraints:** Support for constraining fracture generation within:
  - Arbitrary Polygon boundaries.
  - Circular boundaries.
- **Geometric Processing:**
  - Automatic intersection calculation between fractures.
  - Fracture network simplification (removing invalid or short fractures).
- **Extensible Interface:** Clean C++ interface with factory pattern for easy integration.
- **Cross-Platform:** Built with CMake, supporting Windows (MSVC) and Linux (GCC/Clang).

## Project Structure

- `src/`: Core library source code (`NatureFractureGeneration`).
- `include/`: Public header files defining the API and data structures.
- `example/`: Sample application (`NatureFractureExample`) demonstrating how to use the library.
- `common/`: Third-party dependencies (e.g., Eigen).
- `CMakeLists.txt`: Root CMake build configuration.

## Prerequisites

- **CMake**: Version 3.10 or higher.
- **C++ Compiler**: Supporting C++17 standard (e.g., MSVC 2019+, GCC 7+, Clang 5+).

## Build Instructions

1.  **Clone or Download** the repository.
2.  **Create a build directory**:
    ```bash
    mkdir build
    cd build
    ```
3.  **Configure the project** using CMake:
    ```bash
    cmake ..
    ```
    *Note: For Visual Studio, you might want to specify the generator if not detected automatically, e.g., `cmake -G "Visual Studio 16 2019" -A x64 ..`*
4.  **Build the project**:
    ```bash
    cmake --build . --config Release
    ```

## Running the Example

After a successful build, the example executable will be located in the `bin` directory (structure may vary by OS/Generator).

**On Windows (Release):**
```bash
.\bin\Release\NatureFractureExample.exe
```

**On Linux/macOS:**
```bash
./bin/NatureFractureExample
```

### Example Output
```text
Generating fractures...
Start generating natural fractures...
Boundary range: X[0.000000, 1000.000000], Y[0.000000, 1000.000000]
Generated 100 fractures
Calculating fracture intersections...
Intersection calculation completed
Simplifying fracture network...
Simplification completed
Natural fracture generation completed, total generated 100 fractures
Attempts: 107, Success rate: 93.46%
Generated 100 valid fractures.
Average Length: 47.6038
Average Angle: 173.032
```

## Usage Guide

To use this library in your own project:

1.  **Include Headers:**
    Add the `include` directory to your project's include path.
    ```cpp
    #include "CNatureFractureGeneratorInterface.h"
    #include "MyDefineClass.h"
    ```

2.  **Link Library:**
    Link against `NatureFractureGeneration.lib` (Windows) or `libNatureFractureGeneration.so/a` (Linux).

3.  **Code Example:**

    ```cpp
    // 1. Create Generator Instance
    CNatureFracInterface* generator = createNatureFracsGenerator();

    // 2. Configure Parameters
    CNatureFractureParams params;
    params.fractureCount = 100;
    params.lengthDistributionType = 1; // Normal Distribution
    params.averageLength = 40.0;
    params.lengthStdDev = 10.0;
    // ... set other parameters (angle, dip, etc.)

    // 3. Define Boundary (e.g., Rectangle)
    CBoundaryConstraints boundary;
    boundary.hasPolygonBoundary = true;
    boundary.polygonPoints = { {0,0}, {1000,0}, {1000,1000}, {0,1000} };
    
    // Ensure counter-clockwise order
    if (!generator->isPolAntiClockWise(boundary.polygonPoints)) {
        generator->SetPolAntiClockWise(boundary.polygonPoints);
    }

    // 4. Generate
    CNatureFractureResult result = generator->GenerateNatureFractures(params, boundary);

    // 5. Access Results
    for(const auto& frac : result.fractures) {
        // Access fracture geometry (frac.pnPoint, frac.dLength, etc.)
    }

    // 6. Clean up
    generator->release();
    ```

## License

This project is licensed under the GNU Lesser General Public License v2.1 (LGPL-2.1) - see the [LICENSE](LICENSE) file for details.
