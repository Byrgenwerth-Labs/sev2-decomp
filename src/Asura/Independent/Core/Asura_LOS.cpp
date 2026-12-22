#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Network/Asura_Guid.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_MaterialFlags.h"
#include "Core/Asura_StaticBVH.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Mesh/Asura_Mesh.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"





// match: 0x00CA8560
bool Asura_Maths::RayIntersectsSphere(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xCentre, float fRadius, float *pfFirstIntersectDist, bool bTreatAsHollow)
{
    Asura_Vector_3 l = xCentre - xRayOrigin;
    float d = l * xRayDirection;

    float lsquared = l * l;
    float rsquared = fRadius * fRadius;

    if (0.0f > d && lsquared > rsquared) return false;

    float msquared = lsquared - d * d;

    if (msquared > rsquared) return false;

    if (pfFirstIntersectDist == NULL)
        return true;
    float q = Asura_Maths::Sqrt(rsquared - msquared);
    if (lsquared > rsquared)
        *pfFirstIntersectDist = d - q;
    else
        *pfFirstIntersectDist = bTreatAsHollow ? d + q : 0.0f;



    return true;
}















// match: 0x00CA87C0
float Asura_Maths::RayIntersectsTri(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xV0, const Asura_Vector_3 &xV1, const Asura_Vector_3 &xV2, bool &bFacingToward)
{
    const float epsilon = 1e-7f;
    Asura_Vector_3 e1 = xV1 - xV0;
    Asura_Vector_3 e2 = xV2 - xV0;

    Asura_Vector_3 p = xRayDirection ^ e2;

    float a = e1 * p;

    if (a > -epsilon && epsilon > a) return LargeFloat;


    a = 1.0f / a;

    Asura_Vector_3 s = xRayOrigin - xV0;
    float u = s * p * a;

    if (0.0f > u || u > 1.0f) return LargeFloat;

    Asura_Vector_3 q = s ^ e1;
    float v = xRayDirection * q * a;

    if (0.0f > v || u + v > 1.0f) return LargeFloat;

    float lambda = e2 * q * a;

    if (0.0f > a) bFacingToward = false;
    else bFacingToward = true;

    return lambda;
}
// match: 0x00CA8A40
float Asura_Maths::RayIntersectsTri(const Asura_AVector3 &xRayOrigin, const Asura_AVector3 &xRayDirection, const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, const Asura_AVector3 &xV2, bool &bFacingToward)
{
    const float epsilon = 1e-7f;
    Asura_AVector3 e1 = xV1 - xV0;
    Asura_AVector3 e2 = xV2 - xV0;

    Asura_AVector3 p = xRayDirection ^ e2;

    float a = e1 * p;

    if (a > -epsilon && epsilon > a) return LargeFloat;


    a = 1.0f / a;

    Asura_AVector3 s = xRayOrigin - xV0;
    float u = s * p * a;

    if (0.0f > u || u > 1.0f) return LargeFloat;

    Asura_AVector3 q = s ^ e1;
    float v = xRayDirection * q * a;

    if (0.0f > v || u + v > 1.0f) return LargeFloat;

    float lambda = e2 * q * a;

    if (0.0f > a) bFacingToward = false;
    else bFacingToward = true;

    return lambda;
}


























