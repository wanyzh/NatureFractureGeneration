#pragma once
#ifdef _WIN32
#include <windows.h>
#endif // _WIN32
#include <vector>
#include <algorithm>  // Include algorithm header for std::sort
#include <string>
using namespace std;

#ifndef PI
#define PI 3.14159265358979323846
#endif

// Export macro definitions
#if defined(_WIN32)
#ifdef NATURE_FRACS_LIBRARY_EXPORTS
#define NATURE_FRACS_API __declspec(dllexport)
#else
#define NATURE_FRACS_API __declspec(dllimport)
#endif
#else
#define NATURE_FRACS_API __attribute__((visibility("default")))
#endif

class NATURE_FRACS_API CMyPoint  
{  
//  DECLARE_SERIAL(CMyPoint)  
public:   
	CMyPoint();  
	CMyPoint(double x, double y); // Constructor with parameters  
	double x, y; 
};

class NATURE_FRACS_API CMy3DPoint
{
public:
	CMy3DPoint();
	CMy3DPoint(double x, double y, double z); // Constructor with parameters  
	double x, y, z;
};

class NATURE_FRACS_API CAreaPolB
{
public:
	CAreaPolB();  
	virtual ~CAreaPolB();
	void SetVectorSize();
	void ClearAll();

	int nPointNum;  // Number of boundary or control points
	double dMeshR;
	double dmaxh; // Mesh height
	int nStartSegement;
	int nNodeNum;
	bool bisSel;
	bool bisVerticalFractureWell;
	bool bisOutB;
	double dK;// If fluid, it is fluid permeability; if fracture, it is fracture permeability
	double dOmiga;// Porosity ratio
	double dFW;// Fracture width
	vector<int> pnPoint; // Index of polygon points in global point set
	vector<int> pnSegmentLeftNo; // Left area of the line
	vector<int> pnSegmentRightNo;// Right area of the line
	vector<int> pnBoundtype; // Boundary type: 0 for flow rate, 1 for pressure
	vector<bool> pbisSel;// Whether the line is selected
	vector<int> pnLineNodeNum;// Number of line segments
	vector<double> pdmaxh; // Mesh height
	vector<int> pnNodeNo; // Node index on the boundary line
};

struct FracPumpProgram
{
	double dPumpFluid;
	double dPumpRate;
	double dPumpConcent;
	double dSand;
	double dTime;
	int nFluidType;
	int nSandType;
	int nStageType; // -1 Pad, -2 Main, -3 Displacement  
};

struct FracSimResult
{
	double dTime;
	double dPre;// Formation pressure
	double dPw;// Bottom hole pressure
	double dPf;// Surface pressure
	double dQ;// Flow rate
};

struct FracMicroSeismPoint
{
	double dPosX;
	double dPosY;
	double dPosZ;
	double dMomMag;
};

class NATURE_FRACS_API CAreaFracline: public CAreaPolB
{
public:
	CAreaFracline();  
	virtual ~CAreaFracline();	
	// Add missing member variables
	double dLength;          // Fracture length
	double dDW;// Conductivity
	double dFS;// Fracture skin
	double dFracSand;// Artificial fracture sand volume
	double dFracLiquid;  // Liquid injection volume
	double dFracPosition; // Artificial fracture position

	int nFracPosType;// Perforation deviation: 1 for + direction, -1 for - direction, 0 for default middle V19
	double dFracSegmaMin;// Minimum stress V19
	double dFracInQ; // Flow rate V19

	double dFracSKL; // Slurry concentration   
	double dFracSida;   // Fracture azimuth
	double dFracAlfa;   // Fracture angle
	double dFracHeight; // Fracture height
	double dFracSweet; // Composite index
	double dFracSR;  // Sand ratio
	double dFracPLR; // Pad fluid ratio

