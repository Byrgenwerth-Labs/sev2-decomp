#include "UnitTest/Asura_SpeedTest.h"

// guess: the trig loops stop one iteration short of 100000 and wrap at four slots.
enum { INPUT_COUNT = 4, INPUT_MASK = INPUT_COUNT - 1, ITERATIONS = 100000 };




















// data: 0x01E59134
static float g_afOutput[INPUT_COUNT];
// data: 0x01E59144
static float g_afInputPositive[INPUT_COUNT];
// data: 0x01E59154
static float g_afInput[INPUT_COUNT];
// data: 0x01E59164
speedTestInitialiserTrig speedTestInitialiserTrigInstance;

// match: 0x01231B30
speedTestInitialiserTrig::speedTestInitialiserTrig()
{
    for (unsigned int u = 0; u < INPUT_COUNT; ++u) {

        g_afInput[u] = Asura_Random::GetFloat(-Asura_Maths::Deg360, Asura_Maths::Deg360);
        g_afInputPositive[u] = Asura_Maths::Abs(g_afInput[u]);
    }
}

static void TrigSinSpeedTestMarker();

// match: 0x01231C60
inline TrigSinSpeedTest::TrigSinSpeedTest() : Asura_SpeedTest_Test("Trig: Sin") {}
// match: 0x01231CF0
inline void TrigSinSpeedTest::Run() { TrigSinSpeedTestMarker(); }
// match: 0x01231D40
inline const void *TrigSinSpeedTest::GetMarker() const { return &TrigSinSpeedTestMarker; }

// data: 0x01E5916C
TrigSinSpeedTest TrigSinSpeedTestInstance;

// match: 0x01231E40
static void TrigSinSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::Sine(g_afInput[u & INPUT_MASK]);
    }
}

static void TrigCosSpeedTestMarker();

// match: 0x01231F40
inline TrigCosSpeedTest::TrigCosSpeedTest() : Asura_SpeedTest_Test("Trig: Cos") {}
// match: 0x01231FD0
inline void TrigCosSpeedTest::Run() { TrigCosSpeedTestMarker(); }
// match: 0x01232020
inline const void *TrigCosSpeedTest::GetMarker() const { return &TrigCosSpeedTestMarker; }

// data: 0x01E59180
TrigCosSpeedTest TrigCosSpeedTestInstance;

// match: 0x01232120
static void TrigCosSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::Cosine(g_afInput[u & INPUT_MASK]);
    }
}

static void TrigTanSpeedTestMarker();

// match: 0x01232220
inline TrigTanSpeedTest::TrigTanSpeedTest() : Asura_SpeedTest_Test("Trig: Tan") {}
// match: 0x012322B0
inline void TrigTanSpeedTest::Run() { TrigTanSpeedTestMarker(); }
// match: 0x01232300
inline const void *TrigTanSpeedTest::GetMarker() const { return &TrigTanSpeedTestMarker; }

// data: 0x01E59194
TrigTanSpeedTest TrigTanSpeedTestInstance;

// match: 0x01232400
static void TrigTanSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::Tangent(g_afInput[u & INPUT_MASK]);
    }
}

static void TrigArcSinSpeedTestMarker();

// match: 0x01232500
inline TrigArcSinSpeedTest::TrigArcSinSpeedTest() : Asura_SpeedTest_Test("Trig: ArcSin") {}
// match: 0x01232590
inline void TrigArcSinSpeedTest::Run() { TrigArcSinSpeedTestMarker(); }
// match: 0x012325E0
inline const void *TrigArcSinSpeedTest::GetMarker() const { return &TrigArcSinSpeedTestMarker; }

// data: 0x01E591A8
TrigArcSinSpeedTest TrigArcSinSpeedTestInstance;

// match: 0x012326E0
static void TrigArcSinSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::ArcSine(g_afInput[u & INPUT_MASK]);
    }
}

static void TrigArcCosSpeedTestMarker();

// match: 0x012327E0
inline TrigArcCosSpeedTest::TrigArcCosSpeedTest() : Asura_SpeedTest_Test("Trig: ArcCos") {}
// match: 0x01232870
inline void TrigArcCosSpeedTest::Run() { TrigArcCosSpeedTestMarker(); }
// match: 0x012328C0
inline const void *TrigArcCosSpeedTest::GetMarker() const { return &TrigArcCosSpeedTestMarker; }

// data: 0x01E591BC
TrigArcCosSpeedTest TrigArcCosSpeedTestInstance;

// match: 0x012329C0
static void TrigArcCosSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::ArcCosine(g_afInput[u & INPUT_MASK]);
    }
}

static void TrigArcTanSpeedTestMarker();

// match: 0x01232AC0
inline TrigArcTanSpeedTest::TrigArcTanSpeedTest() : Asura_SpeedTest_Test("Trig: ArcTan") {}
// match: 0x01232B50
inline void TrigArcTanSpeedTest::Run() { TrigArcTanSpeedTestMarker(); }
// match: 0x01232BA0
inline const void *TrigArcTanSpeedTest::GetMarker() const { return &TrigArcTanSpeedTestMarker; }

// data: 0x01E591D0
TrigArcTanSpeedTest TrigArcTanSpeedTestInstance;