// match: 0x00CA8DE0
bool Asura_Maths::RayIntersectsBoundingBox(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Bounding_Box &xBox, float *pfDistance, Asura_Vector_3 *pxHitPosition, bool *pbInside, Asura_Vector_3 *pxNormal)
{
    bool bInside = true;

    Asura_Vector_3 xMinCorner(xBox.MinX, xBox.MinY, xBox.MinZ);
    Asura_Vector_3 xMaxCorner(xBox.MaxX, xBox.MaxY, xBox.MaxZ);

    Asura_Vector_3 xLambda(-1.0f, -1.0f, -1.0f);
    Asura_Vector_3 xIntersection;




    const float fBetaEpsilon = 1e-30f;
    for (int i = 0; i < 3; i++) {

        if (xRayOrigin[i] < xMinCorner[i]) {

            bInside = false;
            if (fBetaEpsilon >= xRayDirection[i]) return false;

            xIntersection[i] = xMinCorner[i];
            xLambda[i] = (xMinCorner[i] - xRayOrigin[i]) / xRayDirection[i];

        } else if (xRayOrigin[i] > xMaxCorner[i]) {

            bInside = false;
            if (xRayDirection[i] >= -fBetaEpsilon) return false;

            xIntersection[i] = xMaxCorner[i];
            xLambda[i] = (xMaxCorner[i] - xRayOrigin[i]) / xRayDirection[i];
        }
    }



    if (bInside) {

        if (pxHitPosition != NULL) *pxHitPosition = xRayOrigin;
        if (pfDistance != NULL) *pfDistance = 0.0f;
        if (pbInside != NULL) *pbInside = true;


        if (pxNormal != NULL) *pxNormal = -xRayDirection;
        return true;
    }


    int iPlane = 0;
    if (xLambda[1u] > xLambda[iPlane]) iPlane = 1;
    if (xLambda[2u] > xLambda[iPlane]) iPlane = 2;

    ASURA_ASSERT(xLambda[iPlane]>0.0f, "Impossible value");


    for (int i = 0; i < 3; i++) {

        if (i != iPlane && xLambda[iPlane] != xLambda[i]) {

            xIntersection[i] = xRayOrigin[i] + xLambda[iPlane] * xRayDirection[i];
            if (xIntersection[i] < xMinCorner[i] || xIntersection[i] > xMaxCorner[i]) return false;
        }
    }


    if (pxHitPosition != NULL) *pxHitPosition = xIntersection;
    if (pfDistance != NULL) *pfDistance = xLambda[iPlane];
    if (pbInside != NULL) *pbInside = false;


    if (pxNormal != NULL) {

        pxNormal->Zero();

        if (xRayDirection[iPlane] > 0.0f) {

            pxNormal->SetElement(iPlane, -1.0f);

        } else {

            pxNormal->SetElement(iPlane, 1.0f);
        }
    }

    return true;
}








