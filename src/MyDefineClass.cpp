#include "MyDefineClass.h"
#include "math.h"

CAreaPolB::CAreaPolB()
{
	nPointNum = 0;
	nStartSegement = 10000;
	dMeshR = 2;
	dmaxh = 12;
	nNodeNum = 0;
	bisSel = false;
	bisVerticalFractureWell = false;
	bisOutB = false;
	dK = 100000;
	dOmiga = 1;
	dFW = 1e-3;
}

CAreaPolB::~CAreaPolB()
{

}


void CAreaPolB::SetVectorSize()
{
	pnPoint.resize(nPointNum);
	pnSegmentLeftNo.resize(nPointNum);
	pnSegmentRightNo.resize(nPointNum);
	if (bisOutB)
	{
		pnBoundtype.resize(nPointNum);
		pbisSel.resize(nPointNum);
		pdmaxh.resize(nPointNum);
		pnLineNodeNum.resize(nPointNum);
	}
	pnNodeNo.resize(nNodeNum);
}

void CAreaPolB::ClearAll()
{
	nPointNum = 0;
	nStartSegement = 10000;
	dMeshR = 2;
	dmaxh = 5;
	nNodeNum = 0;
	bisSel = false;
	bisVerticalFractureWell = false;
	vector<int>().swap(pnPoint);
	vector<int>().swap(pnSegmentLeftNo);
	vector<int>().swap(pnSegmentRightNo);
	vector<int>().swap(pnBoundtype);
	vector<bool>().swap(pbisSel);
	vector<double>().swap(pdmaxh);
	vector<int>().swap(pnLineNodeNum);
	vector<int>().swap(pnNodeNo);
}

CAreaFracline::CAreaFracline()
{
	dDW = 2;// Conductivity
	dFS = 0;// Fracture skin
	dFracSand = 30;
	dFracLiquid = 300;
	dFracHeight = 50; // Artificial fracture height
	nFracPosType = 0;
	nFracBoundaryPointsNum = 0;
	nFracBoundary3DPointNum = 0;
	dFracSweet = 0;
	nSegmentNo = 1;
	dFracSandTrue = 0;
	dFracLiquidTrue = 0;
	dFracSKL = 1;
	dFracPLR = 0.4;
	dFracSR = 0.2;
	nClusterOwn = 0;
	dFracAlfa = 90;
	bisShowMS = true; 

	dE=20;// Elastic modulus GPa
	dPossion=0.25; // Poisson's ratio
	dToughness=0.2;// Toughness
	bisShowFieldRes = true;

	pdFracLoggingData.resize(20);
	pdFracRockMechP.resize(8);

}

CAreaFracline::~CAreaFracline()
{

}


CAreaCirB::CAreaCirB()
{
	dMeshR = 0;
	nNodeNum = 0;
	nPointNum = 0;
	nStartSegement = 10000;
	dmaxh = 30;
	nBoundtype = 0;
	bisSel = false;
	dK = 10000;
	dOmiga = 1;
}

CAreaCirB::~CAreaCirB()
{

}

void CAreaCirB::SetVectorSize()
{
	pnPoint.resize(nPointNum);
}

void CAreaCirB::ClearAll()
{
	dMeshR = 0;
	nNodeNum = 0;
	nPointNum = 0;
	nStartSegement = 10000;
	dmaxh = 30;
	nBoundtype = 0;
	bisSel = false;
	vector<int>().swap(pnPoint);
	vector<int>().swap(pnNodeNo);
}


CMyPoint::CMyPoint() : x(0), y(0) 
{

}

CMyPoint::CMyPoint(double x, double y) : x(x), y(y) 
{

}

CMy3DPoint::CMy3DPoint() : x(0), y(0), z(0)
{

}

CMy3DPoint::CMy3DPoint(double x, double y, double z) : x(x), y(y), z(z)
{

}

// CNatureFractureParams implementation
CNatureFractureParams::CNatureFractureParams()
{
	fractureCount = 100;
	lengthDistributionType = 0; // Exponential distribution
	angleDistributionType = 1;// Normal distribution
	minLength = 10.0;
	averageLength = 50.0;
	lengthStdDev = 15.0;
	maxLength = 200.0;
	averageAngle = 0.0;
	angleStdDev = 5;
	avgDip=90;               // Average dip
	dipStdDev=5;            // Dip Std Dev
	depth = 2000.0;
	heightToLengthRatio = 1.0;
}

// CBoundaryConstraints implementation
CBoundaryConstraints::CBoundaryConstraints()
{
	hasPolygonBoundary = false;
	hasCircleBoundary = false;
}

void CBoundaryConstraints::SetPolAntiClockWise(vector<CMyPoint>& ps)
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

bool CBoundaryConstraints::isPolAntiClockWise(vector<CMyPoint> ps) // Determine if the polygon vertex set is counter-clockwise; true if yes, false otherwise  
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

// CNatureFractureResult implementation
CNatureFractureResult::CNatureFractureResult()
{
	totalGenerated = 0;
	validFractures = 0;
	averageLength = 0.0;
	averageAngle = 0.0;
	averageDip=0.0;                // Average dip
	generationLog = ""; // Generation log uses this value, here is the initialization list syntax
}
