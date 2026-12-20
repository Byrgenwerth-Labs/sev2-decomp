#include "UnitTest/Asura_SpeedTest.h"

// guess: both suites use four input slots and 100000 iterations.
enum { INPUT_COUNT = 4, INPUT_MASK = INPUT_COUNT - 1, ITERATIONS = 100000 };





















// data: 0x01BF1F80
static Asura_AVector3 g_ax4VectorInput[INPUT_COUNT];
// data: 0x01BF1FC0
static Asura_AMatrix3x3 g_ax4MatrixInput[INPUT_COUNT];
// data: 0x01BF2080
static Asura_Quat g_axQuatInput[INPUT_COUNT];
// data: 0x01BF20C0
static Asura_AVector3 g_ax4VectorOutput[INPUT_COUNT];
// data: 0x01BF2100
static Asura_AMatrix3x3 g_ax4MatrixOutput[INPUT_COUNT];
// data: 0x01BF21C0
speedTestInitialiserMatrixVector4 speedTestInitialiserMatrixVector4Instance;
// match: 0x01223410
// stop: merged Asura_Maths.h changes 10 compiler temporary offsets; old header and same body MATCH, calls and frame size agree
speedTestInitialiserMatrixVector4::speedTestInitialiserMatrixVector4()
{
    Asura_Vector_3 xTempVec3;
    Asura_Matrix_3x3 xTempMat3;

    Asura_Random::Initialise();

    for (unsigned int u = 0; u < INPUT_COUNT; ++u) {

        xTempVec3.RandomDirection();
        g_ax4VectorInput[u] = xTempVec3;

        xTempVec3.RandomDirection();
        Asura_Maths::OrientationFromDirection(xTempMat3, xTempVec3);

        g_ax4MatrixInput[u] = Asura_AMatrix3x3(Asura_AVector3(xTempMat3[0]), Asura_AVector3(xTempMat3[1]), Asura_AVector3(xTempMat3[2]));

        g_axQuatInput[u].FromMatrix(xTempMat3);
    }

    // The target copies the output before any of the timed runs.
    g_ax4MatrixOutput[0] = g_ax4MatrixOutput[1];
}

static void MatrixVector4M4xM4SpeedTestMarker();

// match: 0x01223830
inline MatrixVector4M4xM4SpeedTest::MatrixVector4M4xM4SpeedTest() : Asura_SpeedTest_Test("MatrixVector4: M4xM4") {}
// match: 0x012238C0
inline void MatrixVector4M4xM4SpeedTest::Run() { MatrixVector4M4xM4SpeedTestMarker(); }
// match: 0x01223910
inline const void *MatrixVector4M4xM4SpeedTest::GetMarker() const { return &MatrixVector4M4xM4SpeedTestMarker; }

// data: 0x01BF21C4
MatrixVector4M4xM4SpeedTest MatrixVector4M4xM4SpeedTestInstance;

// match: 0x01223A10
static void MatrixVector4M4xM4SpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_ax4MatrixOutput[u & INPUT_MASK] = g_ax4MatrixInput[u & INPUT_MASK] * g_ax4MatrixInput[(u + 1) & INPUT_MASK];
    }
}

static void MatrixVector4M4xV4SpeedTestMarker();

// match: 0x01223AD0
inline MatrixVector4M4xV4SpeedTest::MatrixVector4M4xV4SpeedTest() : Asura_SpeedTest_Test("MatrixVector4: M4xV4") {}
// match: 0x01223B60
inline void MatrixVector4M4xV4SpeedTest::Run() { MatrixVector4M4xV4SpeedTestMarker(); }
// match: 0x01223BB0
inline const void *MatrixVector4M4xV4SpeedTest::GetMarker() const { return &MatrixVector4M4xV4SpeedTestMarker; }

// data: 0x01BF21D8
MatrixVector4M4xV4SpeedTest MatrixVector4M4xV4SpeedTestInstance;

// match: 0x01223CB0
static void MatrixVector4M4xV4SpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        g_ax4VectorOutput[u & INPUT_MASK] = g_ax4VectorInput[u & INPUT_MASK] * g_ax4MatrixInput[u & INPUT_MASK];
    }
}

static void MatrixVector4M4xV4x4SpeedTestMarker();