// match: 0x00CA9520
bool Asura_Maths::RayIntersectsBoundingBox_AllowInside(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Bounding_Box &xBox, float *pfDistance, Asura_Vector_3 *pxHitPosition, bool *pbInside, Asura_Vector_3 *pxNormal)
{
    bool bInside = true;

    Asura_Vector_3 xMinCorner(xBox.MinX, xBox.MinY, xBox.MinZ);
    Asura_Vector_3 xMaxCorner(xBox.MaxX, xBox.MaxY, xBox.MaxZ);

    Asura_Vector_3 xLambda(-1.0f, -1.0f, -1.0f);
    Asura_Vector_3 xIntersection;




    const float fBetaEpsilon = 1e-30f;
    for (int i = 0; i < 3; i++) {

        if (xRayOrigin[i] < xMinCorner[i]) {

            bInside = false;
            if (fBetaEpsilon >= xRayDirection[i]) return false;

            xIntersection[i] = xMinCorner[i];
            xLambda[i] = (xMinCorner[i] - xRayOrigin[i]) / xRayDirection[i];

        } else if (xRayOrigin[i] > xMaxCorner[i]) {

            bInside = false;
            if (xRayDirection[i] >= -fBetaEpsilon) return false;

            xIntersection[i] = xMaxCorner[i];
            xLambda[i] = (xMaxCorner[i] - xRayOrigin[i]) / xRayDirection[i];
        }
    }

    int iPlane = 0;

    if (bInside) {

        for (int i = 0; i < 3; i++) {

            if (xRayDirection[i] > 0.0f) {

                xIntersection[i] = xMaxCorner[i];
                xLambda[i] = (xMaxCorner[i] - xRayOrigin[i]) / xRayDirection[i];

            } else if (0.0f > xRayDirection[i]) {

                xIntersection[i] = xMinCorner[i];
                xLambda[i] = (xMinCorner[i] - xRayOrigin[i]) / xRayDirection[i];

            } else {

                xLambda[i] = LargeFloat;
            }
        }


        if (xLambda[1] < xLambda[iPlane]) iPlane = 1;
        if (xLambda[2] < xLambda[iPlane]) iPlane = 2;

    } else {


        if (xLambda[1] > xLambda[iPlane]) iPlane = 1;
        if (xLambda[2] > xLambda[iPlane]) iPlane = 2;
    }













    ASURA_ASSERT((xLambda[iPlane] > 0.0f) || ( (xLambda[iPlane] == 0.0f) && bInside && ( ((xRayOrigin[iPlane] == xMinCorner[iPlane]) && (xRayDirection[iPlane] < 0.0f)) || ((xRayOrigin[iPlane] == xMaxCorner[iPlane]) && (xRayDirection[iPlane] > 0.0f)) ) ), "Impossible value");

    for (int i = 0; i < 3; i++) {

        if (i != iPlane && xLambda[iPlane] != xLambda[i]) {

            xIntersection[i] = xRayOrigin[i] + xLambda[iPlane] * xRayDirection[i];
            if (xIntersection[i] < xMinCorner[i] || xIntersection[i] > xMaxCorner[i]) return false;
        }
    }


    if (pxHitPosition != NULL) *pxHitPosition = xIntersection;
    if (pfDistance != NULL) *pfDistance = xLambda[iPlane];
    if (pbInside != NULL) *pbInside = bInside;


    if (pxNormal != NULL) {

        pxNormal->Zero();

        if (xRayDirection[iPlane] > 0.0f) {

            pxNormal->SetElement(iPlane, -1.0f);

        } else {

            pxNormal->SetElement(iPlane, 1.0f);
        }
    }

    return true;
}




// match: 0x00CA9EE0
float Asura_Maths::GetMinDistSqdBetweenLineSegmentAndRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xLineSegmentOrigin, const Asura_Vector_3 &xLineSegmentVector)
{
    Asura_Vector_3 xSeparation;
    Asura_Maths::GetLeastOffsetBetweenLineSegmentAndRay(xRayOrigin, xRayDirection, xLineSegmentOrigin, xLineSegmentVector, xSeparation, NULL, NULL);
    return xSeparation.MagnitudeSquared();
}







// match: 0x00CA9FA0
void Asura_Maths::GetLeastOffsetBetweenLineSegmentAndRay(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xLineSegmentOrigin, const Asura_Vector_3 &xLineSegmentVector, Asura_Vector_3 &xOffset, Asura_Vector_3 *pxPositionOnLineSegment, Asura_Vector_3 *pxPositionOnRay)
{



    Asura_Vector_3 xRayToLineSegment = xLineSegmentOrigin - xRayOrigin;
    float fLineSegmentDistanceSqd = xLineSegmentVector * xLineSegmentVector;
    float fB = xLineSegmentVector * xRayDirection;
    const float fC = 1.0f;
    float fD = xLineSegmentVector * xRayToLineSegment;
    float fE = xRayDirection * xRayToLineSegment;
    float fSN;
    float fSD;
    float fTN;
    float fTD;

    float fDenom = fLineSegmentDistanceSqd * fC - fB * fB;
    if (1e-6f > Asura_Maths::Abs(fDenom)) {


        fSD = fC;
        fTD = fC;
        fSN = 0.0f;
        fTN = fE;

    } else {


        fSD = fDenom;
        fTD = fDenom;
        fSN = fB * fE - fC * fD;
        fTN = fLineSegmentDistanceSqd * fE - fB * fD;


        if (0.0f > fSN) {

            fSN = 0.0f;
            fTN = fE;
            fTD = fC;


        } else if (fSN > fSD) {

            fSN = fSD;
            fTN = fE + fB;
            fTD = fC;
        }
    }

    float fSC;
    float fTC;



    if (0.0f > fTN) {

        fTC = 0.0f;

        if (0.0f > -fD) {

            fSC = 0.0f;


        } else if (-fD > fLineSegmentDistanceSqd) {

            fSC = 1.0f;

        } else {

            fSC = -fD / fLineSegmentDistanceSqd;
        }

    } else {

        fTC = fTN / fTD;
        fSC = fSN / fSD;
    }

    xOffset = xRayToLineSegment + xLineSegmentVector * fSC - xRayDirection * fTC;
    if (pxPositionOnLineSegment != NULL) {

        *pxPositionOnLineSegment = xLineSegmentOrigin + xLineSegmentVector * fSC;
    }
    if (pxPositionOnRay != NULL) {

        *pxPositionOnRay = xRayOrigin + xRayDirection * fTC;
    }
}







