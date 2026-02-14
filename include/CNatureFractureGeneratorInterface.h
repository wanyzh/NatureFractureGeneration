#pragma once
#include "MyDefineClass.h"

// Math Interface - Base Class Definition
class NATURE_FRACS_API CNatureFracInterface {
public:
    virtual ~CNatureFracInterface() = default;   
    // Core functionality functions
       // Main generation function
    virtual  CNatureFractureResult GenerateNatureFractures(
        const CNatureFractureParams& params,
        const CBoundaryConstraints& boundary) = 0;

    virtual  void SetPolAntiClockWise(vector<CMyPoint>& ps)=0;

    virtual  bool isPolAntiClockWise(vector<CMyPoint> ps)=0;

    // Auxiliary functionality functions
    virtual void SetRandomSeed(unsigned int seed)=0;
    virtual int AddGlobalPoint(const CMyPoint& point)=0;

    // Memory management
    virtual void release() = 0;
};

// Factory function declaration
extern "C" NATURE_FRACS_API CNatureFracInterface* createNatureFracsGenerator();