// match: 0x01223D70
inline MatrixVector4M4xV4x4SpeedTest::MatrixVector4M4xV4x4SpeedTest() : Asura_SpeedTest_Test("MatrixVector4: M4xV4x4") {}
// match: 0x01223E00
inline void MatrixVector4M4xV4x4SpeedTest::Run() { MatrixVector4M4xV4x4SpeedTestMarker(); }
// match: 0x01223E50
inline const void *MatrixVector4M4xV4x4SpeedTest::GetMarker() const { return &MatrixVector4M4xV4x4SpeedTestMarker; }

// data: 0x01BF21EC
MatrixVector4M4xV4x4SpeedTest MatrixVector4M4xV4x4SpeedTestInstance;

// match: 0x01223F50
static void MatrixVector4M4xV4x4SpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS; u += 4) {
        g_ax4VectorOutput[u & INPUT_MASK] = g_ax4VectorInput[u & INPUT_MASK] * g_ax4MatrixInput[u & INPUT_MASK];
        g_ax4VectorOutput[(u + 1) & INPUT_MASK] = g_ax4VectorInput[(u + 1) & INPUT_MASK] * g_ax4MatrixInput[(u + 1) & INPUT_MASK];
        g_ax4VectorOutput[(u + 2) & INPUT_MASK] = g_ax4VectorInput[(u + 2) & INPUT_MASK] * g_ax4MatrixInput[(u + 2) & INPUT_MASK];
        g_ax4VectorOutput[(u + 3) & INPUT_MASK] = g_ax4VectorInput[(u + 3) & INPUT_MASK] * g_ax4MatrixInput[(u + 3) & INPUT_MASK];
    }
}

static void MatrixVector4M4xV4_V4AddSub_RandomSpeedTestMarker();

// match: 0x01224130
inline MatrixVector4M4xV4_V4AddSub_RandomSpeedTest::MatrixVector4M4xV4_V4AddSub_RandomSpeedTest() : Asura_SpeedTest_Test("MatrixVector4: M4xV4_V4AddSub_Random") {}
// match: 0x012241C0
inline void MatrixVector4M4xV4_V4AddSub_RandomSpeedTest::Run() { MatrixVector4M4xV4_V4AddSub_RandomSpeedTestMarker(); }
// match: 0x01224210
inline const void *MatrixVector4M4xV4_V4AddSub_RandomSpeedTest::GetMarker() const { return &MatrixVector4M4xV4_V4AddSub_RandomSpeedTestMarker; }

// data: 0x01BF2200
MatrixVector4M4xV4_V4AddSub_RandomSpeedTest MatrixVector4M4xV4_V4AddSub_RandomSpeedTestInstance;

// match: 0x01224310
static void MatrixVector4M4xV4_V4AddSub_RandomSpeedTestMarker()
{
    Asura_AVector3 xTmpVec;
    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        unsigned int uIdx0 = u & INPUT_MASK;
        unsigned int uIdx1 = Asura_Random::GetIntU() & INPUT_MASK;
        unsigned int uIdx2 = Asura_Random::GetIntU() & INPUT_MASK;

        xTmpVec = g_ax4VectorInput[uIdx0] + g_ax4VectorInput[uIdx1] * Asura_Random::GetFloat();
        g_ax4VectorOutput[uIdx0] = g_ax4VectorInput[uIdx0] * g_ax4MatrixInput[uIdx0] + g_ax4VectorInput[uIdx2];

        xTmpVec -= g_ax4VectorInput[uIdx2];
        g_ax4VectorOutput[uIdx1] = xTmpVec * g_ax4MatrixInput[uIdx1] + g_ax4VectorInput[uIdx0] * 4.0f;
    }
}

static void MatrixVector4DynamicsStyleCodeSpeedTestMarker();

// match: 0x01224540
inline MatrixVector4DynamicsStyleCodeSpeedTest::MatrixVector4DynamicsStyleCodeSpeedTest() : Asura_SpeedTest_Test("MatrixVector4: DynamicsStyleCode") {}
// match: 0x012245D0
inline void MatrixVector4DynamicsStyleCodeSpeedTest::Run() { MatrixVector4DynamicsStyleCodeSpeedTestMarker(); }
// match: 0x01224620
inline const void *MatrixVector4DynamicsStyleCodeSpeedTest::GetMarker() const { return &MatrixVector4DynamicsStyleCodeSpeedTestMarker; }

// data: 0x01BF2214
MatrixVector4DynamicsStyleCodeSpeedTest MatrixVector4DynamicsStyleCodeSpeedTestInstance;