// match: 0x00CAA430
bool Asura_Maths::RayIntersectsCylinder(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xCylinderStart, const Asura_Vector_3 &xCylinderVector, const float fCylinderRadius, float *pfDistance, int *piHitFace)
{








    Asura_Vector_3 xNormalisedCylinderAxis(xCylinderVector);
    const float fCylinderLength = xNormalisedCylinderAxis.Normalise();

    const float fRadiusSquared = fCylinderRadius * fCylinderRadius;

    const float fRayDotCylinderAxis = xRayDirection * xNormalisedCylinderAxis;

    Asura_Vector_3 xRayToCylinderStart = xCylinderStart - xRayOrigin;
    const float fDistanceToCylinderStartAlongAxis = xRayToCylinderStart * xNormalisedCylinderAxis;
    if (fDistanceToCylinderStartAlongAxis > 0.0f) {


        if (0.0f > fRayDotCylinderAxis) {


            return false;

        } else {


            const float fIntersectionDistance = fDistanceToCylinderStartAlongAxis / fRayDotCylinderAxis;
            Asura_Vector_3 xIntersectionPoint = xRayOrigin + xRayDirection * fIntersectionDistance;
            const float fDistanceOnCapSquared = (xIntersectionPoint - xCylinderStart).MagnitudeSquared();
            if (fRadiusSquared >= fDistanceOnCapSquared) {

                if (pfDistance != NULL) *pfDistance = fIntersectionDistance;
                if (piHitFace != NULL) *piHitFace = -1;
                return true;
            }
        }
    }

    Asura_Vector_3 xCylinderEnd = xCylinderStart + xCylinderVector;
    Asura_Vector_3 xRayToCylinderEnd = xCylinderEnd - xRayOrigin;
    const float fDistanceToCylinderEndAlongAxis = xRayToCylinderEnd * xNormalisedCylinderAxis;
    if (0.0f > fDistanceToCylinderEndAlongAxis) {


        if (fRayDotCylinderAxis > 0.0f) {


            return false;

        } else {


            const float fIntersectionDistance = fDistanceToCylinderEndAlongAxis / fRayDotCylinderAxis;
            Asura_Vector_3 xIntersectionPoint = xRayOrigin + xRayDirection * fIntersectionDistance;
            const float fDistanceOnCapSquared = (xIntersectionPoint - xCylinderEnd).MagnitudeSquared();
            if (fRadiusSquared >= fDistanceOnCapSquared) {

                if (pfDistance != NULL) *pfDistance = fIntersectionDistance;
                if (piHitFace != NULL) *piHitFace = 1;
                return true;
            }
        }
    }


    Asura_Vector_3 xPerpendicularDirection = xRayDirection ^ xNormalisedCylinderAxis;
    const float fPerpendicularLength = xPerpendicularDirection.Normalise();
    if (fPerpendicularLength == 0.0f) {




        Asura_Vector_3 xVectorToAxis = xNormalisedCylinderAxis * fDistanceToCylinderStartAlongAxis - xRayToCylinderStart;
        const float fDistanceToAxisSquared = xVectorToAxis.MagnitudeSquared();
        if (fRadiusSquared >= fDistanceToAxisSquared) {

            if (pfDistance != NULL) *pfDistance = 0.0f;
            if (piHitFace != NULL) *piHitFace = 0;
            return true;

        } else {

            return false;
        }
    }

    const float fShortestDistanceToAxis = xRayToCylinderStart * xPerpendicularDirection;
    const float fShortestDistanceToAxisSquared = fShortestDistanceToAxis * fShortestDistanceToAxis;
    if (fRadiusSquared >= fShortestDistanceToAxisSquared) {






        Asura_Vector_3 xD1 = xRayToCylinderStart ^ xNormalisedCylinderAxis;
        const float fDistanceToClosestPoint = xD1 * xPerpendicularDirection / fPerpendicularLength;


        Asura_Vector_3 xD2 = xPerpendicularDirection ^ xNormalisedCylinderAxis;
        const float fS = Asura_Maths::Abs(Asura_Maths::Sqrt(fRadiusSquared - fShortestDistanceToAxisSquared) / (xRayDirection * xD2));
        const float fFirstIntersectionDistance = fDistanceToClosestPoint - fS;
        if (0.0f > fFirstIntersectionDistance) {

            const float fSecondIntersectionDistance = fDistanceToClosestPoint + fS;

            if (0.0f > fSecondIntersectionDistance) {


                return false;

            } else {


                if (fDistanceToCylinderStartAlongAxis > 0.0f) {


                    return false;
                }

                if (0.0f > fDistanceToCylinderEndAlongAxis) {


                    return false;
                }


                if (pfDistance != NULL) *pfDistance = 0.0f;
                if (piHitFace != NULL) *piHitFace = 0;
                return true;
            }

        } else {

            Asura_Vector_3 xIntersectionPoint = xRayOrigin + xRayDirection * fFirstIntersectionDistance;
            Asura_Vector_3 xCylinderStartToIntersection = xIntersectionPoint - xCylinderStart;
            const float fIntersectionDistanceAlongCylinder = xCylinderStartToIntersection * xNormalisedCylinderAxis;
            if (0.0f > fIntersectionDistanceAlongCylinder || fIntersectionDistanceAlongCylinder > fCylinderLength) {

                return false;
            }
            if (pfDistance != NULL) {

                *pfDistance = fFirstIntersectionDistance;
            }
            if (piHitFace != NULL) {

                *piHitFace = 0;
            }
            return true;
        }
    }

    return false;
}









