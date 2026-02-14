#include "CNatureFractureGenerator.h"
#include "CNatureFractureGeneratorInterface.h"
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <algorithm>

CNatureFractureGenerator::CNatureFractureGenerator()
    : m_randomEngine(std::random_device{}())
{
}

void CNatureFractureGenerator::SetRandomSeed(unsigned int seed)
{
    m_randomEngine.seed(seed);
    srand(seed);
}

CNatureFractureResult CNatureFractureGenerator::GenerateNatureFractures(
    const CNatureFractureParams& params,
    const CBoundaryConstraints& boundary)
{
    CNatureFractureResult result;
    result.fractures.clear();
    result.generationLog = "Start generating natural fractures...\n";

    // Get boundary range
    double dmaxX = -1e5, dminX = 1e5, dmaxY = -1e5, dminY = 1e5;
    if (!GetBoundarySize(boundary, dmaxX, dminX, dmaxY, dminY))
    {
        result.generationLog += "Cannot get boundary range\n";
        return result;
    }

    result.generationLog += "Boundary range: X[" + std::to_string(dminX) + ", " + std::to_string(dmaxX) + "], Y[" + std::to_string(dminY) + ", " + std::to_string(dmaxY) + "]\n";

    // Initialize random seed
    srand((int)time(0));

    int successCount = 0;
    int attemptCount = 0;
    const int maxAttempts = params.fractureCount * 10; // Max attempts

    while (successCount < params.fractureCount && attemptCount < maxAttempts)
    {
        attemptCount++;

        // Randomly generate fracture center position
        double dXcoor = GenerateUniformRandom(dminX, dmaxX);
        double dYcoor = GenerateUniformRandom(dminY, dmaxY);

        // Generate fracture length
        double dL;
        if (params.lengthDistributionType == 0) // Exponential distribution
        {
            dL = GenerateExponentialLength(params.minLength, params.averageLength);
        }
        else // Normal distribution
        {
            dL = GenerateNormalLength(params.averageLength, params.lengthStdDev,
                params.minLength, params.averageLength + 10 * params.lengthStdDev);
        }

        // Generate fracture angle
        double dTheta;
        if (params.angleDistributionType == 0) // Uniform distribution
        {
            dTheta = GenerateUniformRandom(params.minAngle,params.maxAngle);
        }
        else // Normal distribution
        {
            dTheta = GenerateNormalAngle(params.averageAngle, params.angleStdDev, params.minAngle, params.maxAngle);
        }

        // Generate dip
        double dAlfa;
        if (params.dipDistributionType == 0) // Uniform distribution
        {
            dAlfa = GenerateUniformRandom(params.minDip, params.maxDip);
        }
        else // Normal distribution
        {
            dAlfa = GenerateNormalAngle(params.avgDip, params.dipStdDev, params.minDip, params.maxDip);
        }

        // Calculate endpoint coordinates
        CMyPoint p1, p2;
        p1.x = dXcoor + dL / 2 * sin(dTheta / 180.0 * PI);
        p1.y = dYcoor + dL / 2 * cos(dTheta / 180.0 * PI);
        p2.x = dXcoor - dL / 2 * sin(dTheta / 180.0 * PI);
        p2.y = dYcoor - dL / 2 * cos(dTheta / 180.0 * PI);

        // Create fracture object
        CAreaFracline fracture;
        fracture.dLength = dL;
        fracture.dFracSida = dTheta;
        fracture.dFracAlfa = dAlfa;
        fracture.dFracHeight = dL * params.heightToLengthRatio;

		result.totalGenerated++;
        // Check if fracture is within boundary
        if (SetNatureFracturePoint(fracture, boundary, p1, p2))
        {
            // Add fracture endpoints to global point set
            fracture.pnPoint.push_back(AddGlobalPoint(p1));
            fracture.pnPoint.push_back(AddGlobalPoint(p2));
            fracture.nPointNum = 2;
            fracture.SetVectorSize();

            result.fractures.push_back(fracture);
			result.averageAngle += dTheta;
			result.averageLength += dL;
			result.averageDip += dAlfa;
            successCount++;

            if (successCount % 100 == 0)
            {
                result.generationLog += "Generated " + std::to_string(successCount) + " fractures\n";
            }
        }
    }

    // Calculate fracture intersections
    if (true)
    {
        result.generationLog += "Calculating fracture intersections...\n";
        for (int i = 0; i < result.fractures.size(); i++)
        {
            SetFracturePointInter(result.fractures[i], result.fractures, i);
        }
        result.generationLog += "Intersection calculation completed\n";
    }

    // Simplify fractures
    if (true)
    {
        result.generationLog += "Simplifying fracture network...\n";
        NatureFractureSimplify(result.fractures);
        result.generationLog += "Simplification completed\n";
    }

    result.generationLog += "Natural fracture generation completed, total generated " + std::to_string(result.fractures.size()) + " fractures\n";
    result.generationLog += "Attempts: " + std::to_string(attemptCount) + ", Success rate: " +
        std::to_string(100.0 * successCount / attemptCount) + "%\n";
    result.validFractures = successCount;
	result.averageLength = successCount > 0 ? result.averageLength / successCount : 0.0;
	result.averageAngle = successCount > 0 ? result.averageAngle / successCount : 0.0;
	result.averageDip = successCount > 0 ? result.averageDip / successCount : 0.0;
    return result;
}