// match: 0x01224720
static void MatrixVector4DynamicsStyleCodeSpeedTestMarker()
{
    Asura_AVector3 xResult;

    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        Asura_Vector_3 xTemp;
        xTemp.RandomDirection();
        xTemp *= Asura_Random::GetFloat(0.0f, 100.0f);
        xResult = xTemp;

        unsigned int uIdx0 = u & INPUT_MASK;
        unsigned int uIdx1 = Asura_Random::GetIntU() & INPUT_MASK;
        unsigned int uIdx2 = Asura_Random::GetIntU() & INPUT_MASK;

        {
            float magOfPerpImp = (g_ax4VectorInput[uIdx0] * g_ax4VectorInput[uIdx1]) * (1.0f + g_ax4VectorInput[uIdx0].GetY());
            xResult -= g_ax4VectorInput[uIdx2] * magOfPerpImp;
        }

        {
            Asura_AVector3 v = g_ax4VectorOutput[uIdx0];

            if (g_ax4VectorInput[uIdx1].GetX() != 0.0f || g_ax4VectorInput[uIdx1].GetY() != 0.0f || g_ax4VectorInput[uIdx1].GetZ() != 0.0f) {
                float perp = g_ax4VectorInput[uIdx2] * g_ax4VectorInput[uIdx1];

                if (v != g_ax4VectorInput[uIdx1] * perp) {
                    v -= g_ax4VectorInput[uIdx1] * perp;
                    v.Normalise();
                }
            }

            float magOfPerpVel = 1.01f * (v * xResult);
            xResult -= v * magOfPerpVel;
        }

        xResult = xResult * g_ax4MatrixInput[uIdx1];
        g_ax4VectorOutput[uIdx0] = xResult;
    }
}

static void MatrixVector4RecurseBonesSpeedTestMarker();

// match: 0x01224C00
inline MatrixVector4RecurseBonesSpeedTest::MatrixVector4RecurseBonesSpeedTest() : Asura_SpeedTest_Test("MatrixVector4: RecurseBones") {}
// match: 0x01224C90
inline void MatrixVector4RecurseBonesSpeedTest::Run() { MatrixVector4RecurseBonesSpeedTestMarker(); }
// match: 0x01224CE0
inline const void *MatrixVector4RecurseBonesSpeedTest::GetMarker() const { return &MatrixVector4RecurseBonesSpeedTestMarker; }

// data: 0x01BF2228
MatrixVector4RecurseBonesSpeedTest MatrixVector4RecurseBonesSpeedTestInstance;

// match: 0x01224DE0
static void MatrixVector4RecurseBonesSpeedTestMarker()
{
    Asura_AMatrix3x3 xOriMat;

    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        unsigned int uIdx0 = u & INPUT_MASK;

        const Asura_Quat &xOriQuat = g_axQuatInput[uIdx0];
        const Asura_AVector3 &xPos = g_ax4VectorInput[uIdx0];

        xOriQuat.ToMatrix(xOriMat);

        if (uIdx0 != 0) {
            const int iParentIndex = Asura_Random::GetIntU() & INPUT_MASK;

            g_ax4VectorOutput[uIdx0] = xPos * g_ax4MatrixInput[iParentIndex] + g_ax4VectorInput[iParentIndex];
            g_ax4MatrixOutput[uIdx0] = g_ax4MatrixInput[iParentIndex] * xOriMat;
        } else {
            g_ax4VectorOutput[uIdx0] = xPos;
            g_ax4MatrixOutput[uIdx0] = xOriMat;
        }
    }
}

static void MatrixVector4SpeedTestMarker();

// match: 0x01224FC0
inline MatrixVector4SpeedTestDummy::MatrixVector4SpeedTestDummy() : Asura_SpeedTest_Test("dummy") {}
// match: 0x01225050
inline void MatrixVector4SpeedTestDummy::Run() {}
// match: 0x01225090
inline bool MatrixVector4SpeedTestDummy::IsDummy() const { return true; }
// match: 0x012250D0
inline const void *MatrixVector4SpeedTestDummy::GetMarker() const { return &MatrixVector4SpeedTestMarker; }

// data: 0x01BF223C
MatrixVector4SpeedTestDummy MatrixVector4SpeedTestDummyInstance;

// match: 0x012251D0
static void MatrixVector4SpeedTestMarker() {}
