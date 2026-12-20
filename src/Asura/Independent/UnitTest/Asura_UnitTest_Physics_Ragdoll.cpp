#include "UnitTest/Asura_UnitTest.h"

// data: 0x01E5CA24
bool evilg_Asura_UnitTest_Physics_Ragdoll;





















































































// match: 0x01394EF0
static bool PhysicsRayIntersectsTri(const Asura_AVector3 &alpha, const Asura_AVector3 &beta,
                                    const Asura_AVector3 &v0, const Asura_AVector3 &v1, const Asura_AVector3 &v2,
                                    bool &facingToward, float &distance)
{
    const float epsilon = 0.00001f;
    Asura_AVector3 e1 = v1 - v0;
    Asura_AVector3 e2 = v2 - v0;

    Asura_AVector3 p = beta ^ e2;

    float a = e1 * p;

    if (a > -epsilon && a < epsilon) {


        return false;
    }


    a = 1.0f / a;

    Asura_AVector3 s = alpha - v0;
    float u = a * (s * p);

    if (u < 0.0f || u > 1.0f) {


        return false;
    }

    Asura_AVector3 q = s ^ e1;
    float v = a * (beta * q);

    if (v < 0.0f || u + v > 1.0f) {


        return false;
    }

    float lambda = a * (e2 * q);

    if (a < 0.0f) { facingToward = false; }
    else { facingToward = true; }

    distance = lambda;









    return true;
}

// match: 0x01395290
inline Asura_PhysicsRayIntersectsTriTest::Asura_PhysicsRayIntersectsTriTest() : PARENT("Asura_Physics: RayIntersectsTri") { }
#line 148
// data: 0x01E5CA28
Asura_PhysicsRayIntersectsTriTest Asura_PhysicsRayIntersectsTriInstance;

// match: 0x01394A30
// pending: R17 #line 149 stands in for the unit-test macro that put the constructor, the instance and PerformTest on line 148
#line 149
void Asura_PhysicsRayIntersectsTriTest::PerformTest()
{
    bool bFacingTowards;
    float fDistance;

    Asura_AVector3 xStart(-6.99686f, -0.116979f, -2.97924f);
    Asura_AVector3 xDisp(-0.0265562f, 0.962396f, 0.270348f);
    Asura_AVector3 xV0(-2.76f, 0.0f, -2.76f);
    Asura_AVector3 xV1(-8.28f, 0.0f, -2.76f);
    Asura_AVector3 xV2(-8.28f, 0.0f, -8.28f);
    bool bIntersect = PhysicsRayIntersectsTri(xStart, xDisp, xV0, xV1, xV2, bFacingTowards, fDistance);
    ASURA_UNITTEST_CHECK(bIntersect);
    if (bIntersect) {

        ASURA_UNITTEST_CHECK(bFacingTowards);
        ASURA_UNITTEST_CHECK_FLOAT(0.121549f, fDistance, 0.00001f);
    }
}
