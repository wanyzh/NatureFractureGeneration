#pragma once
#include "MyDefineClass.h"
#include <random>
#include <string>
#include "CNatureFractureGeneratorInterface.h"
using namespace std;

class CNatureFractureGenerator : public CNatureFracInterface
{
public:
    CNatureFractureGenerator();

     // Global point set
   vector<CMyPoint> m_globalPoints;

    // Generate natural fractures
    CNatureFractureResult GenerateNatureFractures(
        const CNatureFractureParams& params,
        const CBoundaryConstraints& boundary);

    void SetPolAntiClockWise(vector<CMyPoint>& ps);

    bool isPolAntiClockWise(vector<CMyPoint> ps);

    // Set random seed
    void SetRandomSeed(unsigned int seed);
    int AddGlobalPoint(const CMyPoint& point);

    void release() override {
        delete this;
    }

private:

    // Random number generator
    mt19937 m_randomEngine;

    // Length generation function
    double GenerateExponentialLength(double minVal, double avgVal);
    double GenerateNormalLength(double mean, double stdDev, double minVal, double maxVal);
    double GenerateNormalAngle(double mean, double stdDev, double minVal, double maxVal);
    double GenerateUniformRandom(double minVal, double maxVal);

    double GenerateNormalRandom(double mean, double stdDev);

    // Calculate distance
    double GetLineLength(CMyPoint p1, CMyPoint p2);

    // Fracture processing
    bool SetNatureFracturePoint(CAreaFracline& fracture, const CBoundaryConstraints& boundary,
        const CMyPoint& p1, const CMyPoint& p2);
    void SetFracturePointInter(CAreaFracline& fracture, std::vector<CAreaFracline>& allFractures, int currentIndex);
    void SetFracturePointOrder(CAreaFracline& fracture);

    bool RemoveRepNode(int& n, vector<int>& a);

    bool RemoveRepNode(int& n, int* a);

    void NatureFractureSimplify(std::vector<CAreaFracline>& fractures);

    bool GetBoundarySize(const CBoundaryConstraints& boundary, double& maxX, double& minX, double& maxY, double& minY);

    bool IsPointInPolygon(const CMyPoint& point, const std::vector<CMyPoint>& polygon);

    double CalculatePolygonArea(const std::vector<CMyPoint>& polygon);

    // Calculate intersection point
    bool GetIntersectionPoint(const CMyPoint& p1, const CMyPoint& p2,
        const CMyPoint& p3, const CMyPoint& p4,
        CMyPoint& intersection, double tolerance = 1e-5);

};