// data: 0x01A483B0
Asura_LOS_OutputData Asura_LOS::s_xData;






















// match: 0x00CAAC70
void Asura_LOS::Initialise()
{














    Asura_Primitive_Render::RegisterCategory("LOS", false);
}



// match: 0x00CAACD0
void Asura_LOS::Shutdown()
{
}



// match: 0x00CAAD00
void Asura_LOS::BeginFrame()
{



















}



// match: 0x00CAAD30
const Asura_LOS_OutputData *Asura_LOS::TestAgainstEverything(const Asura_LOS_InputData *pxInputData)
{
    bool bHitEnvironment;
    Asura_LOS::s_xData.Reset(pxInputData->m_fInitialMaximumRange);


    bHitEnvironment = Asura_Physics_Environment::FindPolyInLOS(pxInputData, &Asura_LOS::s_xData);




    if (bHitEnvironment) {

        Asura_LOS_InputData xRefinedInputData(*pxInputData);



        xRefinedInputData.m_fInitialMaximumRange = Asura_LOS::s_xData.m_fDistanceToIntersection;
        Asura_Entity_System::FindEntityInLOS(&xRefinedInputData, &Asura_LOS::s_xData);


        Asura_LOS::s_xData.m_bHitEnvironment = Asura_LOS::s_xData.m_uHitEntity == 0u;

    } else {


        Asura_Entity_System::FindEntityInLOS(pxInputData, &Asura_LOS::s_xData);
    }







    Asura_LOS::AddPrimitiveRenderArrow(pxInputData, 0x20FF0000);

    return &Asura_LOS::s_xData;
}