double CNatureFractureGenerator::GenerateExponentialLength(double minVal, double avgVal)
{
    double lambda = 1.0 / (avgVal - minVal);
    double u = GenerateUniformRandom(0.0, 1.0);
    return minVal - (avgVal - minVal) * log(1 - u);
}

double CNatureFractureGenerator::GenerateNormalLength(double mean, double stdDev, double minVal, double maxVal)
{
    double x;
    do {
        x = GenerateNormalRandom(mean, stdDev);
    } while (x < minVal || x > maxVal);
    return x;
}

double CNatureFractureGenerator::GenerateNormalAngle(double mean, double stdDev, double minVal, double maxVal)
{
    double x;
    do {
        x = GenerateNormalRandom(mean, stdDev);
    } while (x < minVal || x > maxVal);
    return x;
}

double CNatureFractureGenerator::GenerateUniformRandom(double minVal, double maxVal)
{
    return minVal + (maxVal - minVal) * ((double)rand() / RAND_MAX);
}

double CNatureFractureGenerator::GenerateNormalRandom(double mean, double stdDev)
{
    // Box-Muller transform to generate normal distribution random numbers
    static bool hasSpare = false;
    static double spare;

    if (hasSpare) {
        hasSpare = false;
        return spare * stdDev + mean;
    }

    hasSpare = true;
    double u = GenerateUniformRandom(0.0, 1.0);
    double v = GenerateUniformRandom(0.0, 1.0);
    double mag = stdDev * sqrt(-2.0 * log(u));
    spare = mag * cos(2.0 * PI * v);
    return mag * sin(2.0 * PI * v) + mean;
}

bool CNatureFractureGenerator::SetNatureFracturePoint(CAreaFracline& fracture,
    const CBoundaryConstraints& boundary, const CMyPoint& p1, const CMyPoint& p2)
{
    // Check if fracture endpoints are within boundary
    if (boundary.hasPolygonBoundary)
    {
        if (!IsPointInPolygon(p1, boundary.polygonPoints) ||
            !IsPointInPolygon(p2, boundary.polygonPoints))
        {
            return false;
        }
    }
    else if (boundary.hasCircleBoundary)
    {
        double dist1 = sqrt((p1.x - boundary.AreaCirOutBoundary.pPointCent.x) * (p1.x - boundary.AreaCirOutBoundary.pPointCent.x) +
            (p1.y - boundary.AreaCirOutBoundary.pPointCent.y) * (p1.y - boundary.AreaCirOutBoundary.pPointCent.y));
        double dist2 = sqrt((p2.x - boundary.AreaCirOutBoundary.pPointCent.x) * (p2.x - boundary.AreaCirOutBoundary.pPointCent.x) +
            (p2.y - boundary.AreaCirOutBoundary.pPointCent.y) * (p2.y - boundary.AreaCirOutBoundary.pPointCent.y));
        if (dist1 > boundary.AreaCirOutBoundary.dMeshR || dist2 > boundary.AreaCirOutBoundary.dMeshR)
        {
            return false;
        }
    }
    return true;
}

int CNatureFractureGenerator::AddGlobalPoint(const CMyPoint& point)
{
    for (int i = 0; i < m_globalPoints.size(); i++)
    {
		if (GetLineLength(m_globalPoints[i], point) < 1e-6)
		{
			return i; // Return existing point index
		}
    }
	m_globalPoints.push_back(point);
    return int(m_globalPoints.size() - 1);
}