// match: 0x01232CA0
static void TrigArcTanSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::ArcTangent(g_afInput[u & INPUT_MASK], g_afInput[(u + 1) & INPUT_MASK]);
    }
}

static void TrigSinCosSpeedTestMarker();

// match: 0x01232DB0
inline TrigSinCosSpeedTest::TrigSinCosSpeedTest() : Asura_SpeedTest_Test("Trig: SinCos") {}
// match: 0x01232E40
inline void TrigSinCosSpeedTest::Run() { TrigSinCosSpeedTestMarker(); }
// match: 0x01232E90
inline const void *TrigSinCosSpeedTest::GetMarker() const { return &TrigSinCosSpeedTestMarker; }

// data: 0x01E591E4
TrigSinCosSpeedTest TrigSinCosSpeedTestInstance;

// match: 0x01232F90
static void TrigSinCosSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        Asura_Maths::SinCos(g_afInput[u & INPUT_MASK], g_afOutput[u & INPUT_MASK], g_afOutput[(u + 1) & INPUT_MASK]);
    }
}

static void TrigSinCos2SpeedTestMarker();

// match: 0x012330B0
inline TrigSinCos2SpeedTest::TrigSinCos2SpeedTest() : Asura_SpeedTest_Test("Trig: SinCos2") {}
// match: 0x01233140
inline void TrigSinCos2SpeedTest::Run() { TrigSinCos2SpeedTestMarker(); }
// match: 0x01233190
inline const void *TrigSinCos2SpeedTest::GetMarker() const { return &TrigSinCos2SpeedTestMarker; }

// data: 0x01E591F8
TrigSinCos2SpeedTest TrigSinCos2SpeedTestInstance;

// match: 0x01233290
static void TrigSinCos2SpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        Asura_Maths::SinCos2(g_afInput[u & INPUT_MASK], g_afInput[(u + 1) & INPUT_MASK],
            g_afOutput[u & INPUT_MASK], g_afOutput[(u + 1) & INPUT_MASK],
            g_afOutput[(u + 2) & INPUT_MASK], g_afOutput[(u + 3) & INPUT_MASK]);
    }
}

static void TrigSqrtSpeedTestMarker();

// match: 0x01233400
inline TrigSqrtSpeedTest::TrigSqrtSpeedTest() : Asura_SpeedTest_Test("Trig: Sqrt") {}
// match: 0x01233490
inline void TrigSqrtSpeedTest::Run() { TrigSqrtSpeedTestMarker(); }
// match: 0x012334E0
inline const void *TrigSqrtSpeedTest::GetMarker() const { return &TrigSqrtSpeedTestMarker; }

// data: 0x01E5920C
TrigSqrtSpeedTest TrigSqrtSpeedTestInstance;

// match: 0x012335E0
static void TrigSqrtSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::Sqrt(g_afInputPositive[u & INPUT_MASK]);
    }
}

static void TrigInvSqrtSpeedTestMarker();

// match: 0x01233720
inline TrigInvSqrtSpeedTest::TrigInvSqrtSpeedTest() : Asura_SpeedTest_Test("Trig: InvSqrt") {}
// match: 0x012337B0
inline void TrigInvSqrtSpeedTest::Run() { TrigInvSqrtSpeedTestMarker(); }
// match: 0x01233800
inline const void *TrigInvSqrtSpeedTest::GetMarker() const { return &TrigInvSqrtSpeedTestMarker; }

// data: 0x01E59220
TrigInvSqrtSpeedTest TrigInvSqrtSpeedTestInstance;

// match: 0x01233900
static void TrigInvSqrtSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::InvSqrt(g_afInputPositive[u & INPUT_MASK]);
    }
}

static void TrigAbsSpeedTestMarker();

// match: 0x01233A50
inline TrigAbsSpeedTest::TrigAbsSpeedTest() : Asura_SpeedTest_Test("Trig: Abs") {}
// match: 0x01233AE0
inline void TrigAbsSpeedTest::Run() { TrigAbsSpeedTestMarker(); }
// match: 0x01233B30
inline const void *TrigAbsSpeedTest::GetMarker() const { return &TrigAbsSpeedTestMarker; }

// data: 0x01E59234
TrigAbsSpeedTest TrigAbsSpeedTestInstance;

// match: 0x01233C30
static void TrigAbsSpeedTestMarker()
{
    for (unsigned int u = 0; u < ITERATIONS - 1; ++u) {
        g_afOutput[u & INPUT_MASK] = Asura_Maths::Abs(g_afInputPositive[u & INPUT_MASK]);
    }
}

static void TrigSpeedTestMarker();

// match: 0x01233CD0
inline TrigSpeedTestDummy::TrigSpeedTestDummy() : Asura_SpeedTest_Test("dummy") {}
// match: 0x01233D60
inline void TrigSpeedTestDummy::Run() {}
// match: 0x01233DA0
inline bool TrigSpeedTestDummy::IsDummy() const { return true; }
// match: 0x01233DE0
inline const void *TrigSpeedTestDummy::GetMarker() const { return &TrigSpeedTestMarker; }

// data: 0x01E59248
TrigSpeedTestDummy TrigSpeedTestDummyInstance;

// match: 0x01233EE0
static void TrigSpeedTestMarker()
{}