// match: 0x00CAB040
const Asura_LOS_OutputData *Asura_LOS::TestAgainstEnvironment(const Asura_LOS_InputData *pxInputData)
{

    Asura_LOS::s_xData.Reset(pxInputData->m_fInitialMaximumRange);

    Asura_LOS::s_xData.m_bHitEnvironment = Asura_Physics_Environment::FindPolyInLOS(pxInputData, &Asura_LOS::s_xData);










    Asura_LOS::AddPrimitiveRenderArrow(pxInputData, 0x20FFFF00);

    return &Asura_LOS::s_xData;
}



// match: 0x00CAB0D0
const Asura_LOS_OutputData *Asura_LOS::TestAgainstEntities(const Asura_LOS_InputData *pxInputData)
{

    Asura_LOS::s_xData.Reset(pxInputData->m_fInitialMaximumRange);


    Asura_Entity_System::FindEntityInLOS(pxInputData, &Asura_LOS::s_xData);







    Asura_LOS::AddPrimitiveRenderArrow(pxInputData, 0x20FF8000);

    return &Asura_LOS::s_xData;
}
// match: 0x00CAB160
void Asura_LOS::AddPrimitiveRenderArrow(const Asura_LOS_InputData *pxInputData, const unsigned int uARGB)
{

    const Asura_Vector_3 &xOrigin = pxInputData->m_xOrigin;
    Asura_Vector_3 xHitpoint = xOrigin + pxInputData->m_xDirection * Asura_LOS::s_xData.m_fDistanceToIntersection;
    Asura_Primitive_Render::SetRenderParams(1.0f, 0x1A350, true);
    Asura_Primitive_Render::DrawArrowWorld(xOrigin, xHitpoint, uARGB, 0.125f, 0.0f);

}


























































































































































// match: 0x00CAB330
void Asura_LOS_OutputData::Reset(float fInitialMaximumRange)
{
    m_fDistanceToIntersection = fInitialMaximumRange;
    m_uHitEntity = 0u;
    m_iHitBoneID = -1;
    m_iHitAttachmentID = -1;
    m_usPolyFlags = 0;
    m_xNormal = Asura_Maths::ZeroVector3;
    m_bHitEnvironment = false;
    m_bStartedInside = false;

    m_uMaterialResponseHashID = 0u;
}




