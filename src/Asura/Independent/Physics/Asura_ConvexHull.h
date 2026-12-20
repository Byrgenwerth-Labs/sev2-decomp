#pragma once

#include "Core/Asura_Maths.h"

class Asura_ConvexHull {
public:
    template <class A, class B>
    static bool Intersects(const A &xObjectA, const B &xObjectB);
};






































// match: 0x013ACF40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <class A, class B>
inline bool Asura_ConvexHull::Intersects(const A &xObjectA, const B &xObjectB)
{


    const float fTerminationDistanceSquared = 0.0001f;


    Asura_Vector_3 xV0 = xObjectA.GetCentre() - xObjectB.GetCentre();


    if (xV0.MagnitudeSquared() < 0.00001f) xV0 = Asura_Vector_3(0.01f, 0.0f, 0.0f);

    Asura_Vector_3 xNormal = -xV0;


    Asura_Vector_3 xV1 = xObjectA.GetSupportPoint(-xNormal) - xObjectB.GetSupportPoint(xNormal);

    if (xV1 * xNormal <= 0.0f) {

        return false;
    }

    xNormal = xV1 ^ xV0;






    if (xNormal.MagnitudeSquared() < 0.00001f) {

        return true;
    }


    Asura_Vector_3 xV2 = xObjectA.GetSupportPoint(-xNormal) - xObjectB.GetSupportPoint(xNormal);

    if (xV2 * xNormal <= 0.0f) {

        return false;
    }


    xNormal = (xV1 - xV0) ^ (xV2 - xV0);


    if (xNormal * xV0 > 0.0f) {

        Asura_Vector_3 xTemp(xV1);
        xV1 = xV2;
        xV2 = xTemp;

        xNormal = -xNormal;
    }



    unsigned int uPhaseOneIterations = 0;
    while (true) {

        ++uPhaseOneIterations;



        Asura_Vector_3 xV3 = xObjectA.GetSupportPoint(-xNormal) - xObjectB.GetSupportPoint(xNormal);

        if (xV3 * xNormal <= 0.0f) {

            return false;
        }


        if ((xV1 ^ xV3) * xV0 < 0.0f) {

            xV2 = xV3;
            xNormal = (xV1 - xV0) ^ (xV3 - xV0);
            continue;
        }


        if ((xV3 ^ xV2) * xV0 < 0.0f) {

            xV1 = xV3;
            xNormal = (xV3 - xV0) ^ (xV2 - xV0);
            continue;
        }


        unsigned int uPhaseTwoIterations = 0;


        while (true) {


            xNormal = (xV2 - xV1) ^ (xV3 - xV1);


            float fDist = xNormal * xV1;




            if (fDist >= 0.0f) {

                return true;
            }



            if (++uPhaseTwoIterations >= 20) {

                return false;
            }


            Asura_Vector_3 xV4 = xObjectA.GetSupportPoint(-xNormal) - xObjectB.GetSupportPoint(xNormal);

            float fDelta = (xV4 - xV3).MagnitudeSquared();
            float fSeparation = -(xV4 * xNormal);


            if (fDelta <= fTerminationDistanceSquared || fSeparation >= 0.0f) {

                return false;
            }




            Asura_Vector_3 xCross = xV0 ^ xV4;













            if (xCross * xV1 < 0.0f) {

                if (xCross * xV2 < 0.0f) {


                    xV1 = xV4;

                } else {


                    xV3 = xV4;
                }

            } else {

                if (xCross * xV3 < 0.0f) {


                    xV2 = xV4;

                } else {


                    xV1 = xV4;
                }
            }
        }
    }
}