double CNatureFractureGenerator::GetLineLength(CMyPoint p1, CMyPoint p2)
{
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void CNatureFractureGenerator::SetFracturePointInter(CAreaFracline& fracture,
    std::vector<CAreaFracline>& allFractures, int currentIndex)
{
    // Calculate intersections with other fractures
    for (int i = 0; i < allFractures.size(); i++)
    {
        if (i == currentIndex) continue;

        // Check if two fractures intersect
        if (fracture.pnPoint.size() >= 2 && allFractures[i].pnPoint.size() >= 2)
        {
            CMyPoint intersection;
            if (GetIntersectionPoint(m_globalPoints[fracture.pnPoint[0]], 
                m_globalPoints[fracture.pnPoint[fracture.pnPoint.size() - 1]],
                m_globalPoints[allFractures[i].pnPoint[0]],
                m_globalPoints[allFractures[i].pnPoint[allFractures[i].pnPoint.size()-1]],
                intersection))
            {
                fracture.pnPoint.push_back(AddGlobalPoint(intersection));
                allFractures[i].pnPoint.push_back(AddGlobalPoint(intersection));
                fracture.nPointNum = static_cast<int>(fracture.pnPoint.size());
                allFractures[i].nPointNum = static_cast<int>(allFractures[i].pnPoint.size());
              
                SetFracturePointOrder(fracture);
                SetFracturePointOrder(allFractures[i]);

                fracture.nPointNum = static_cast<int>(fracture.pnPoint.size());
                fracture.SetVectorSize();
                allFractures[i].nPointNum = static_cast<int>(allFractures[i].pnPoint.size());
                allFractures[i].SetVectorSize();
            }
        }
    }
}

bool CNatureFractureGenerator::GetIntersectionPoint(const CMyPoint& p1, const CMyPoint& p2,
    const CMyPoint& p3, const CMyPoint& p4, CMyPoint& intersection, double tolerance)
{
    double x1 = p1.x, y1 = p1.y;
    double x2 = p2.x, y2 = p2.y;
    double x3 = p3.x, y3 = p3.y;
    double x4 = p4.x, y4 = p4.y;

    double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

    if (fabs(denom) < tolerance)
    {
        return false; // Parallel lines
    }

    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;
    double u = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / denom;

    if (t >= 0 && t <= 1 && u >= 0 && u <= 1)
    {
        intersection.x = x1 + t * (x2 - x1);
        intersection.y = y1 + t * (y2 - y1);
        return true;
    }

    return false;
}

void CNatureFractureGenerator::SetFracturePointOrder(CAreaFracline& fracture)
{
    int ntemp;
    for (int i = 1; i < fracture.nPointNum - 1; i++) // Bubble sort, sort by distance to the first point   
    {
        for (int j = 1; j < fracture.nPointNum - i; j++) // Compare adjacent elements
        {
            if (GetLineLength(m_globalPoints[fracture.pnPoint[0]], m_globalPoints[fracture.pnPoint[j]]) >
                GetLineLength(m_globalPoints[fracture.pnPoint[0]], m_globalPoints[fracture.pnPoint[j + 1]]))
            {
                ntemp = fracture.pnPoint[j];
                fracture.pnPoint[j] = fracture.pnPoint[j + 1];
                fracture.pnPoint[j + 1] = ntemp;
            }
        }
    }
    RemoveRepNode(fracture.nPointNum, fracture.pnPoint);
}
bool CNatureFractureGenerator::RemoveRepNode(int& n, vector<int>& a)
{
    /* Remove duplicate elements in array a */
    if (n <= 0) return false;
    int* aa = new int[n];
    for (int i = 0; i < n; i++)
    {
        aa[i] = a[i];
    }
    RemoveRepNode(n, aa);
    for (int i = 0; i < n; i++)
    {
        a[i] = aa[i];
    }
    a.resize(n);
    delete[] aa;
    return true;
}

bool CNatureFractureGenerator::RemoveRepNode(int& n, int* a)
{
    /* Remove duplicate elements in array a */
    int left = 1, * p, * q;
    p = a; q = a + 1;
    while (q < a + n)
    {
        if (*q == *p)  q++;
        else
        {
            p++;
            *p = *q;
            q++;
            left++;
        }
    }
    n = left;
    return true;
}

void CNatureFractureGenerator::NatureFractureSimplify(std::vector<CAreaFracline>& fractures)
{
    // Remove fractures that are too short or invalid
    const double minLength = 1.0; // Min fracture length

    auto it = fractures.begin();
    while (it != fractures.end())
    {
        if (it->pnPoint.size() < 2)
        {
            it = fractures.erase(it);
            continue;
        }

        // Calculate total fracture length
        double length = 0;
        for (int i = 0; i < it->pnPoint.size() - 1; i++)
        {
            double segLength = sqrt(
                (m_globalPoints[it->pnPoint[i + 1]].x - m_globalPoints[it->pnPoint[i]].x) *
                (m_globalPoints[it->pnPoint[i + 1]].x - m_globalPoints[it->pnPoint[i]].x) +
                (m_globalPoints[it->pnPoint[i + 1]].y - m_globalPoints[it->pnPoint[i]].y) *
                (m_globalPoints[it->pnPoint[i + 1]].y - m_globalPoints[it->pnPoint[i]].y)
            );
            length += segLength;
        }

        if (length < minLength)
        {
            it = fractures.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

bool CNatureFractureGenerator::GetBoundarySize(const CBoundaryConstraints& boundary,
    double& maxX, double& minX, double& maxY, double& minY)
{
    if (boundary.hasPolygonBoundary)
    {
        if (boundary.polygonPoints.empty()) return false;

        maxX = minX = boundary.polygonPoints[0].x;
        maxY = minY = boundary.polygonPoints[0].y;

        for (const auto& point : boundary.polygonPoints)
        {
            if (maxX < point.x)
                maxX = point.x;
            if (minX > point.x)
                minX = point.x;
            if (maxY < point.y)
                maxY = point.y;
            if (minY > point.y)
                minY = point.y;
        }
    }
    else if (boundary.hasCircleBoundary)
    {
        maxX = boundary.AreaCirOutBoundary.pPointCent.x + boundary.AreaCirOutBoundary.dMeshR;
        minX = boundary.AreaCirOutBoundary.pPointCent.x - boundary.AreaCirOutBoundary.dMeshR;
        maxY = boundary.AreaCirOutBoundary.pPointCent.y + boundary.AreaCirOutBoundary.dMeshR;
        minY = boundary.AreaCirOutBoundary.pPointCent.y - boundary.AreaCirOutBoundary.dMeshR;
    }
    else
    {
        return false;
    }

    return true;
}

bool CNatureFractureGenerator::IsPointInPolygon(const CMyPoint& point,
    const std::vector<CMyPoint>& polygon)
{
    if (polygon.size() < 3) return false;

    int intersections = 0;
    int n = static_cast<int>(polygon.size());

    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;

        if (((polygon[i].y > point.y) != (polygon[j].y > point.y)) &&
            (point.x < (polygon[j].x - polygon[i].x) * (point.y - polygon[i].y) /
                (polygon[j].y - polygon[i].y) + polygon[i].x))
        {
            intersections++;
        }
    }

    return (intersections % 2) == 1;
}

double CNatureFractureGenerator::CalculatePolygonArea(const std::vector<CMyPoint>& polygon)
{
    if (polygon.size() < 3) return 0.0;

    double area = 0.0;
    int n = static_cast<int>(polygon.size());

    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        area += polygon[i].x * polygon[j].y;
        area -= polygon[j].x * polygon[i].y;
    }

    return fabs(area) / 2.0;
}

void CNatureFractureGenerator::SetPolAntiClockWise(vector<CMyPoint>& ps)
{
    vector<CMyPoint> pPointTemp = ps;
    if (!isPolAntiClockWise(ps))
    {
        for (int i = 0; i < pPointTemp.size(); i++)
        {
            ps[i] = pPointTemp[pPointTemp.size() - i - 1];
        }
    }
}

bool CNatureFractureGenerator::isPolAntiClockWise(vector<CMyPoint> ps) // Determine if polygon vertices are arranged counter-clockwise  
{
    ps.push_back(ps[0]);
    int i;
    double polyArea = 0;
    for (i = 0; i < ps.size() - 1; i++)
    {
        polyArea += (ps[i].x * ps[i + 1].y - ps[i].y * ps[i + 1].x);
    }
    if (polyArea / 2 > 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// Export function interface
extern "C" NATURE_FRACS_API CNatureFracInterface* createNatureFracsGenerator() {
    return new CNatureFractureGenerator();
}