// match: 0x00CAB3F0
void Asura_LOS_InputData::Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore)
{
    m_xOrigin = xOrigin;
    m_xDirection = xDirection;
    m_uEntityToIgnore = uEntityToIgnore;
    m_fInitialMaximumRange = LargeFloat;
    m_uFlags = 0u;
    m_uPolyFlagsToIgnore = 8u;
    m_uPolyFlagsToTestFor = 0xFFFFFFFF;

    ASURA_ASSERT(uEntityToIgnore != ASURA_GUID_UNREGISTERED, "ASURA_GUID_UNREGISTERED passed into Asura_LOS_InputData::Initialise as the entity to ignore. To ignore nothing pass Asura_LOS::uNO_ENTITY.");
}
// match: 0x00CAB500
void Asura_LOS_InputData::Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange)
{
    m_xOrigin = xOrigin;
    m_xDirection = xDirection;
    m_uEntityToIgnore = uEntityToIgnore;
    m_fInitialMaximumRange = fMaxRange;
    m_uFlags = 0u;
    m_uPolyFlagsToIgnore = 8u;
    m_uPolyFlagsToTestFor = 0xFFFFFFFF;

    ASURA_ASSERT(uEntityToIgnore != ASURA_GUID_UNREGISTERED, "ASURA_GUID_UNREGISTERED passed into Asura_LOS_InputData::Initialise as the entity to ignore. To ignore nothing pass Asura_LOS::uNO_ENTITY.");
}
// match: 0x00CAB610
void Asura_LOS_InputData::Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const bool bBoundingBoxOnly)
{
    m_xOrigin = xOrigin;
    m_xDirection = xDirection;
    m_uEntityToIgnore = uEntityToIgnore;
    m_fInitialMaximumRange = LargeFloat;
    m_uFlags = 0u;
    m_bBoundingBoxOnly = bBoundingBoxOnly;
    m_uPolyFlagsToIgnore = 8u;
    m_uPolyFlagsToTestFor = 0xFFFFFFFF;

    ASURA_ASSERT(uEntityToIgnore != ASURA_GUID_UNREGISTERED, "ASURA_GUID_UNREGISTERED passed into Asura_LOS_InputData::Initialise as the entity to ignore. To ignore nothing pass Asura_LOS::uNO_ENTITY.");
}
// match: 0x00CAB740
void Asura_LOS_InputData::Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly)
{
    m_xOrigin = xOrigin;
    m_xDirection = xDirection;
    m_uEntityToIgnore = uEntityToIgnore;
    m_fInitialMaximumRange = fMaxRange;
    m_uFlags = 0u;
    m_bBoundingBoxOnly = bBoundingBoxOnly;
    m_uPolyFlagsToIgnore = 8u;
    m_uPolyFlagsToTestFor = 0xFFFFFFFF;

    ASURA_ASSERT(uEntityToIgnore != ASURA_GUID_UNREGISTERED, "ASURA_GUID_UNREGISTERED passed into Asura_LOS_InputData::Initialise as the entity to ignore. To ignore nothing pass Asura_LOS::uNO_ENTITY.");
}
// match: 0x00CAB870
void Asura_LOS_InputData::Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly, const unsigned int uFlagsToIgnore)
{
    m_xOrigin = xOrigin;
    m_xDirection = xDirection;
    m_uEntityToIgnore = uEntityToIgnore;
    m_fInitialMaximumRange = fMaxRange;
    m_uFlags = 0u;
    m_bBoundingBoxOnly = bBoundingBoxOnly;
    m_uPolyFlagsToIgnore = uFlagsToIgnore;
    m_uPolyFlagsToTestFor = 0xFFFFFFFF;

    ASURA_ASSERT(uEntityToIgnore != ASURA_GUID_UNREGISTERED, "ASURA_GUID_UNREGISTERED passed into Asura_LOS_InputData::Initialise as the entity to ignore. To ignore nothing pass Asura_LOS::uNO_ENTITY.");
}
// match: 0x00CAB9A0
void Asura_LOS_InputData::Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly, const unsigned int uFlagsToIgnore, const unsigned int uFlagsToTestFor)
{
    m_xOrigin = xOrigin;
    m_xDirection = xDirection;
    m_uEntityToIgnore = uEntityToIgnore;
    m_fInitialMaximumRange = fMaxRange;
    m_uFlags = 0u;
    m_bBoundingBoxOnly = bBoundingBoxOnly;
    m_uPolyFlagsToIgnore = uFlagsToIgnore;
    m_uPolyFlagsToTestFor = uFlagsToTestFor;







    ASURA_ASSERT(m_uPolyFlagsToTestFor, "");
    ASURA_ASSERT(uEntityToIgnore != ASURA_GUID_UNREGISTERED, "ASURA_GUID_UNREGISTERED passed into Asura_LOS_InputData::Initialise as the entity to ignore. To ignore nothing pass Asura_LOS::uNO_ENTITY.");
}
