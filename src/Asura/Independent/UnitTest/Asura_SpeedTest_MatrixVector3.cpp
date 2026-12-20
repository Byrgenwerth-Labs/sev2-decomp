#include "UnitTest/Asura_SpeedTest.h"

// guess: both suites use four input slots and 100000 iterations.
enum { INPUT_COUNT = 4, INPUT_MASK = INPUT_COUNT - 1, ITERATIONS = 100000 };




















// data: 0x01BF1CB0
static Asura_Vector_3 g_ax3VectorInput[INPUT_COUNT];
// data: 0x01BF1CE0
static Asura_Matrix_3x3 g_ax3MatrixInput[INPUT_COUNT];
// data: 0x01BF1D70
static Asura_Quat g_axQuatInput[INPUT_COUNT];
// data: 0x01BF1DB0
static Asura_Vector_3 g_ax3VectorOutput[INPUT_COUNT];
// data: 0x01BF1DE0
static Asura_Matrix_3x3 g_ax3MatrixOutput[INPUT_COUNT];
// data: 0x01BF1E70
speedTestInitialiserMatrixVector3 speedTestInitialiserMatrixVector3Instance;

// match: 0x01221A40
speedTestInitialiserMatrixVector3::speedTestInitialiserMatrixVector3()
{
    Asura_Vector_3 xTemp;

    for (unsigned int u = 0; u < INPUT_COUNT; ++u) {

        g_ax3VectorInput[u].RandomDirection();

        xTemp.RandomDirection();
        Asura_Maths::OrientationFromDirection(g_ax3MatrixInput[u], xTemp);

        g_axQuatInput[u].FromMatrix(g_ax3MatrixInput[u]);
    }
}
static void MatrixVector3M3xM3SpeedTestMarker();
// match: 0x01221BF0
inline MatrixVector3M3xM3SpeedTest::MatrixVector3M3xM3SpeedTest() : Asura_SpeedTest_Test("MatrixVector3: M3xM3") {}
// match: 0x01221C80
inline void MatrixVector3M3xM3SpeedTest::Run() { MatrixVector3M3xM3SpeedTestMarker(); }
// match: 0x01221CD0
inline const void *MatrixVector3M3xM3SpeedTest::GetMarker() const { return &MatrixVector3M3xM3SpeedTestMarker; }
// data: 0x01BF1E74
MatrixVector3M3xM3SpeedTest MatrixVector3M3xM3SpeedTestInstance;
// match: 0x01221DD0
static void MatrixVector3M3xM3SpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_ax3MatrixOutput[u & INPUT_MASK] = g_ax3MatrixInput[u & INPUT_MASK] * g_ax3MatrixInput[(u + 1) & INPUT_MASK];
    }
}
static void MatrixVector3M3xV3SpeedTestMarker();
// match: 0x01221E90
inline MatrixVector3M3xV3SpeedTest::MatrixVector3M3xV3SpeedTest() : Asura_SpeedTest_Test("MatrixVector3: M3xV3") {}
// match: 0x01221F20
inline void MatrixVector3M3xV3SpeedTest::Run() { MatrixVector3M3xV3SpeedTestMarker(); }
// match: 0x01221F70
inline const void *MatrixVector3M3xV3SpeedTest::GetMarker() const { return &MatrixVector3M3xV3SpeedTestMarker; }
// data: 0x01BF1E88
MatrixVector3M3xV3SpeedTest MatrixVector3M3xV3SpeedTestInstance;
// match: 0x01222070
static void MatrixVector3M3xV3SpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        g_ax3VectorOutput[u & INPUT_MASK] = g_ax3VectorInput[u & INPUT_MASK] * g_ax3MatrixInput[u & INPUT_MASK];
    }
}
static void MatrixVector3M3xV3x4SpeedTestMarker();
// match: 0x01222130
inline MatrixVector3M3xV3x4SpeedTest::MatrixVector3M3xV3x4SpeedTest() : Asura_SpeedTest_Test("MatrixVector3: M3xV3x4") {}
// match: 0x012221C0
inline void MatrixVector3M3xV3x4SpeedTest::Run() { MatrixVector3M3xV3x4SpeedTestMarker(); }
// match: 0x01222210
inline const void *MatrixVector3M3xV3x4SpeedTest::GetMarker() const { return &MatrixVector3M3xV3x4SpeedTestMarker; }
// data: 0x01BF1E9C
MatrixVector3M3xV3x4SpeedTest MatrixVector3M3xV3x4SpeedTestInstance;
// match: 0x01222310
static void MatrixVector3M3xV3x4SpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS; u += 4) {
        g_ax3VectorOutput[u & INPUT_MASK] = g_ax3VectorInput[u & INPUT_MASK] * g_ax3MatrixInput[u & INPUT_MASK];
        g_ax3VectorOutput[(u + 1) & INPUT_MASK] = g_ax3VectorInput[(u + 1) & INPUT_MASK] * g_ax3MatrixInput[(u + 1) & INPUT_MASK];
        g_ax3VectorOutput[(u + 2) & INPUT_MASK] = g_ax3VectorInput[(u + 2) & INPUT_MASK] * g_ax3MatrixInput[(u + 2) & INPUT_MASK];
        g_ax3VectorOutput[(u + 3) & INPUT_MASK] = g_ax3VectorInput[(u + 3) & INPUT_MASK] * g_ax3MatrixInput[(u + 3) & INPUT_MASK];
    }
}
static void MatrixVector3M3xV3_V3AddSub_RandomSpeedTestMarker();
// match: 0x012224E0
inline MatrixVector3M3xV3_V3AddSub_RandomSpeedTest::MatrixVector3M3xV3_V3AddSub_RandomSpeedTest() : Asura_SpeedTest_Test("MatrixVector3: M3xV3_V3AddSub_Random") {}
// match: 0x01222570
inline void MatrixVector3M3xV3_V3AddSub_RandomSpeedTest::Run() { MatrixVector3M3xV3_V3AddSub_RandomSpeedTestMarker(); }
// match: 0x012225C0
inline const void *MatrixVector3M3xV3_V3AddSub_RandomSpeedTest::GetMarker() const { return &MatrixVector3M3xV3_V3AddSub_RandomSpeedTestMarker; }
// data: 0x01BF1EB0
MatrixVector3M3xV3_V3AddSub_RandomSpeedTest MatrixVector3M3xV3_V3AddSub_RandomSpeedTestInstance;
// match: 0x012226C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static void MatrixVector3M3xV3_V3AddSub_RandomSpeedTestMarker() {
    Asura_Vector_3 xTmpVec;
    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        unsigned int uIdx0 = u & INPUT_MASK;
        unsigned int uIdx1 = Asura_Random::GetIntU() & INPUT_MASK;
        unsigned int uIdx2 = Asura_Random::GetIntU() & INPUT_MASK;
        xTmpVec = g_ax3VectorInput[uIdx0] + g_ax3VectorInput[uIdx1] * Asura_Random::GetFloat();
        g_ax3VectorOutput[uIdx0] = g_ax3VectorInput[uIdx0] * g_ax3MatrixInput[uIdx0] + g_ax3VectorInput[uIdx2];
        xTmpVec -= g_ax3VectorInput[uIdx2];
        g_ax3VectorOutput[uIdx1] = xTmpVec * g_ax3MatrixInput[uIdx1] + g_ax3VectorInput[uIdx0] * 4.0f;
    }
}
static void MatrixVector3DynamicsStyleCodeSpeedTestMarker();
// match: 0x012228F0
inline MatrixVector3DynamicsStyleCodeSpeedTest::MatrixVector3DynamicsStyleCodeSpeedTest() : Asura_SpeedTest_Test("MatrixVector3: DynamicsStyleCode") {}
// match: 0x01222980
inline void MatrixVector3DynamicsStyleCodeSpeedTest::Run() { MatrixVector3DynamicsStyleCodeSpeedTestMarker(); }
// match: 0x012229D0
inline const void *MatrixVector3DynamicsStyleCodeSpeedTest::GetMarker() const { return &MatrixVector3DynamicsStyleCodeSpeedTestMarker; }
// data: 0x01BF1EC4
MatrixVector3DynamicsStyleCodeSpeedTest MatrixVector3DynamicsStyleCodeSpeedTestInstance;
// match: 0x01222AD0
static void MatrixVector3DynamicsStyleCodeSpeedTestMarker()
{
    Asura_Vector_3 xResult;
    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        xResult.RandomDirection();
        xResult *= Asura_Random::GetFloat(0.0f, 100.0f);
        unsigned int uIdx0 = u & INPUT_MASK;
        unsigned int uIdx1 = Asura_Random::GetIntU() & INPUT_MASK;
        unsigned int uIdx2 = Asura_Random::GetIntU() & INPUT_MASK;
        {
            float magOfPerpImp = (g_ax3VectorInput[uIdx0] * g_ax3VectorInput[uIdx1]) * (1.0f + g_ax3VectorInput[uIdx0].y);
            xResult -= g_ax3VectorInput[uIdx2] * magOfPerpImp;
        }
        {
            Asura_Vector_3 v = g_ax3VectorOutput[uIdx0];
            if (g_ax3VectorInput[uIdx1].x != 0.0f || g_ax3VectorInput[uIdx1].y != 0.0f || g_ax3VectorInput[uIdx1].z != 0.0f) {
                float perp = g_ax3VectorInput[uIdx2] * g_ax3VectorInput[uIdx1];
                if (v != g_ax3VectorInput[uIdx1] * perp) {
                    v -= g_ax3VectorInput[uIdx1] * perp;
                    v.Normalise();
                }
            }
            float magOfPerpVel = 1.01f * (v * xResult);
            xResult -= v * magOfPerpVel;
        }
        xResult = xResult * g_ax3MatrixInput[uIdx1];
        g_ax3VectorOutput[uIdx0] = xResult;
    }
}
static void MatrixVector3RecurseBonesSpeedTestMarker();
// match: 0x01222E10
inline MatrixVector3RecurseBonesSpeedTest::MatrixVector3RecurseBonesSpeedTest() : Asura_SpeedTest_Test("MatrixVector3: RecurseBones") {}
// match: 0x01222EA0
inline void MatrixVector3RecurseBonesSpeedTest::Run() { MatrixVector3RecurseBonesSpeedTestMarker(); }
// match: 0x01222EF0
inline const void *MatrixVector3RecurseBonesSpeedTest::GetMarker() const { return &MatrixVector3RecurseBonesSpeedTestMarker; }
// data: 0x01BF1ED8
MatrixVector3RecurseBonesSpeedTest MatrixVector3RecurseBonesSpeedTestInstance;
// match: 0x01222FF0
static void MatrixVector3RecurseBonesSpeedTestMarker()
{
    Asura_Matrix_3x3 xOriMat;
    for (unsigned int u = 0; u < ITERATIONS; ++u) {
        unsigned int uIdx0 = u & INPUT_MASK;
        const Asura_Quat &xOriQuat = g_axQuatInput[uIdx0];
        const Asura_Vector_3 &xPos = g_ax3VectorInput[uIdx0];
        xOriQuat.ToMatrix(xOriMat);
        if (uIdx0 != 0) {
            const int iParentIndex = Asura_Random::GetIntU() & INPUT_MASK;
            g_ax3VectorOutput[uIdx0] = xPos * g_ax3MatrixInput[iParentIndex] + g_ax3VectorInput[iParentIndex];
            g_ax3MatrixOutput[uIdx0] = g_ax3MatrixInput[iParentIndex] * xOriMat;
        } else {
            g_ax3VectorOutput[uIdx0] = xPos;
            g_ax3MatrixOutput[uIdx0] = xOriMat;
        }
    }
}
static void MatrixVector3SpeedTestMarker();
// match: 0x012231D0
inline MatrixVector3SpeedTestDummy::MatrixVector3SpeedTestDummy() : Asura_SpeedTest_Test("dummy") {}
// match: 0x01223260
inline void MatrixVector3SpeedTestDummy::Run() {}
// match: 0x012232A0
inline bool MatrixVector3SpeedTestDummy::IsDummy() const { return true; }
// match: 0x012232E0
inline const void *MatrixVector3SpeedTestDummy::GetMarker() const { return &MatrixVector3SpeedTestMarker; }
// data: 0x01BF1EEC
MatrixVector3SpeedTestDummy MatrixVector3SpeedTestDummyInstance;
// match: 0x012233E0
static void MatrixVector3SpeedTestMarker() {}
