#pragma once

#include "Core/Asura_String.h"

void Asura_SpeedTest_RunAllTests();












































































// vtable: 0x019A3DC8
class Asura_SpeedTest_Test {
public:
    Asura_SpeedTest_Test(const Asura_String &);
    // match: 0x01221900
    virtual ~Asura_SpeedTest_Test() {}
    virtual void Run() = 0;
    // match: 0x01221850
    virtual bool IsDummy() const { return false; }
    virtual const void *GetMarker() const = 0;

    void SetNext(Asura_SpeedTest_Test *);
    Asura_SpeedTest_Test *GetNext() const;
    // match: 0x012216A0
    const char *GetName() const { return m_xName.GetString(); }

protected:
    Asura_String m_xName;
    Asura_SpeedTest_Test *m_pxNext;
};

class Asura_SpeedTest_TestRegistry {
public:
    static void AddTest(Asura_SpeedTest_Test *);
    static void RunAllTests();

private:
    static Asura_SpeedTest_TestRegistry &GetInstance();
    void Add(Asura_SpeedTest_Test *);
    void Run();
    const Asura_SpeedTest_Test *GetNextByAddress(const void *);
    Asura_SpeedTest_Test *m_pxTests;
};

class speedTestInitialiserMatrixVector3 {
public:
    speedTestInitialiserMatrixVector3();
};
extern speedTestInitialiserMatrixVector3 speedTestInitialiserMatrixVector3Instance;

// vtable: 0x019A3DDC
class MatrixVector3M3xM3SpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector3M3xM3SpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector3M3xM3SpeedTest MatrixVector3M3xM3SpeedTestInstance;

// vtable: 0x019A3E0C
class MatrixVector3M3xV3SpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector3M3xV3SpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector3M3xV3SpeedTest MatrixVector3M3xV3SpeedTestInstance;

// vtable: 0x019A3E3C
class MatrixVector3M3xV3x4SpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector3M3xV3x4SpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector3M3xV3x4SpeedTest MatrixVector3M3xV3x4SpeedTestInstance;

// vtable: 0x019A3E6C
class MatrixVector3M3xV3_V3AddSub_RandomSpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector3M3xV3_V3AddSub_RandomSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector3M3xV3_V3AddSub_RandomSpeedTest MatrixVector3M3xV3_V3AddSub_RandomSpeedTestInstance;

// vtable: 0x019A3EAC
class MatrixVector3DynamicsStyleCodeSpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector3DynamicsStyleCodeSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector3DynamicsStyleCodeSpeedTest MatrixVector3DynamicsStyleCodeSpeedTestInstance;

// vtable: 0x019A3EE8
class MatrixVector3RecurseBonesSpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector3RecurseBonesSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector3RecurseBonesSpeedTest MatrixVector3RecurseBonesSpeedTestInstance;

// vtable: 0x019A3F20
class MatrixVector3SpeedTestDummy : public Asura_SpeedTest_Test {
public:
    MatrixVector3SpeedTestDummy();
    virtual void Run();
    virtual bool IsDummy() const;
    virtual const void *GetMarker() const;
};
extern MatrixVector3SpeedTestDummy MatrixVector3SpeedTestDummyInstance;

class speedTestInitialiserMatrixVector4 {
public:
    speedTestInitialiserMatrixVector4();
};
extern speedTestInitialiserMatrixVector4 speedTestInitialiserMatrixVector4Instance;

// vtable: 0x019A3F3C
class MatrixVector4M4xM4SpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector4M4xM4SpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector4M4xM4SpeedTest MatrixVector4M4xM4SpeedTestInstance;

// vtable: 0x019A3F6C
class MatrixVector4M4xV4SpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector4M4xV4SpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector4M4xV4SpeedTest MatrixVector4M4xV4SpeedTestInstance;

// vtable: 0x019A3F9C
class MatrixVector4M4xV4x4SpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector4M4xV4x4SpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector4M4xV4x4SpeedTest MatrixVector4M4xV4x4SpeedTestInstance;

// vtable: 0x019A3FCC
class MatrixVector4M4xV4_V4AddSub_RandomSpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector4M4xV4_V4AddSub_RandomSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector4M4xV4_V4AddSub_RandomSpeedTest MatrixVector4M4xV4_V4AddSub_RandomSpeedTestInstance;

// vtable: 0x019A400C
class MatrixVector4DynamicsStyleCodeSpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector4DynamicsStyleCodeSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector4DynamicsStyleCodeSpeedTest MatrixVector4DynamicsStyleCodeSpeedTestInstance;

// vtable: 0x019A4048
class MatrixVector4RecurseBonesSpeedTest : public Asura_SpeedTest_Test {
public:
    MatrixVector4RecurseBonesSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern MatrixVector4RecurseBonesSpeedTest MatrixVector4RecurseBonesSpeedTestInstance;

// vtable: 0x019A4080
class MatrixVector4SpeedTestDummy : public Asura_SpeedTest_Test {
public:
    MatrixVector4SpeedTestDummy();
    virtual void Run();
    virtual bool IsDummy() const;
    virtual const void *GetMarker() const;
};
extern MatrixVector4SpeedTestDummy MatrixVector4SpeedTestDummyInstance;

class speedTestInitialiserTrig {
public:
    speedTestInitialiserTrig();
};
extern speedTestInitialiserTrig speedTestInitialiserTrigInstance;

// vtable: 0x019A5014
class TrigSinSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigSinSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigSinSpeedTest TrigSinSpeedTestInstance;

// vtable: 0x019A5034
class TrigCosSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigCosSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigCosSpeedTest TrigCosSpeedTestInstance;

// vtable: 0x019A5054
class TrigTanSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigTanSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigTanSpeedTest TrigTanSpeedTestInstance;

// vtable: 0x019A5074
class TrigArcSinSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigArcSinSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigArcSinSpeedTest TrigArcSinSpeedTestInstance;

// vtable: 0x019A5098
class TrigArcCosSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigArcCosSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigArcCosSpeedTest TrigArcCosSpeedTestInstance;

// vtable: 0x019A50BC
class TrigArcTanSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigArcTanSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigArcTanSpeedTest TrigArcTanSpeedTestInstance;

// vtable: 0x019A50E0
class TrigSinCosSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigSinCosSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigSinCosSpeedTest TrigSinCosSpeedTestInstance;

// vtable: 0x019A5104
class TrigSinCos2SpeedTest : public Asura_SpeedTest_Test {
public:
    TrigSinCos2SpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigSinCos2SpeedTest TrigSinCos2SpeedTestInstance;

// vtable: 0x019A5128
class TrigSqrtSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigSqrtSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigSqrtSpeedTest TrigSqrtSpeedTestInstance;

// vtable: 0x019A514C
class TrigInvSqrtSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigInvSqrtSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigInvSqrtSpeedTest TrigInvSqrtSpeedTestInstance;

// vtable: 0x019A5170
class TrigAbsSpeedTest : public Asura_SpeedTest_Test {
public:
    TrigAbsSpeedTest();
    virtual void Run();
    virtual const void *GetMarker() const;
};
extern TrigAbsSpeedTest TrigAbsSpeedTestInstance;

// vtable: 0x019A5190
class TrigSpeedTestDummy : public Asura_SpeedTest_Test {
public:
    TrigSpeedTestDummy();
    virtual void Run();
    virtual bool IsDummy() const;
    virtual const void *GetMarker() const;
};
extern TrigSpeedTestDummy TrigSpeedTestDummyInstance;