	CMy3DPoint pFrac3DXYZ;
	int nFracBoundaryPointsNum;// Number of fracture boundary points
	vector<CMyPoint> PFracBoundary;// Fracture boundary points
	int nFracBoundary3DPointNum;
	vector<CMy3DPoint> P3DFracBoudary;// Spatial position of fracture
	int nSegmentNo;
	double dFracSandTrue;// Actual sand ratio
	double dFracLiquidTrue;  // Actual liquid injection ratio
	int nClusterOwn;// Number of clusters owned

	int nPumpType;  // 0 for casing pumping, 1 for tubing pumping
	vector<FracPumpProgram> pumpCasing;// Casing pumping
	vector<FracPumpProgram> pumpOilTube;// Tubing pumping
	vector<FracSimResult> simWellResult;// Fracture simulation result
	vector<FracMicroSeismPoint> microSeism;// Microseismic monitoring events
	bool bisShowMS;

	double dE;// Elastic modulus GPa
	double dPossion; // Poisson's ratio
	double dToughness;// Toughness
	bool bisShowFieldRes;

	vector<double> pdFracLoggingData;
	vector<double> pdFracRockMechP;

	CMyPoint p1, p2;// Two endpoints of the fracture line
};

class NATURE_FRACS_API CAreaCirB
{
public:
	CAreaCirB();
	virtual~CAreaCirB();
	void SetVectorSize();
    void ClearAll();
	CMyPoint pPointCent;
	double dMeshR;
	int nPointNum;  // Number of points
	double dmaxh;// Mesh height
	int nSegmentLeftNo;// Left area of the line
	int nSegmentRightNo;// Right area of the line
	int nBoundtype; // Boundary type: 0 for flow rate, 1 for pressure
	bool bisSel;
	int nStartSegement;
	int nNodeNum;
	double dK;// Fluid permeability
	double dOmiga;// Porosity ratio
	vector<int> pnPoint; // Node definition circle
	vector<int> pnNodeNo;
};

// Natural fracture parameters
class NATURE_FRACS_API CNatureFractureParams
{
public:
	CNatureFractureParams();

	int fractureCount;           // Number of fractures

	int lengthDistributionType;  // Length distribution type: 0-Exponential, 1-Normal
	double minLength;            // Min length (Exponential) or Std Dev (Normal)
	double averageLength;        // Average length
	double lengthStdDev;         // Length Std Dev (Normal)
	double maxLength;            // Max length

	int angleDistributionType;
	double minAngle;			 // Min angle
	double maxAngle;			 // Max angle
	double averageAngle;         // Average angle
	double angleStdDev;          // Angle Std Dev

	int dipDistributionType;     // Dip distribution type: 0-Uniform, 1-Normal
	double minDip;              // Min dip
	double maxDip;              // Max dip
	double avgDip;               // Average dip
	double dipStdDev;            // Dip Std Dev

	double depth;                // Depth
	double heightToLengthRatio;  // Height to length ratio
};

// Boundary constraints class
class NATURE_FRACS_API CBoundaryConstraints
{
public:
	CBoundaryConstraints();

	// Polygon boundary
	bool hasPolygonBoundary;
	CAreaPolB AreaPolOutBoundary;  // Polygon boundary data
	vector<CMyPoint> polygonPoints;
	void SetPolAntiClockWise(vector<CMyPoint>& ps);
	bool isPolAntiClockWise(vector<CMyPoint> ps);

	// Circle boundary
	bool hasCircleBoundary;
	CAreaCirB AreaCirOutBoundary;// Circle boundary data
};

// Natural fracture generation result
class NATURE_FRACS_API CNatureFractureResult
{
public:
	CNatureFractureResult();

	vector<CAreaFracline> fractures;  // Generated fractures
	int totalGenerated;               // Total generated count
	int validFractures;               // Valid fracture count
	double averageLength;             // Average length
	double averageAngle;              // Average azimuth
	double averageDip;                // Average dip
	string generationLog;             // Generation log
};
