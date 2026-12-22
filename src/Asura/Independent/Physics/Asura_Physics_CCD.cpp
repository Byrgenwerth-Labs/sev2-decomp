#include "Physics/Asura_Physics_CCD.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_EnvironmentCache.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Core/Asura_Maths.h"

static const float fAXIALLYALIGNED_DIST_THRESHOLD = 0.005f;
static const float fCLIPPING_EPSILON = 1e-8f;














// match: 0x010DF900
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static unsigned int ClipPolyToPlane(Asura_AVector3 *pxInVertices, unsigned int uNumberOfVertices, Asura_AVector3 *pxOutVertices, Asura_AVector3 &xPlaneNormal, float fPlaneConstant)
{




    unsigned int uNewVertexCount = 0;

    float fDot[9];

    {
        bool bAllNegative = true;
        for (unsigned int u = 0; u < uNumberOfVertices; u++) {

            fDot[u] = (pxInVertices[u] * xPlaneNormal) + fPlaneConstant;
            if (fDot[u] >= 0.0f) {

                bAllNegative = false;
            }
        }


        if (bAllNegative) { return 0; }
    }

    for (unsigned int u = 0; u < uNumberOfVertices; u++) {

        unsigned int v = (u != 0) ? (u - 1) : (uNumberOfVertices - 1);

        if (fDot[u] < 0.0f) {

            if (fDot[v] >= 0.0f) {



                Asura_AVector3 xEdge = pxInVertices[v] - pxInVertices[u];






                float f = Asura_Maths::Max(xEdge * xPlaneNormal, fCLIPPING_EPSILON);
                float fLambda = fDot[v] / f;


                if (fLambda < 0.0f) { fLambda = 0.0f; }
                if (fLambda > 1.0f) { fLambda = 1.0f; }

                pxOutVertices[uNewVertexCount] = pxInVertices[v] - (xEdge * fLambda);
                uNewVertexCount++;
            }

        } else {

            if (fDot[v] < 0.0f) {



                Asura_AVector3 xEdge = pxInVertices[u] - pxInVertices[v];






                float f = Asura_Maths::Max(xEdge * xPlaneNormal, fCLIPPING_EPSILON);
                float fLambda = fDot[u] / f;


                if (fLambda < 0.0f) { fLambda = 0.0f; }
                if (fLambda > 1.0f) { fLambda = 1.0f; }

                pxOutVertices[uNewVertexCount] = pxInVertices[u] - (xEdge * fLambda);
                uNewVertexCount++;
            }


            pxOutVertices[uNewVertexCount] = pxInVertices[u];
            uNewVertexCount++;
        }
    }


    return uNewVertexCount;
}
// match: 0x010DEE30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static unsigned int ClipEdgeToPlane(Asura_AVector3 *pxInVertices, Asura_AVector3 *pxOutVertices, Asura_AVector3 &xPlaneNormal, float fPlaneConstant)
{
    float fDot0 = (pxInVertices[0] * xPlaneNormal) + fPlaneConstant;
    float fDot1 = (pxInVertices[1] * xPlaneNormal) + fPlaneConstant;
    bool bVert0Behind = fDot0 < 0.0f;
    bool bVert1Behind = fDot1 < 0.0f;
    if (bVert0Behind && bVert1Behind) {
        return 0;
    } else if (bVert0Behind) {
        Asura_AVector3 xEdge = pxInVertices[1] - pxInVertices[0];
        float f = Asura_Maths::Max(xEdge * xPlaneNormal, fCLIPPING_EPSILON);
        float fLambda = fDot1 / f;
        if (fLambda < 0.0f) {
            fLambda = 0.0f;
        }
        if (fLambda > 1.0f) {
            fLambda = 1.0f;
        }
        pxOutVertices[0] = pxInVertices[1] - (xEdge * fLambda);
        pxOutVertices[1] = pxInVertices[1];
        return 2;
    } else if (bVert1Behind) {
        Asura_AVector3 xEdge = pxInVertices[0] - pxInVertices[1];
        float f = Asura_Maths::Max(xEdge * xPlaneNormal, fCLIPPING_EPSILON);
        float fLambda = fDot0 / f;
        if (fLambda < 0.0f) {
            fLambda = 0.0f;
        }
        if (fLambda > 1.0f) {
            fLambda = 1.0f;
        }
        pxOutVertices[0] = pxInVertices[0];
        pxOutVertices[1] = pxInVertices[0] - (xEdge * fLambda);
        return 2;
    } else {
        pxOutVertices[0] = pxInVertices[0];
        pxOutVertices[1] = pxInVertices[1];
        return 2;
    }
}






























// match: 0x010DF2C0
static unsigned int ClipPolyToPoly(const Asura_AVector3 *pxClipperVertices, const unsigned int uNumberOfClipperVertices, const Asura_AVector3 *pxClippeeVertices, unsigned int uNumberOfClippeeVertices, Asura_AVector3 *pxClippedVertices)
{


    if (uNumberOfClipperVertices < 3) {
        ASURA_ASSERT(false, "Too few verts in clipper poly");
        return 0;
    }



    if (uNumberOfClippeeVertices < 3) {
        ASURA_ASSERT(false, "Too few verts in clippee poly");
        return 0;
    }



    Asura_AVector3 xClipperNormal = (pxClipperVertices[1] - pxClipperVertices[0]) ^ (pxClipperVertices[2] - pxClipperVertices[0]);
    float fMagnitude = xClipperNormal.NormaliseReturningMagnitude();
    if (fMagnitude == 0.0f) {
        ASURA_ASSERT(false, "Clipper poly is degenerate");
        return 0;
    }

    unsigned int uNumberOfClippedVertices = uNumberOfClippeeVertices;
    Asura_Mem::Copy(pxClippedVertices, pxClippeeVertices, uNumberOfClippeeVertices * sizeof(Asura_AVector3));
    Asura_AVector3 axBuffer[10];
    unsigned int uStart = uNumberOfClipperVertices - 1;
    Asura_AVector3 xCentre = pxClipperVertices[0] + pxClipperVertices[1] + pxClipperVertices[2] + pxClipperVertices[3];
    xCentre *= 0.25f;
    for (unsigned int uEnd = 0; uEnd < uNumberOfClipperVertices; uStart = uEnd++) {
        Asura_AVector3 xEdgeStart = pxClipperVertices[uStart];
        Asura_AVector3 xEdgeEnd = pxClipperVertices[uEnd];
        Asura_AVector3 xPlaneNormal = (xEdgeEnd - xEdgeStart) ^ xClipperNormal;
        float fPlaneNormalMagnitude = xPlaneNormal.NormaliseReturningMagnitude();

















        ASURA_ASSERT(fPlaneNormalMagnitude != 0, "edge parallel to normal!");
        float fPlaneConstant = (-xEdgeStart) * xPlaneNormal;
        if (((xCentre * xPlaneNormal) + fPlaneConstant) < 0.0f) {
            xPlaneNormal = -xPlaneNormal;
            fPlaneConstant = -fPlaneConstant;
        }
        if (((xCentre * xPlaneNormal) + fPlaneConstant) < 0.0f) {
            return 0;
        }
        uNumberOfClippedVertices = ClipPolyToPlane(pxClippedVertices, uNumberOfClippedVertices, axBuffer, xPlaneNormal, fPlaneConstant);
        if (uNumberOfClippedVertices > 8) {
            return 0;
        }
        Asura_Mem::Copy(pxClippedVertices, axBuffer, uNumberOfClippedVertices * sizeof(Asura_AVector3));
        if (uNumberOfClippedVertices == 0) {
            return 0;
        }
    }
    return uNumberOfClippedVertices;
}









// match: 0x010DE910
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static unsigned int ClipEdgeToPoly(const Asura_AVector3 *pxClipperVertices, const unsigned int uNumberOfClipperVertices, const Asura_AVector3 *pxClippeeVertices, Asura_AVector3 *pxClippedVertices)
{
    unsigned int uNumberOfClippeeVertices = 2;


    if (uNumberOfClipperVertices < 3) {

        ASURA_ASSERT(false, "Too few verts in clipper poly");
        return 0;
    }

    Asura_AVector3 xClipperNormal = (pxClipperVertices[1] - pxClipperVertices[0]) ^ (pxClipperVertices[2] - pxClipperVertices[0]);
    xClipperNormal.Normalise();

    unsigned int uNumberOfClippedVertices = uNumberOfClippeeVertices;


    Asura_Mem::Copy(pxClippedVertices, pxClippeeVertices, uNumberOfClippeeVertices * sizeof(Asura_AVector3));

    Asura_AVector3 axBuffer[2];


    unsigned int uStart = uNumberOfClipperVertices - 1;

    Asura_AVector3 xCentre = pxClipperVertices[0] + pxClipperVertices[1] + pxClipperVertices[2] + pxClipperVertices[3];

    xCentre *= 0.25f;

    for (unsigned int uEnd = 0; uEnd < uNumberOfClipperVertices; uStart = uEnd++) {

        Asura_AVector3 xEdgeStart = pxClipperVertices[uStart];
        Asura_AVector3 xEdgeEnd = pxClipperVertices[uEnd];

        Asura_AVector3 xPlaneNormal = (xEdgeEnd - xEdgeStart) ^ xClipperNormal;






        float fMagnitude = xPlaneNormal.NormaliseReturningMagnitude();

        ASURA_ASSERT(fMagnitude != 0, "edge parallel to normal!");

        float fPlaneConstant = (-xEdgeStart) * xPlaneNormal;


        if (((xCentre * xPlaneNormal) + fPlaneConstant) < 0.0f) {

            xPlaneNormal = -xPlaneNormal;
            fPlaneConstant = -fPlaneConstant;
        }
        if (((xCentre * xPlaneNormal) + fPlaneConstant) < 0.0f) {

            return 0;
        }

        uNumberOfClippedVertices = ClipEdgeToPlane(pxClippedVertices, axBuffer, xPlaneNormal, fPlaneConstant);

        if (uNumberOfClippedVertices == 0) {

            return 0;
        }

        Asura_Mem::Copy(pxClippedVertices, axBuffer, uNumberOfClippedVertices * sizeof(Asura_AVector3));

    }

    return uNumberOfClippedVertices;
}
// match: 0x010DE1B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static void ProjectVertexOntoEdge(const Asura_AVector3 &xVertex, const Asura_AVector3 *pxEdge, Asura_AVector3 &xProjectedVertex)
{
    Asura_AVector3 xAlongEdge = pxEdge[1] - pxEdge[0];
    Asura_AVector3 xEdgeToVertex = xVertex - pxEdge[0];

    const float fLengthOfEdgeSquared = xAlongEdge.MagnitudeSquared();

    if (fLengthOfEdgeSquared > 0.0f) {


        float fLambda = (xAlongEdge * xEdgeToVertex) / fLengthOfEdgeSquared;

        fLambda = Asura_Maths::ClampToRange(fLambda, 0.0f, 1.0f);

        xProjectedVertex = pxEdge[0] + (xAlongEdge * fLambda);

    } else {

        xProjectedVertex = pxEdge[0];
    }
}
// match: 0x010DE470
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static void ProjectEdgeOntoEdge(const Asura_AVector3 *pxEdgeA, const Asura_AVector3 *pxEdgeB, Asura_AVector3 &xProjectedVertexA, Asura_AVector3 &xProjectedVertexB) {
    Asura_AVector3 xAlongEdgeA = pxEdgeA[1] - pxEdgeA[0];
    Asura_AVector3 xAlongEdgeB = pxEdgeB[1] - pxEdgeB[0];

    Asura_AVector3 xBetweenEdges = xAlongEdgeA ^ xAlongEdgeB;

    Asura_AVector3 xM = xBetweenEdges ^ xAlongEdgeB;

    float fLambda = ((pxEdgeB[0] - pxEdgeA[0]) * xM) / (xAlongEdgeA * xM);

    fLambda = Asura_Maths::ClampToRange(fLambda, 0.0f, 1.0f);

    xProjectedVertexA = pxEdgeA[0] + (xAlongEdgeA * fLambda);

    ProjectVertexOntoEdge(xProjectedVertexA, pxEdgeB, xProjectedVertexB);
}
// match: 0x010DE6B0
static void ProjectVertexOntoFace(const Asura_AVector3 &xVertex, const Asura_AVector3 *pxFace, Asura_AVector3 &xProjectedVertex)
{
    Asura_AVector3 xFaceNormal = (pxFace[1] - pxFace[0]) ^ (pxFace[2] - pxFace[0]);


    xFaceNormal.Normalise();

    float fDistanceFromFace = (xVertex - pxFace[0]) * xFaceNormal;

    xProjectedVertex = xVertex - (xFaceNormal * fDistanceFromFace);
}
// match: 0x010DE7F0
static unsigned int ProjectEdgeOntoFace(const Asura_AVector3 *pxEdge, const Asura_AVector3 *pxFace, Asura_AVector3 *pxProjectedVerticesEdge, Asura_AVector3 *pxProjectedVerticesFace, unsigned int uNumberOfVertsInFace)
{
    unsigned int uNumberOfPoints = ClipEdgeToPoly(pxFace, uNumberOfVertsInFace, pxEdge, pxProjectedVerticesEdge);
    if (uNumberOfPoints < 2) {
        return 0;
    }





    ASURA_ASSERT(uNumberOfPoints == 2, "Code Bug: Not an Edge any more");
    for (unsigned int u = 0; u < uNumberOfPoints; u++) {
        ProjectVertexOntoFace(pxProjectedVerticesEdge[u], pxFace, pxProjectedVerticesFace[u]);
    }
    return uNumberOfPoints;
}



// match: 0x010DF200
static unsigned int ProjectFaceOntoFace(const Asura_AVector3 *pxFaceA, const Asura_AVector3 *pxFaceB, Asura_AVector3 *pxProjectedVerticesFaceA, Asura_AVector3 *pxProjectedVerticesFaceB, unsigned int uNumberOfVertsInFaceA, unsigned int uNumberOfVertsInFaceB)
{
    unsigned int uNumberOfPoints = ClipPolyToPoly(pxFaceA, uNumberOfVertsInFaceA, pxFaceB, uNumberOfVertsInFaceB, pxProjectedVerticesFaceB);

    if (uNumberOfPoints <= 2) {


        return 0;
    }

    for (unsigned int u = 0; u < uNumberOfPoints; u++) {

        ProjectVertexOntoFace(pxProjectedVerticesFaceB[u], pxFaceA, pxProjectedVerticesFaceA[u]);
    }


    return uNumberOfPoints;
}

// match: 0x010DDBD0
unsigned int Asura_Physics_CCD::FindContactPointsFromSupportFeatures(Asura_AVector3 *pxContactPointsForA, Asura_AVector3 *pxContactPointsForB, const Asura_Physics_RigidBodyInstance *pxInstanceA, const Asura_Physics_RigidBodyInstance *pxInstanceB, const Asura_AVector3 &xAxis)
{


    Asura_AVector3 axSupportPointsForA[4];
    Asura_AVector3 axSupportPointsForB[4];

    unsigned int uNumberOfSupportPointsForA = pxInstanceA->GetSupportFeature(axSupportPointsForA, xAxis);
    unsigned int uNumberOfSupportPointsForB = pxInstanceB->GetSupportFeature(axSupportPointsForB, -xAxis);


    switch (uNumberOfSupportPointsForA) {

    default:
        {
            ASURA_ASSERT(false, "Unhandled number of support points");
            return 0;
        }

    case 1:
        {
            pxContactPointsForA[0] = axSupportPointsForA[0];

            switch (uNumberOfSupportPointsForB) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForB[0] = axSupportPointsForB[0];
                    return 1;
                }
            case 2:
                {
                    ProjectVertexOntoEdge(axSupportPointsForA[0], axSupportPointsForB, pxContactPointsForB[0]);
                    return 1;
                }
            case 4:
                {
                    ProjectVertexOntoFace(axSupportPointsForA[0], axSupportPointsForB, pxContactPointsForB[0]);
                    return 1;
                }
            }
        }
    case 2:
        {
            switch (uNumberOfSupportPointsForB) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForB[0] = axSupportPointsForB[0];
                    ProjectVertexOntoEdge(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForA[0]);
                    return 1;
                }
            case 2:
                {
                    ProjectEdgeOntoEdge(axSupportPointsForA, axSupportPointsForB, pxContactPointsForA[0], pxContactPointsForB[0]);
                    return 1;
                }
            case 4:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForA, pxContactPointsForB, 4);
                }
            }
        }

    case 4:
        {
            switch (uNumberOfSupportPointsForB) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForB[0] = axSupportPointsForB[0];
                    ProjectVertexOntoFace(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForA[0]);
                    return 1;
                }
            case 2:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForB, axSupportPointsForA, pxContactPointsForB, pxContactPointsForA, 4);
                }

            case 4:
                {
                    return ProjectFaceOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForA, pxContactPointsForB, 4, 4);
                }
            }
        }
    }


}
// match: 0x010DFD70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_CCD::FindPenetration_OBBVsOBB(const Asura_OBB &xObjectA, const Asura_OBB &xObjectB, float &fPenetration, Asura_AVector3 &xAxis) {
    const Asura_AMatrix3x3 &xObjectAOrient = xObjectA.GetOrientation();
    const Asura_AMatrix3x3 &xObjectBOrient = xObjectB.GetOrientation();





    const unsigned int uNumberOfSeparatingAxes = 15;


    Asura_AVector3 axAxes[uNumberOfSeparatingAxes] = {

            xObjectAOrient.GetColumn0(),
            xObjectAOrient.GetColumn1(),
            xObjectAOrient.GetColumn2(),

            xObjectBOrient.GetColumn0(),
            xObjectBOrient.GetColumn1(),
            xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn2()
    };

    unsigned int uBestAxis = uNumberOfSeparatingAxes;
    float fBestMinSeparation = LargeFloat;

    for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++) {

        float fMinA = 0.0f;
        float fMaxA = 0.0f;
        float fMinB = 0.0f;
        float fMaxB = 0.0f;

        if (axAxes[u].MagnitudeSquared() < 0.001f) continue;



        axAxes[u].Normalise();

        xObjectA.GetExtentsAlongAxis(axAxes[u], fMinA, fMaxA);
        xObjectB.GetExtentsAlongAxis(axAxes[u], fMinB, fMaxB);

        float fMinSeparation = Asura_Maths::Min(fMaxA - fMinB, fMaxB - fMinA);

        if (fMinSeparation < 0.0f) { return false; }

        if (fMinSeparation < fBestMinSeparation) {

            uBestAxis = u;
            fBestMinSeparation = fMinSeparation;
        }
    }

    if (uBestAxis == uNumberOfSeparatingAxes) {

        return false;
    }

    fPenetration = fBestMinSeparation;
    xAxis = axAxes[uBestAxis];


    Asura_AVector3 xAToB = xObjectB.GetCentre() - xObjectA.GetCentre();
    if ((xAxis * xAToB) > 0.0f) { xAxis = -xAxis; }


    return true;
}
// match: 0x010E0390
bool Asura_Physics_CCD::FindPenetration_SphereVsTri(const Asura_Physics_Tri &xTri, const Asura_AVector3 &xSphereCentre, const float fRadius, float &fPenetration, Asura_AVector3 &xPenetrationAxis, Asura_AVector3 &xContactPoint)
{
    const Asura_AVector3 *xTriVerts = xTri.GetVertexArray();
    Asura_AVector3 xNearestPoint;
    Asura_Maths::FindClosestPointOnTriangle(xSphereCentre, xTriVerts[0], xTriVerts[1], xTriVerts[2], xNearestPoint);
    xPenetrationAxis = xSphereCentre - xNearestPoint;
    if (xPenetrationAxis.MagnitudeSquared() > (fRadius * fRadius)) {
        return false;
    }
    Asura_AVector3 xNormal;
    xTri.GetUnnormalisedNormal(xNormal);
    if ((xPenetrationAxis * xNormal) < 0.0f) {
        return false;
    }
    xContactPoint = xNearestPoint;
    float fSeparation = xPenetrationAxis.NormaliseReturningMagnitude();
    fPenetration = fRadius - fSeparation;
    return true;
}







// match: 0x010E0620
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsOBB(const Asura_OBB &xObjectA, const Asura_OBB &xObjectB, const Asura_AVector3 &xRelativeVelocity, float &fTimeToImpact, Asura_AVector3 &xAxisUsed, bool bIgnoreInitialOverlap)
{
    const Asura_AMatrix3x3 &xObjectAOrient = xObjectA.GetOrientation();
    const Asura_AMatrix3x3 &xObjectBOrient = xObjectB.GetOrientation();





    const unsigned int uNumberOfSeparatingAxes = 15;
    Asura_AVector3 axAxes[uNumberOfSeparatingAxes] = {


            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn0(),
            xObjectAOrient.GetColumn1(),
            xObjectAOrient.GetColumn2(),

            xObjectBOrient.GetColumn0(),
            xObjectBOrient.GetColumn1(),
            xObjectBOrient.GetColumn2()
    };

    float fOverlapMinTime = -0.0001f;
    float fOverlapMaxTime = 1.0f;
    unsigned int uBestAxis = uNumberOfSeparatingAxes;

    Asura_AVector3 xAToB = xObjectB.GetCentre() - xObjectA.GetCentre();

    for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++) {

        Asura_AVector3 &xAxis = axAxes[u];






        if (xAxis.MagnitudeSquared() < 0.001f) continue;


        if ((xAxis * xAToB) > 0.0f) { xAxis = -xAxis; }



        xAxis.Normalise();



        float fCentreA = 0.0f;
        float fExtentsA = 0.0f;

        xObjectA.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreA, fExtentsA);

        float fCentreB = 0.0f;
        float fExtentsB = 0.0f;

        xObjectB.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreB, fExtentsB);

        float fRelativeVelocityAlongAxis = xRelativeVelocity * xAxis;

        float fMinkowskiSumMin = fCentreA - fCentreB - fExtentsA - fExtentsB;
        float fMinkowskiSumMax = fCentreA - fCentreB + fExtentsA + fExtentsB;

        float fRayMin = Asura_Maths::Min(0.0f, fRelativeVelocityAlongAxis);
        float fRayMax = Asura_Maths::Max(0.0f, fRelativeVelocityAlongAxis);


        if (((fMinkowskiSumMin + fRayMin) > 0.0f) || ((fMinkowskiSumMax + fRayMax) < 0.0f)) {


            return false;
        }

        if (Asura_Maths::Abs(fRelativeVelocityAlongAxis) > 1e-7f) {

            float fTime1 = -fMinkowskiSumMax / fRelativeVelocityAlongAxis;
            float fTime2 = -fMinkowskiSumMin / fRelativeVelocityAlongAxis;

            float fMinTime = Asura_Maths::Min(fTime1, fTime2);
            float fMaxTime = Asura_Maths::Max(fTime1, fTime2);

            if (fMinTime > fOverlapMinTime) {

                fOverlapMinTime = fMinTime;
                uBestAxis = u;
            }

            fOverlapMaxTime = Asura_Maths::Min(fOverlapMaxTime, fMaxTime);

            if (fOverlapMinTime > fOverlapMaxTime) { return false; }
        }
    }

    if (uBestAxis >= uNumberOfSeparatingAxes) {

        if (bIgnoreInitialOverlap) {

            return false;

        } else {


            fTimeToImpact = 0.0f;


            xAxisUsed = -xRelativeVelocity;
            xAxisUsed.Normalise();
            return true;
        }
    }

    if (fTimeToImpact > fOverlapMinTime) {

        fTimeToImpact = fOverlapMinTime;
        xAxisUsed = axAxes[uBestAxis];
        return true;
    }

    return false;
}

// match: 0x010E0F80
float Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(const Asura_OBB &xOBB, const Asura_AVector3 &xVelocity, const Asura_Physics_Tri &xTri, Asura_AVector3 &xAxisUsed, unsigned int &uFirstPlane, bool &bHitEdge, bool bCheckVelocityVsNormal) {
    bHitEdge = false;


    const float fNoIntersectionTime = 2.0f;









    const unsigned int uNumberOfSeparatingAxes = 13;

    Asura_AVector3 xTriNormal, xTriEdge0, xTriEdge1, xTriEdge2;

    xTri.GetUnnormalisedNormal(xTriNormal);

    if (bCheckVelocityVsNormal) {

        if ((xTriNormal * xVelocity) >= 0.0f) { return fNoIntersectionTime; }
    }


    xTri.GetEdge0(xTriEdge0);
    xTri.GetEdge1(xTriEdge1);
    xTri.GetEdge2(xTriEdge2);

    const Asura_AMatrix3x3 &xObjectOrient = xOBB.GetOrientation();


    Asura_AVector3 axAxes[uNumberOfSeparatingAxes] = {

            xObjectOrient.GetColumn0() ^ xTriEdge0,
            xObjectOrient.GetColumn0() ^ xTriEdge1,
            xObjectOrient.GetColumn0() ^ xTriEdge2,

            xObjectOrient.GetColumn1() ^ xTriEdge0,
            xObjectOrient.GetColumn1() ^ xTriEdge1,
            xObjectOrient.GetColumn1() ^ xTriEdge2,

            xObjectOrient.GetColumn2() ^ xTriEdge0,
            xObjectOrient.GetColumn2() ^ xTriEdge1,
            xObjectOrient.GetColumn2() ^ xTriEdge2,

            xObjectOrient.GetColumn0(),
            xObjectOrient.GetColumn1(),
            xObjectOrient.GetColumn2(),
            xTriNormal
    };


    float fOverlapMinTime = -0.0001f;
    float fOverlapMaxTime = 1.0f;
    unsigned int uBestAxis = uNumberOfSeparatingAxes;

    Asura_AVector3 xRelativeVelocity = xVelocity;

    Asura_AVector3 xAToB = xTri.GetCentre() - xOBB.GetCentre();


    for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++) {

        unsigned int uAxis = uFirstPlane + u;
        if (uAxis >= uNumberOfSeparatingAxes) { uAxis -= uNumberOfSeparatingAxes; }

        Asura_AVector3 &xAxis = axAxes[uAxis];



        if (xAxis.MagnitudeSquared() < 0.001f) continue;


        if ((xAxis * xAToB) > 0.0f) { xAxis = -xAxis; }




        xAxis.Normalise();



        float fCentreA = 0.0f;
        float fExtentsA = 0.0f;

        xOBB.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreA, fExtentsA);

        float fCentreB = 0.0f;
        float fExtentsB = 0.0f;

        xTri.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreB, fExtentsB);

        float fRelativeVelocityAlongAxis = xRelativeVelocity * xAxis;

        float fMinkowskiSumMin = fCentreA - fCentreB - fExtentsA - fExtentsB;
        float fMinkowskiSumMax = fCentreA - fCentreB + fExtentsA + fExtentsB;

        float fRayMin = Asura_Maths::Min(0.0f, fRelativeVelocityAlongAxis);
        float fRayMax = Asura_Maths::Max(0.0f, fRelativeVelocityAlongAxis);


        if (((fMinkowskiSumMin + fRayMin) > 0.0f) || ((fMinkowskiSumMax + fRayMax) < 0.0f)) {


            uFirstPlane = uAxis;
            return fNoIntersectionTime;
        }


        if (Asura_Maths::Abs(fRelativeVelocityAlongAxis) > 1e-7f) {

            float fTime1 = -fMinkowskiSumMax / fRelativeVelocityAlongAxis;
            float fTime2 = -fMinkowskiSumMin / fRelativeVelocityAlongAxis;

            float fMinTime = Asura_Maths::Min(fTime1, fTime2);
            float fMaxTime = Asura_Maths::Max(fTime1, fTime2);


            if (fMinTime > fOverlapMinTime) {

                fOverlapMinTime = fMinTime;
                uBestAxis = uAxis;
            }

            fOverlapMaxTime = Asura_Maths::Min(fOverlapMaxTime, fMaxTime);
        }

        if ((fOverlapMinTime > fOverlapMaxTime) || (fOverlapMaxTime <= 0.0f)) {


            uFirstPlane = uAxis;
            return fNoIntersectionTime;
        }

    }

    if (uBestAxis >= uNumberOfSeparatingAxes) {




        return -1.0f;
    }


    xAxisUsed = axAxes[uBestAxis];

    xAxisUsed.Normalise();

    if (fOverlapMinTime >= 1.0f) {


        return fNoIntersectionTime;

    } else if (fOverlapMinTime >= 0.0f) {



        bHitEdge = (axAxes[12] * xAxisUsed) < 0.999f;

        return fOverlapMinTime;
    }




    return 0.0f;
}








































































// match: 0x010E1E10
bool Asura_Physics_CCD::DoesOBBIntersectTri(const Asura_OBB &xOBB, const Asura_Physics_Tri &xTri, float &fPenetration, Asura_AVector3 &xPenetrationAxis)
{
    const Asura_AMatrix3x3 &xObjectOrient = xOBB.GetOrientation();









    const unsigned int uNumberOfSeparatingAxes = 13;

    Asura_AVector3 xTriNormal, xTriEdge0, xTriEdge1, xTriEdge2;

    xTri.GetUnnormalisedNormal(xTriNormal);
    xTri.GetEdge0(xTriEdge0);
    xTri.GetEdge1(xTriEdge1);
    xTri.GetEdge2(xTriEdge2);
    Asura_AVector3 axAxes[uNumberOfSeparatingAxes] = {


            xObjectOrient.GetColumn0() ^ xTriEdge0,
            xObjectOrient.GetColumn0() ^ xTriEdge1,
            xObjectOrient.GetColumn0() ^ xTriEdge2,

            xObjectOrient.GetColumn1() ^ xTriEdge0,
            xObjectOrient.GetColumn1() ^ xTriEdge1,
            xObjectOrient.GetColumn1() ^ xTriEdge2,

            xObjectOrient.GetColumn2() ^ xTriEdge0,
            xObjectOrient.GetColumn2() ^ xTriEdge1,
            xObjectOrient.GetColumn2() ^ xTriEdge2,

            xObjectOrient.GetColumn0(),
            xObjectOrient.GetColumn1(),
            xObjectOrient.GetColumn2(),
            xTriNormal
    };
    float afSeparationDistance[uNumberOfSeparatingAxes];


    unsigned int uBestAxis = uNumberOfSeparatingAxes;

    Asura_AVector3 xAToB = xTri.GetCentre() - xOBB.GetCentre();

    for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++) {

        afSeparationDistance[u] = LargeFloat / 4.0f;

        Asura_AVector3 &xAxis = axAxes[u];






        if (xAxis.MagnitudeSquared() < 0.001f) continue;


        if ((xAxis * xAToB) > 0.0f) xAxis = -xAxis;

        xAxis.Normalise();



        float fCentreA = 0.0f;
        float fExtentsA = 0.0f;

        xOBB.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreA, fExtentsA);

        float fCentreB = 0.0f;
        float fExtentsB = 0.0f;

        xTri.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreB, fExtentsB);

        const float fMinkowskiSumMin = fCentreA - fCentreB - fExtentsA - fExtentsB;
        const float fMinkowskiSumMax = fCentreA - fCentreB + fExtentsA + fExtentsB;

        const float fRayMin = 0.0f;
        const float fRayMax = 0.0f;


        if ((fMinkowskiSumMin > fRayMax) || (fMinkowskiSumMax < fRayMin)) {


            return false;
        }

        afSeparationDistance[u] = Asura_Maths::Min(fMinkowskiSumMax, -fMinkowskiSumMin);

    }


    float fMinimumDistance = LargeFloat;


    uBestAxis = uNumberOfSeparatingAxes;
    { // PDB block +0x472..+0x513, u
        for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++) {


            if (axAxes[u].MagnitudeSquared() < 0.001f) continue;

            const float f = afSeparationDistance[u];

            if ((f >= 0.0f) && (f < fMinimumDistance)) {

                uBestAxis = u;
                fMinimumDistance = f;
            }
        }
    }

    if (uBestAxis >= uNumberOfSeparatingAxes) {


        ASURA_ASSERT(uBestAxis < uNumberOfSeparatingAxes, "Invalid axis");

        return false;
    }

    fPenetration = fMinimumDistance;
    xPenetrationAxis = axAxes[uBestAxis];



    if ((xPenetrationAxis * xTriNormal) < 0.0f) { return false; }


    return true;
}
// match: 0x010E26B0
bool Asura_Physics_CCD::DoesOBBIntersectTri(const Asura_OBB &xOBB, const Asura_Physics_Tri &xTri)
{
    const Asura_AMatrix3x3 &xObjectOrient = xOBB.GetOrientation();





    const unsigned int uNumberOfSeparatingAxes = 13;

    Asura_AVector3 xTriNormal, xTriEdge0, xTriEdge1, xTriEdge2;

    xTri.GetUnnormalisedNormal(xTriNormal);
    xTri.GetEdge0(xTriEdge0);
    xTri.GetEdge1(xTriEdge1);
    xTri.GetEdge2(xTriEdge2);
    Asura_AVector3 axAxes[uNumberOfSeparatingAxes] = {


            xObjectOrient.GetColumn0() ^ xTriEdge0,
            xObjectOrient.GetColumn0() ^ xTriEdge1,
            xObjectOrient.GetColumn0() ^ xTriEdge2,

            xObjectOrient.GetColumn1() ^ xTriEdge0,
            xObjectOrient.GetColumn1() ^ xTriEdge1,
            xObjectOrient.GetColumn1() ^ xTriEdge2,

            xObjectOrient.GetColumn2() ^ xTriEdge0,
            xObjectOrient.GetColumn2() ^ xTriEdge1,
            xObjectOrient.GetColumn2() ^ xTriEdge2,

            xObjectOrient.GetColumn0(),
            xObjectOrient.GetColumn1(),
            xObjectOrient.GetColumn2(),
            xTriNormal
    };


    Asura_AVector3 xAToB = xTri.GetCentre() - xOBB.GetCentre();

    for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++) {

        Asura_AVector3 &xAxis = axAxes[u];






        if (xAxis.MagnitudeSquared() < 0.001f) continue;


        if ((xAxis * xAToB) > 0.0f) { xAxis = -xAxis; }

        xAxis.Normalise();



        float fCentreA = 0.0f;
        float fExtentsA = 0.0f;

        xOBB.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreA, fExtentsA);

        float fCentreB = 0.0f;
        float fExtentsB = 0.0f;

        xTri.GetCentreAndHalfExtentAlongAxis(xAxis, fCentreB, fExtentsB);

        const float fMinkowskiSumMin = fCentreA - fCentreB - fExtentsA - fExtentsB;
        const float fMinkowskiSumMax = fCentreA - fCentreB + fExtentsA + fExtentsB;

        const float fRayMin = 0.0f;
        const float fRayMax = 0.0f;


        if ((fMinkowskiSumMin > fRayMax) || (fMinkowskiSumMax < fRayMin)) {


            return false;
        }
    }

    for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++) {


        if (axAxes[u].MagnitudeSquared() >= 0.001f) {

            return true;
        }
    }


    return false;
}

// match: 0x010E2D40
bool Asura_Physics_CCD::DoesOBBIntersectSphere(const Asura_OBB &xOBB, const Asura_AVector3 &xSphereCentre, const float fRadius, float &fPenetration, Asura_AVector3 &xPenetrationAxis)
{



    Asura_AVector3 xSphereCentreInOBBSpace = xSphereCentre - xOBB.GetCentre();

    xSphereCentreInOBBSpace = xOBB.GetOrientation().ApplyTranspose(xSphereCentreInOBBSpace);


    const float fSX = xSphereCentreInOBBSpace.GetX();
    const float fSY = xSphereCentreInOBBSpace.GetY();
    const float fSZ = xSphereCentreInOBBSpace.GetZ();

    const float fPX = Asura_Maths::ClampToRange(fSX, -xOBB.GetHalfExtentX(), xOBB.GetHalfExtentX());
    const float fPY = Asura_Maths::ClampToRange(fSY, -xOBB.GetHalfExtentY(), xOBB.GetHalfExtentY());
    const float fPZ = Asura_Maths::ClampToRange(fSZ, -xOBB.GetHalfExtentZ(), xOBB.GetHalfExtentZ());

    Asura_AVector3 xDisp(fPX - fSX, fPY - fSY, fPZ - fSZ);

    float fDistanceSquared = xDisp.MagnitudeSquared();


    if (fDistanceSquared > (fRadius * fRadius)) { return false; }

    if (fDistanceSquared > 0.0f) {

        xPenetrationAxis = xDisp;

        fPenetration = fRadius - xPenetrationAxis.NormaliseReturningMagnitude();

        xPenetrationAxis = xPenetrationAxis * xOBB.GetOrientation();

        return true;

    } else {




        float fX = xOBB.GetHalfExtentX() - Asura_Maths::Abs(fSX);
        float fY = xOBB.GetHalfExtentY() - Asura_Maths::Abs(fSY);
        float fZ = xOBB.GetHalfExtentZ() - Asura_Maths::Abs(fSZ);

        if (fX < fY) {

            if (fX < fZ) {


                fPenetration = fX;
                xPenetrationAxis = Asura_AVector3(-Asura_Maths::Sign(fSX), 0.0f, 0.0f);

            } else {


                fPenetration = fZ;
                xPenetrationAxis = Asura_AVector3(0.0f, 0.0f, -Asura_Maths::Sign(fSZ));
            }

        } else {

            if (fY < fZ) {


                fPenetration = fY;
                xPenetrationAxis = Asura_AVector3(0.0f, -Asura_Maths::Sign(fSY), 0.0f);

            } else {


                fPenetration = fZ;
                xPenetrationAxis = Asura_AVector3(0.0f, 0.0f, -Asura_Maths::Sign(fSZ));
            }
        }

        fPenetration += fRadius;
        xPenetrationAxis = xPenetrationAxis * xOBB.GetOrientation();


        return true;
    }
}


// match: 0x010E3360
unsigned int Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(Asura_AVector3 *pxContactPointsForPrimitive, const Asura_Physics_RigidBodyInstance *pxInstance, const Asura_Physics_Tri &xTri, const Asura_AVector3 &xAxis)
{

    Asura_AVector3 pxContactPointsForB[10];


    Asura_AVector3 axSupportPointsForA[4];
    Asura_AVector3 axSupportPointsForB[4];

    unsigned int uNumberOfSupportPointsForA = pxInstance->GetSupportFeature(axSupportPointsForA, xAxis);
    unsigned int uNumberOfSupportPointsForB = xTri.GetSupportFeature(axSupportPointsForB, -xAxis);


    switch (uNumberOfSupportPointsForA) {

    default:
        {
            ASURA_ASSERT(false, "Unhandled number of support points");
            return 0;
        }

    case 1:
        {
            pxContactPointsForPrimitive[0] = axSupportPointsForA[0];
            return 1;
        }
    case 2:
        {
            switch (uNumberOfSupportPointsForB) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForB[0] = axSupportPointsForB[0];
                    ProjectVertexOntoEdge(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForPrimitive[0]);
                    return 1;
                }
            case 2:
                {
                    ProjectEdgeOntoEdge(axSupportPointsForA, axSupportPointsForB, pxContactPointsForPrimitive[0], pxContactPointsForB[0]);
                    return 1;
                }
            case 3:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForPrimitive, pxContactPointsForB, 3);
                }
            }
        }

    case 4:
        {
            switch (uNumberOfSupportPointsForB) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForB[0] = axSupportPointsForB[0];
                    ProjectVertexOntoFace(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForPrimitive[0]);
                    return 1;
                }
            case 2:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForB, axSupportPointsForA, pxContactPointsForB, pxContactPointsForPrimitive, 4);
                }

            case 3:
                {
                    unsigned int uVerts = ProjectFaceOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForPrimitive, pxContactPointsForB, 4, 3);

                    Asura_AVector3 xFaceNormal = (axSupportPointsForA[1] - axSupportPointsForA[0]) ^ (axSupportPointsForA[2] - axSupportPointsForA[0]);
                    xFaceNormal.Normalise();

                    for (unsigned int uV = 0; uV < uVerts; uV++) {


                        float f = (pxContactPointsForPrimitive[uV] - axSupportPointsForA[0]) * xFaceNormal;


                        ASURA_ASSERT(Asura_Maths::Abs(f) < 0.01f, "Code bug: projection error");
                    }

                    return uVerts;
                }
            }
        }
    }
}
// match: 0x010E39C0
unsigned int Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(Asura_AVector3 *pxContactPointsForPrimitive, Asura_AVector3 *pxContactPointsForTri, const Asura_Physics_RigidBodyInstance *pxInstance, const Asura_Physics_Tri &xTri, const Asura_AVector3 &xAxis)
{


    Asura_AVector3 axSupportPointsForPrimitive[4];
    Asura_AVector3 axSupportPointsForTri[4];

    unsigned int uNumberOfSupportPointsForPrimitive = pxInstance->GetSupportFeature(axSupportPointsForPrimitive, xAxis);
    unsigned int uNumberOfSupportPointsForTri = xTri.GetSupportFeature(axSupportPointsForTri, -xAxis);


    switch (uNumberOfSupportPointsForPrimitive) {

    default:
        {
            ASURA_ASSERT(false, "Unhandled number of support points");
            return 0;
        }

    case 1:
        {
            pxContactPointsForPrimitive[0] = axSupportPointsForPrimitive[0];

            switch (uNumberOfSupportPointsForTri) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForTri[0] = axSupportPointsForTri[0];
                    return 1;
                }
            case 2:
                {
                    ProjectVertexOntoEdge(axSupportPointsForPrimitive[0], axSupportPointsForTri, pxContactPointsForTri[0]);
                    return 1;
                }
            case 3:
                {
                    ProjectVertexOntoFace(axSupportPointsForPrimitive[0], axSupportPointsForTri, pxContactPointsForTri[0]);
                    return 1;
                }
            }
        }
    case 2:
        {
            switch (uNumberOfSupportPointsForTri) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForTri[0] = axSupportPointsForTri[0];
                    ProjectVertexOntoEdge(axSupportPointsForTri[0], axSupportPointsForPrimitive, pxContactPointsForPrimitive[0]);
                    return 1;
                }
            case 2:
                {
                    ProjectEdgeOntoEdge(axSupportPointsForPrimitive, axSupportPointsForTri, pxContactPointsForPrimitive[0], pxContactPointsForTri[0]);
                    return 1;
                }
            case 3:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForPrimitive, axSupportPointsForTri, pxContactPointsForPrimitive, pxContactPointsForTri, 3);
                }
            }
        }

    case 4:
        {
            switch (uNumberOfSupportPointsForTri) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForTri[0] = axSupportPointsForTri[0];
                    ProjectVertexOntoFace(axSupportPointsForTri[0], axSupportPointsForPrimitive, pxContactPointsForPrimitive[0]);
                    return 1;
                }
            case 2:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForTri, axSupportPointsForPrimitive, pxContactPointsForTri, pxContactPointsForPrimitive, 4);
                }

            case 3:
                {
                    return ProjectFaceOntoFace(axSupportPointsForPrimitive, axSupportPointsForTri, pxContactPointsForPrimitive, pxContactPointsForTri, 4, 3);
                }
            }
        }
    }


}
// match: 0x010E3F30
unsigned int Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(Asura_AVector3 *pxContactPointsForPrimitive, const Asura_Physics_MPR_Body *pxPrimitive, const Asura_Physics_Tri &xTri, const Asura_AVector3 &xAxis)
{

    Asura_AVector3 pxContactPointsForB[10];


    Asura_AVector3 axSupportPointsForA[4];
    Asura_AVector3 axSupportPointsForB[4];


    unsigned int uNumberOfSupportPointsForA = 1;
    axSupportPointsForA[0] = pxPrimitive->GetSupportPoint(xAxis, false);
    unsigned int uNumberOfSupportPointsForB = xTri.GetSupportFeature(axSupportPointsForB, -xAxis);



    switch (uNumberOfSupportPointsForA) {

    default:
        {
            ASURA_ASSERT(false, "Unhandled number of support points");
            return 0;
        }

    case 1:
        {
            pxContactPointsForPrimitive[0] = axSupportPointsForA[0];
            return 1;
        }
    case 2:
        {
            switch (uNumberOfSupportPointsForB) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForB[0] = axSupportPointsForB[0];
                    ProjectVertexOntoEdge(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForPrimitive[0]);
                    return 1;
                }
            case 2:
                {
                    ProjectEdgeOntoEdge(axSupportPointsForA, axSupportPointsForB, pxContactPointsForPrimitive[0], pxContactPointsForB[0]);
                    return 1;
                }
            case 3:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForPrimitive, pxContactPointsForB, 3);
                }
            }
        }

    case 4:
        {
            switch (uNumberOfSupportPointsForB) {

            default:
                {
                    ASURA_ASSERT(false, "Unhandled number of support points");
                    return 0;
                }
            case 1:
                {
                    pxContactPointsForB[0] = axSupportPointsForB[0];
                    ProjectVertexOntoFace(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForPrimitive[0]);
                    return 1;
                }
            case 2:
                {
                    return ProjectEdgeOntoFace(axSupportPointsForB, axSupportPointsForA, pxContactPointsForB, pxContactPointsForPrimitive, 4);
                }

            case 3:
                {
                    unsigned int uVerts = ProjectFaceOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForPrimitive, pxContactPointsForB, 4, 3);

                    Asura_AVector3 xFaceNormal = (axSupportPointsForA[1] - axSupportPointsForA[0]) ^ (axSupportPointsForA[2] - axSupportPointsForA[0]);
                    xFaceNormal.Normalise();

                    for (unsigned int uV = 0; uV < uVerts; uV++) {


                        float f = (pxContactPointsForPrimitive[uV] - axSupportPointsForA[0]) * xFaceNormal;


                        ASURA_ASSERT(Asura_Maths::Abs(f) < 0.01f, "Code bug: projection error");
                    }

                    return uVerts;
                }
            }
        }
    }
}
// match: 0x010E45A0
Asura_Physics_Tri::Asura_Physics_Tri(const unsigned int uFaceID)
{
    m_xV[0] = Asura_Physics_Environment::GetFaceVertex(uFaceID, 0);
    m_xV[1] = Asura_Physics_Environment::GetFaceVertex(uFaceID, 1);
    m_xV[2] = Asura_Physics_Environment::GetFaceVertex(uFaceID, 2);

}
// match: 0x010E4660
unsigned int Asura_Physics_Tri::GetSupportFeature(Asura_AVector3 *pxSupportPoints, const Asura_AVector3 &xAxis) const
{



    Asura_AVector3 xNormal;
    GetNormal(xNormal);

    float fDot = Asura_Maths::Abs(xNormal * xAxis);
    const float fFaceDotThreshold = 0.9999f;

    if (fDot > fFaceDotThreshold) {


        pxSupportPoints[0] = m_xV[0];
        pxSupportPoints[1] = m_xV[1];
        pxSupportPoints[2] = m_xV[2];

        return 3;
    }



    const float fEdgeDotThreshold = 0.0026f;

    unsigned int uVertB = 2;

    for (unsigned int uVertA = 0; uVertA < 3; uVertB = uVertA++) {

        Asura_AVector3 xEdge = m_xV[uVertA] - m_xV[uVertB];

        if (Asura_Maths::Abs(xEdge * xAxis) < fEdgeDotThreshold) {

            pxSupportPoints[0] = m_xV[uVertB];
            pxSupportPoints[1] = m_xV[uVertA];

            return 2;
        }
    }


    unsigned int uVertex = 0;
    float fMinVertexDot = m_xV[0] * xAxis;
    for (unsigned int u = 1; u < 3; u++) {

        float fVertexDot = m_xV[u] * xAxis;
        if (fVertexDot < fMinVertexDot) {

            fMinVertexDot = fVertexDot;
            uVertex = u;
        }
    }
    pxSupportPoints[0] = m_xV[uVertex];
    return 1;
}



















// match: 0x010E49F0
Asura_Physics_SphereGroup::Asura_Physics_SphereGroup(const Asura_Physics_RigidBodyInstance &xInstance)
{
    const unsigned int uMIN_NUMBER_OF_SPHERES_IN_STACK = 2;
    Asura_AVector3 xCentre = xInstance.GetCollisionMeshCentre();
    if (xInstance.GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_SPHERESTACK) {
        Asura_AVector3 xAxis;
        xInstance.GetDefinition()->GetSphereStackInfo(xAxis, m_fRadius);
        float fHalfHeight = xAxis.NormaliseReturningMagnitude();
        xAxis = xAxis * xInstance.GetOrientation();
        m_uNumberOfSpheres = Asura_Maths::FloatToInt_Chop(fHalfHeight / m_fRadius) + 1;
        m_uNumberOfSpheres = Asura_Maths::ClampToRange(m_uNumberOfSpheres, uMIN_NUMBER_OF_SPHERES_IN_STACK, uASURA_MAX_NUMBER_OF_SPHERES_IN_SPHEREGROUP);
        Asura_AVector3 xBottomOffset = xAxis * (fHalfHeight - m_fRadius);
        Asura_AVector3 xSphereCentre = xCentre + xBottomOffset;
        float fSphereOffset = ((fHalfHeight - m_fRadius) * 2.0f) / (float)(m_uNumberOfSpheres - 1);
        Asura_AVector3 xSphereOffset = xAxis * fSphereOffset;
        for (unsigned int u = 0; u < m_uNumberOfSpheres; u++) {
            m_axSphereCentres[u] = xSphereCentre;
            xSphereCentre -= xSphereOffset;
        }
    } else if (xInstance.GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_SPHERE) {
        m_fRadius = xInstance.GetDefinition()->GetMaximumRadius();
        m_uNumberOfSpheres = 1;
        m_axSphereCentres[0] = xCentre;
    } else {
        m_fRadius = xInstance.GetDefinition()->GetMinimumRadius() * 0.5f;
        m_uNumberOfSpheres = 1;
        m_axSphereCentres[0] = xCentre;
    }
}





















// match: 0x010E54E0
Asura_Physics_SphereGroup::Asura_Physics_SphereGroup(const Asura_OBB &xOBB, bool bSphereStack)
{
    const unsigned int uMIN_NUMBER_OF_SPHERES_IN_STACK = 2;
    Asura_AVector3 xCentre = xOBB.GetCentre();
    if (bSphereStack) {
        Asura_AVector3 xAxis;
        xOBB.GetPrimaryAxisAndItsRadius(xAxis, m_fRadius);
        float fHalfHeight = xAxis.NormaliseReturningMagnitude();
        m_uNumberOfSpheres = Asura_Maths::FloatToInt_Chop(fHalfHeight / m_fRadius) + 1;
        m_uNumberOfSpheres = Asura_Maths::ClampToRange(m_uNumberOfSpheres, uMIN_NUMBER_OF_SPHERES_IN_STACK, uASURA_MAX_NUMBER_OF_SPHERES_IN_SPHEREGROUP);
        Asura_AVector3 xBottomOffset = xAxis * (fHalfHeight - m_fRadius);
        Asura_AVector3 xSphereCentre = xCentre + xBottomOffset;
        float fSphereOffset = ((fHalfHeight - m_fRadius) * 2.0f) / (float)(m_uNumberOfSpheres - 1);
        Asura_AVector3 xSphereOffset = xAxis * fSphereOffset;
        for (unsigned int u = 0; u < m_uNumberOfSpheres; u++) {
            m_axSphereCentres[u] = xSphereCentre;
            xSphereCentre -= xSphereOffset;
        }
    } else {
        m_fRadius = xOBB.GetMaximumHalfExtent();
        m_uNumberOfSpheres = 1;
        m_axSphereCentres[0] = xCentre;
    }
}





















// match: 0x010E5830
unsigned int Asura_Physics_SphereGroup::GetNumberOfSpheres() const
{
    return m_uNumberOfSpheres;
}
// match: 0x010E5870
const Asura_AVector3 *Asura_Physics_SphereGroup::GetSphereCentres() const
{
    return m_axSphereCentres;
}
// match: 0x010E58B0
float Asura_Physics_SphereGroup::GetSphereRadius() const
{
    return m_fRadius;
}
// match: 0x010E58F0
void Asura_Physics_SphereGroup::Displace(const Asura_AVector3 &xDisplacement)
{
    for (unsigned int u = 0; u < m_uNumberOfSpheres; u++) {

        m_axSphereCentres[u] += xDisplacement;
    }
}
// match: 0x010E5980
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
float Asura_Physics_SphereGroup::SweptSpheresVsEnvironment(const Asura_AVector3 &xDirection, const float fDistance, const Asura_Physics_EnvironmentCache &xEnvCache, Asura_AVector3 &xLastCollisionNormal, unsigned int &uLastCollisionFaceID, bool &bHitEdge)
{
    const float fEpsilon = 0.0001f;

    bHitEdge = false;

    float fMaxAllowed = fDistance;

    for (const Asura_Physics_EnvironmentCache_Face *pxFace = xEnvCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext) {

        const Asura_AVector3 &xV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
        const Asura_AVector3 &xV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
        const Asura_AVector3 &xV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);

        Asura_AVector3 xNormal = (xV1 - xV0) ^ (xV2 - xV0);
        xNormal.Normalise();

        const float fDot = (-xNormal) * xDirection;

        if (fDot < -fEpsilon) continue;

        for (unsigned int v = 0; v < GetNumberOfSpheres(); v++) {

            bool bFacingTowards;
            float fHitDistance;
            bool bHitEdgeInternal = false;
            Asura_AVector3 xContactNormal;


            if (Asura_Physics_System::SweptSphereIntersectsTri(GetSphereCentres()[v], xDirection, GetSphereRadius(), xV0, xV1, xV2, xNormal, &xEnvCache, fMaxAllowed, bFacingTowards, fHitDistance, bHitEdgeInternal, xContactNormal)) {

                if ((fHitDistance > -fEpsilon) && bFacingTowards) {

                    fHitDistance = Asura_Maths::Max(0.0f, fHitDistance);

                    if (fHitDistance <= fMaxAllowed) {

                        fMaxAllowed = fHitDistance;

                        uLastCollisionFaceID = pxFace->m_uFaceID;

                        xLastCollisionNormal = xContactNormal;
                    }

                    bHitEdge = bHitEdgeInternal;

                } else if (fHitDistance > -GetSphereRadius()) {



                    fMaxAllowed = 0.0f;
                    uLastCollisionFaceID = pxFace->m_uFaceID;
                    xLastCollisionNormal = xNormal;
                    bHitEdge = bHitEdgeInternal;

                    return fMaxAllowed;
                }
            }
        }
    }

    if (fMaxAllowed != fDistance) {

        fMaxAllowed = Asura_Maths::Max(0.0f, fMaxAllowed - fAXIALLYALIGNED_DIST_THRESHOLD);
    }

    return fMaxAllowed;
}









































































































// match: 0x010E5F00
float Asura_Physics_SphereGroup::SweptSpheresVsEnvironment(const Asura_AVector3 &xDirection, const float fDistance, const Asura_Physics_EnvironmentCache &xEnvCache, Asura_Physics_CollisionData *pxCollisionData, unsigned int &uNumberOfCollisions, unsigned int uMaxNumberOfCollisionsToRecord)
{
    ASURA_ASSERT(uNumberOfCollisions == 0, "Expected collision number to be zero initially");
    uNumberOfCollisions = 0;
    UNREFERENCED_PARAMETER(uMaxNumberOfCollisionsToRecord);
    const float fEpsilon = 0.0001f;

    float fMaxAllowed = fDistance;

    for (const Asura_Physics_EnvironmentCache_Face *pxFace = xEnvCache.GetFaceList(); pxFace != NULL; pxFace = pxFace->m_pxNext) {

        const Asura_AVector3 &xV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
        const Asura_AVector3 &xV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
        const Asura_AVector3 &xV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);

        Asura_AVector3 xNormal = (xV1 - xV0) ^ (xV2 - xV0);
        xNormal.Normalise();

        const float fDot = (-xNormal) * xDirection;

        if (fDot < -fEpsilon) continue;

        for (unsigned int v = 0; v < GetNumberOfSpheres(); v++) {

            bool bFacingTowards;
            float fHitDistance;
            bool bHitEdgeInternal;
            Asura_AVector3 xContactNormal;


            if (Asura_Physics_System::SweptSphereIntersectsTri(GetSphereCentres()[v], xDirection, GetSphereRadius(), xV0, xV1, xV2, xNormal, &xEnvCache, fMaxAllowed, bFacingTowards, fHitDistance, bHitEdgeInternal, xContactNormal)) {

                if ((fHitDistance > -fEpsilon) && bFacingTowards) {

                    fHitDistance = Asura_Maths::Max(0.0f, fHitDistance);

                    if (fHitDistance <= fMaxAllowed) {

                        fMaxAllowed = fHitDistance;

                        pxCollisionData[0].m_bIsEdge = bHitEdgeInternal;
                        pxCollisionData[0].m_uPolyFlags = Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID);
                        pxCollisionData[0].m_uPolyID = pxFace->m_uFaceID;
                        pxCollisionData[0].m_xNormal = xContactNormal;
                        uNumberOfCollisions = 1;
                    }
                }
                else if (fHitDistance > -GetSphereRadius()) {



                    fMaxAllowed = 0.0f;

                    pxCollisionData[0].m_bIsEdge = false;
                    pxCollisionData[0].m_uPolyFlags = Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID);
                    pxCollisionData[0].m_uPolyID = pxFace->m_uFaceID;
                    pxCollisionData[0].m_xNormal = xNormal;
                    uNumberOfCollisions = 1;

                    return fMaxAllowed;
                }
            }
        }
    }

    if (fMaxAllowed != fDistance) {

        fMaxAllowed = Asura_Maths::Max(0.0f, fMaxAllowed - fAXIALLYALIGNED_DIST_THRESHOLD);
    }

    return fMaxAllowed;
}























































































































































// match: 0x010E6740
Asura_Physics_MPR_Body::Asura_Physics_MPR_Body(const Asura_Physics_RigidBodyInstance *pxBody)
{
    m_pxBody = pxBody;
    m_pxTri = NULL;
    m_pxRagdollObject = NULL;
    m_pxMovementQuery = NULL;

    if (m_pxBody != NULL) {

        m_xEnd = m_pxBody->GetCentreOfMass();
        m_xStart = m_pxBody->GetPreviousCentreOfMass();

    } else {

        m_xEnd.Zero();
        m_xStart.Zero();
    }
}
// match: 0x010E6870
Asura_Physics_MPR_Body::Asura_Physics_MPR_Body(const Asura_Physics_RigidBodyInstance *pxBody, const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xEndPosition)
{
    m_pxBody = pxBody;
    m_pxTri = NULL;
    m_pxRagdollObject = NULL;
    m_pxMovementQuery = NULL;

    m_xStart = xStartPosition;
    m_xEnd = xEndPosition;
}
// match: 0x010E6930
Asura_Physics_MPR_Body::Asura_Physics_MPR_Body(const Asura_Physics_Tri *pxTri)
{
    m_pxBody = NULL;
    m_pxTri = pxTri;
    m_pxRagdollObject = NULL;
    m_pxMovementQuery = NULL;

    if (pxTri != NULL) {

        m_xEnd = m_pxTri->GetCentre();
        m_xStart = m_pxTri->GetCentre();

    } else {

        m_xEnd.Zero();
        m_xStart.Zero();
    }
}
// match: 0x010E6A40
Asura_Physics_MPR_Body::Asura_Physics_MPR_Body(const Asura_Physics_Ragdoll_CollisionObject *pxObject)
{
    m_pxBody = NULL;
    m_pxTri = NULL;
    m_pxRagdollObject = pxObject;
    m_pxMovementQuery = NULL;

    if (pxObject != NULL) {

        m_xEnd = pxObject->GetPosition();
        m_xStart = pxObject->GetPreviousPosition();

    } else {

        m_xEnd.Zero();
        m_xStart.Zero();
    }
}


// match: 0x010E6C00
Asura_Physics_MPR_Body::Asura_Physics_MPR_Body(const Asura_Physics_MovementQuery &xInput, const Asura_AVector3 &xStartPosition, const Asura_AVector3 &xEndPosition)
{
    m_pxBody = NULL;
    m_pxTri = NULL;
    m_pxRagdollObject = NULL;
    m_pxMovementQuery = &xInput;

    m_xStart = xStartPosition;
    m_xEnd = xEndPosition;
}








// match: 0x010E9190
void Swap(Asura_AVector3 &xV1, Asura_AVector3 &xV2)
{
    Asura_AVector3 xTemp = xV1;
    xV1 = xV2;
    xV2 = xTemp;
}
// match: 0x010E6CC0
// stop: temp layout: $T wrap shifts 43 temporary slots (tool BLOCKED: no room above)
Asura_AVector3 Asura_Physics_MPR_Body::GetSupportPoint(const Asura_AVector3 &xAxis, bool bPreviousPosition) const {

    if (m_pxTri != NULL) {

        return m_pxTri->GetSupportPoint(xAxis);

    } else if (m_pxRagdollObject != NULL) {

        return m_pxRagdollObject->GetSupportPoint(xAxis);

    } else if (m_pxBody != NULL) {











        Asura_AVector3 xCentre = bPreviousPosition ? GetPreviousCentre() : GetCentre();

        if (m_pxBody->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_SPHERE) {

            Asura_AVector3 xPoint = xCentre - (xAxis * m_pxBody->GetDefinition()->GetMaximumRadius());
            return xPoint;

        } else if (m_pxBody->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_SPHERESTACK) {

            Asura_AVector3 xCapsuleAxis;
            float fRadius;
            m_pxBody->GetDefinition()->GetSphereStackInfo(xCapsuleAxis, fRadius);

            float fHalfHeight = xCapsuleAxis.NormaliseReturningMagnitude();

            xCapsuleAxis = xCapsuleAxis * m_pxBody->GetOrientation();

            Asura_AVector3 xOffset = xCapsuleAxis * (fHalfHeight - fRadius);

            Asura_AVector3 xPoint = xCentre - (xAxis * fRadius);

            if ((xOffset * xAxis) < 0.0f) {

                xPoint += xOffset;

            } else {

                xPoint -= xOffset;
            }

            return xPoint;

        } else if (m_pxBody->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL) {


            Asura_AVector3 xPoint;

            const Asura_CollisionMesh *pxMesh = m_pxBody->GetDefinition()->GetCollisionMesh();
            if (pxMesh != NULL) {

                const unsigned int uNumberOfVertices = pxMesh->GetNumberOfVertices();

                float fMinDot = LargeFloat;
                xPoint.Zero();


                Asura_AVector3 xModelSpaceAxis = m_pxBody->GetOrientation().ApplyTranspose(xAxis);

                for (unsigned int u = 0; u < uNumberOfVertices; u++) {

                    Asura_AVector3 xPos(pxMesh->GetVertex(u));

                    float fDot = xPos * xModelSpaceAxis;

                    if (fDot < fMinDot) {

                        xPoint = xPos;
                        fMinDot = fDot;
                    }
                }



                xPoint = (xPoint * m_pxBody->GetOrientation()) + m_pxBody->GetRenderingPosition();

            } else {


                xPoint = m_pxBody->GetRenderingPosition();


                ASURA_ASSERTF(false, "Physics object set to use POLYGONAL proxy but has no collision mesh. Associated Entity guid is: %d", m_pxBody->GetAssociatedEntityGuid());
            }

            if (bPreviousPosition) {

                xPoint += m_pxBody->GetPreviousCentreOfMass() - m_pxBody->GetCentreOfMass();
            }

            return xPoint;

        } else {

            const float fX = (-xAxis) * m_pxBody->GetOrientation().GetColumn0();
            const float fY = (-xAxis) * m_pxBody->GetOrientation().GetColumn1();
            const float fZ = (-xAxis) * m_pxBody->GetOrientation().GetColumn2();


            Asura_AVector3 xXOffset = m_pxBody->GetOrientation().GetColumn0() * m_pxBody->GetDefinition()->GetOBBHalfExtentsX();
            Asura_AVector3 xYOffset = m_pxBody->GetOrientation().GetColumn1() * m_pxBody->GetDefinition()->GetOBBHalfExtentsY();
            Asura_AVector3 xZOffset = m_pxBody->GetOrientation().GetColumn2() * m_pxBody->GetDefinition()->GetOBBHalfExtentsZ();

            Asura_AVector3 xPoint = xCentre
                                  + (xXOffset * Asura_Maths::Sign(fX))
                                  + (xYOffset * Asura_Maths::Sign(fY))
                                  + (xZOffset * Asura_Maths::Sign(fZ));

            return xPoint;
        }
    }
    else if (m_pxMovementQuery != NULL) {


        Asura_AVector3 xCentre = bPreviousPosition ? GetPreviousCentre() : GetCentre();

        const Asura_OBB &xMoveQueryOBB = m_pxMovementQuery->GetOBB();

        if (m_pxMovementQuery->GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE) {

            const float fMaximumRadius = xMoveQueryOBB.GetMaximumHalfExtent();
            Asura_AVector3 xPoint = xCentre - (xAxis * fMaximumRadius);
            return xPoint;

        } else if (m_pxMovementQuery->GetCollisionProxy() == Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERESTACK) {

            Asura_AVector3 xCapsuleAxis;
            float fRadius;
            xMoveQueryOBB.GetPrimaryAxisAndItsRadius(xCapsuleAxis, fRadius);

            const float fHalfHeight = xCapsuleAxis.NormaliseReturningMagnitude();

            Asura_AVector3 xOffset = xCapsuleAxis * (fHalfHeight - fRadius);
            Asura_AVector3 xPoint = xCentre - (xAxis * fRadius);

            if ((xOffset * xAxis) < 0.0f) {

                xPoint += xOffset;

            } else {

                xPoint -= xOffset;
            }

            return xPoint;

        } else {

            const float fX = (-xAxis) * xMoveQueryOBB.GetOrientation().GetColumn0();
            const float fY = (-xAxis) * xMoveQueryOBB.GetOrientation().GetColumn1();
            const float fZ = (-xAxis) * xMoveQueryOBB.GetOrientation().GetColumn2();


            Asura_AVector3 xXOffset = xMoveQueryOBB.GetOrientation().GetColumn0() * xMoveQueryOBB.GetHalfExtentX();
            Asura_AVector3 xYOffset = xMoveQueryOBB.GetOrientation().GetColumn1() * xMoveQueryOBB.GetHalfExtentY();
            Asura_AVector3 xZOffset = xMoveQueryOBB.GetOrientation().GetColumn2() * xMoveQueryOBB.GetHalfExtentZ();

            Asura_AVector3 xPoint = xCentre
                                  + (xXOffset * Asura_Maths::Sign(fX))
                                  + (xYOffset * Asura_Maths::Sign(fY))
                                  + (xZOffset * Asura_Maths::Sign(fZ));

            return xPoint;
        }
    }


    return Asura_Maths::ZeroAVector3;

}
// match: 0x010E81E0
Asura_AVector3 Asura_Physics_MPR_Body::GetSweptSupportPoint(const Asura_AVector3 &xAxis, const Asura_AVector3 &xSweep) const
{
    Asura_AVector3 xSupport = GetSupportPoint(xAxis, false);

    if ((xSweep * xAxis) < 0.0f) {

        xSupport += xSweep;
    }

    return xSupport;
}
// match: 0x010E82D0
Asura_AVector3 Asura_Physics_MPR_Body::GetCentre() const
{
    return m_xEnd;
}
// match: 0x010E8340
Asura_AVector3 Asura_Physics_MPR_Body::GetPreviousCentre() const
{
    return m_xStart;
}



// match: 0x010E83A0
Asura_AVector3 Asura_Physics_MPR_Body::GetLargestHalfExtent() const
{
    if (m_pxBody != NULL) {

        return m_pxBody->GetLargestHalfExtent();
    }

    return Asura_Maths::ZeroAVector3;
}




// match: 0x010E8440
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_AVector3 Asura_Physics_CCD::GetInitialVector(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, const bool bSwept)
{



    Asura_AVector3 xV0 = bSwept ? (xBody2.GetPreviousCentre() - xBody1.GetPreviousCentre()) : (xBody2.GetCentre() - xBody1.GetCentre());


    const float fHalfExtentThreshold = 2.0f;


    const float fMagnitudeFactor = 0.95f;


    Asura_AVector3 xOffset = xBody2.GetLargestHalfExtent();
    float fMagnitude = xOffset.NormaliseReturningMagnitude();
    if (fMagnitude > fHalfExtentThreshold) {


        float fLambda = xV0 * xOffset;
        fMagnitude *= fMagnitudeFactor;
        fLambda = Asura_Maths::ClampToRange(fLambda, -fMagnitude, fMagnitude);
        xOffset *= fLambda;
        xV0 -= xOffset;
    } else {
        xOffset = xBody1.GetLargestHalfExtent();


        fMagnitude = xOffset.NormaliseReturningMagnitude();
        if (fMagnitude > fHalfExtentThreshold) {
            float fLambda = xV0 * xOffset;


            fMagnitude *= fMagnitudeFactor;
            fLambda = Asura_Maths::ClampToRange(fLambda, -fMagnitude, fMagnitude);
            xOffset *= fLambda;
            xV0 -= xOffset;
        }
    }
    if (xV0 == Asura_Maths::ZeroAVector3) {


        xV0 = Asura_AVector3(0.01f, 0.0f, 0.0f);
    }
    return xV0;
}


// match: 0x010E8880
bool Asura_Physics_CCD::MPR_Test(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis, float &fSeparation, bool bWarmStart)
{


    const float fTerminationDistance = 0.000001f;


    Asura_AVector3 xV0;

    if (bWarmStart) {

        xV0 = -xAxis;

    } else {

        xV0 = GetInitialVector(xBody1, xBody2, false);
    }

    Asura_AVector3 xNormal = -xV0;
    xNormal.Normalise();


    Asura_AVector3 xV1 = xBody2.GetSupportPoint(-xNormal, false) - xBody1.GetSupportPoint(xNormal, false);


    if ((xV1 * xNormal) <= 0.0f) {

        xAxis = xNormal;
        return false;
    }

    xNormal = xV1 ^ xV0;






    if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

        xNormal = xV1 - xV0;
        xNormal.Normalise();
        xAxis = xNormal;

        fSeparation = -(xV1 * xNormal);

        return true;
    }


    Asura_AVector3 xV2 = xBody2.GetSupportPoint(-xNormal, false) - xBody1.GetSupportPoint(xNormal, false);

    {
        float fDot = xV2 * xNormal;
        if (fDot <= 0.0f) {

            xAxis = xNormal;
            return false;
        }
    }


    xNormal = (xV1 - xV0) ^ (xV2 - xV0);
    xNormal.Normalise();




    if ((xNormal * xV0) > 0.0f) {

        Swap(xV1, xV2);
        xNormal = -xNormal;
    }



    unsigned int uPhaseOneIterations = 0;
    while (true) {

        uPhaseOneIterations++;



        Asura_AVector3 xV3 = xBody2.GetSupportPoint(-xNormal, false) - xBody1.GetSupportPoint(xNormal, false);

        if ((xV3 * xNormal) <= 0.0f) {

            xAxis = xNormal;
            return false;
        }


        if (((xV1 ^ xV3) * xV0) < 0.0f) {

            xV2 = xV3;
            xNormal = (xV1 - xV0) ^ (xV3 - xV0);
            xNormal.Normalise();
            continue;
        }


        if (((xV3 ^ xV2) * xV0) < 0.0f) {

            xV1 = xV3;
            xNormal = (xV3 - xV0) ^ (xV2 - xV0);
            xNormal.Normalise();
            continue;
        }

        bool bOriginInside = false;


        unsigned int uPhaseTwoIterations = 0;


        while (true) {

            uPhaseTwoIterations++;


            xNormal = (xV2 - xV1) ^ (xV3 - xV1);


            if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

                ASURA_ASSERT(false, "Potential code bug: notify KJFL");
                return false;
            }


            if (!bOriginInside) {

                float fDist = xNormal * xV1;


                if (fDist >= 0.0f) {

                    bOriginInside = true;
                }
            }


            Asura_AVector3 xV4 = xBody2.GetSupportPoint(-xNormal, false) - xBody1.GetSupportPoint(xNormal, false);

            float fDelta = (xV4 - xV3) * xNormal;
            fSeparation = -(xV4 * xNormal);




            if ((fDelta <= fTerminationDistance) || (fSeparation >= 0.0f) || (uPhaseTwoIterations >= 20)) {

                xAxis = xNormal;
                return bOriginInside;
            }




            Asura_AVector3 xCross = xV0 ^ xV4;













            if ((xCross * xV1) < 0.0f) {

                if ((xCross * xV2) < 0.0f) {


                    xV1 = xV4;

                } else {


                    xV3 = xV4;
                }

            } else {

                if ((xCross * xV3) < 0.0f) {


                    xV2 = xV4;

                } else {


                    xV1 = xV4;
                }
            }
        }
    }
}
// match: 0x010E9250
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_CCD::MPR_Test(const Asura_Physics_Ragdoll_CollisionObject &xBody1, const Asura_Physics_Tri &xBody2, Asura_AVector3 &xAxis, float &fSeparation)
{


    const float fTerminationDistance = 0.000001f;


    Asura_AVector3 xV0;


    xV0 = xBody2.GetCentre() - xBody1.GetPosition();


    if (xV0 == Asura_Maths::ZeroAVector3) { xV0 = Asura_AVector3(0.01f, 0.0f, 0.0f); }


    Asura_AVector3 xNormal = -xV0;
    xNormal.Normalise();


    Asura_AVector3 xV1 = xBody2.GetSupportPoint(-xNormal) - xBody1.GetSupportPoint(xNormal);


    if ((xV1 * xNormal) <= 0.0f) {

        xAxis = xNormal;
        return false;
    }

    xNormal = xV1 ^ xV0;






    if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

        xNormal = xV1 - xV0;
        xNormal.Normalise();
        xAxis = xNormal;

        fSeparation = -(xV1 * xNormal);

        return true;
    }


    Asura_AVector3 xV2 = xBody2.GetSupportPoint(-xNormal) - xBody1.GetSupportPoint(xNormal);

    {
        float fDot = xV2 * xNormal;
        if (fDot <= 0.0f) {

            xAxis = xNormal;
            return false;
        }
    }


    xNormal = (xV1 - xV0) ^ (xV2 - xV0);
    xNormal.Normalise();




    if ((xNormal * xV0) > 0.0f) {

        Swap(xV1, xV2);
        xNormal = -xNormal;
    }



    unsigned int uPhaseOneIterations = 0;
    while (true) {

        uPhaseOneIterations++;



        Asura_AVector3 xV3 = xBody2.GetSupportPoint(-xNormal) - xBody1.GetSupportPoint(xNormal);

        if ((xV3 * xNormal) <= 0.0f) {

            xAxis = xNormal;
            return false;
        }


        if (((xV1 ^ xV3) * xV0) < 0.0f) {

            xV2 = xV3;
            xNormal = (xV1 - xV0) ^ (xV3 - xV0);
            xNormal.Normalise();
            continue;
        }


        if (((xV3 ^ xV2) * xV0) < 0.0f) {

            xV1 = xV3;
            xNormal = (xV3 - xV0) ^ (xV2 - xV0);
            xNormal.Normalise();
            continue;
        }

        bool bOriginInside = false;


        unsigned int uPhaseTwoIterations = 0;


        while (true) {

            uPhaseTwoIterations++;


            xNormal = (xV2 - xV1) ^ (xV3 - xV1);


            if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

                ASURA_ASSERT(false, "Potential code bug: notify KJFL");
                return false;
            }


            if (!bOriginInside) {

                float fDist = xNormal * xV1;


                if (fDist >= 0.0f) {

                    bOriginInside = true;
                }
            }


            Asura_AVector3 xV4 = xBody2.GetSupportPoint(-xNormal) - xBody1.GetSupportPoint(xNormal);

            float fDelta = (xV4 - xV3) * xNormal;
            fSeparation = -(xV4 * xNormal);




            if ((fDelta <= fTerminationDistance) || (fSeparation >= 0.0f) || (uPhaseTwoIterations >= 20)) {

                xAxis = xNormal;
                return bOriginInside;
            }




            Asura_AVector3 xCross = xV0 ^ xV4;













            if ((xCross * xV1) < 0.0f) {

                if ((xCross * xV2) < 0.0f) {


                    xV1 = xV4;

                } else {


                    xV3 = xV4;
                }

            } else {

                if ((xCross * xV3) < 0.0f) {


                    xV2 = xV4;

                } else {


                    xV1 = xV4;
                }
            }
        }
    }
}
// match: 0x010E9B80
// stop: relocation CRC: ucIgnore scopes 28 and 52, ours 27 and 51; one more scope before the first assert, no PDB block or line entry shows whose
bool Asura_Physics_CCD::Swept_MPR_Test(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis, float &fRewindTime, float &fPenetration) {

    Asura_AVector3 xVel1 = xBody1.GetCentre() - xBody1.GetPreviousCentre();
    Asura_AVector3 xVel2 = xBody2.GetCentre() - xBody2.GetPreviousCentre();
    Asura_AVector3 xSweepBody2 = xVel1 - xVel2;



    Asura_AVector3 xNormal1 = xSweepBody2;

    float fEstimatedSpeed = xNormal1.NormaliseReturningMagnitude();

    float fMax = 1.0f;
    float fMin = 0.0f;

    if (fEstimatedSpeed > 0.0f) {

        xNormal1.Normalise();
        Asura_AVector3 xX1 = xBody2.GetSupportPoint(-xNormal1, true) - xBody1.GetSupportPoint(xNormal1, true);
        Asura_AVector3 xX2 = xBody2.GetSupportPoint(xNormal1, true) - xBody1.GetSupportPoint(-xNormal1, true);

        fMax = (xX1 * xNormal1) / xSweepBody2.Magnitude();
        fMin = (xX2 * xNormal1) / xSweepBody2.Magnitude();



        if ((fMin > fMax) || (fMin >= 1.0f)) {

            xAxis = xNormal1;
            return false;
        }
    }



    const float fTerminationDistance = 0.000001f;


    Asura_AVector3 xV0;

    xV0 = GetInitialVector(xBody1, xBody2, true);


    Asura_AVector3 xNormal = -xV0;
    xNormal.Normalise();


    Asura_AVector3 xV1 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

    if ((xV1 * xNormal) <= 0.0f) {

        xAxis = xNormal;
        return false;
    }

    xNormal = xV1 ^ xV0;






    if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

        xNormal = xV1 - xV0;
        xNormal.Normalise();
        xAxis = xNormal;

        float fSpeed = Asura_Maths::Max(-(xSweepBody2 * xNormal), 1e-8f);

        fPenetration = xV1 * xNormal;

        fRewindTime = fPenetration / fSpeed;


        fRewindTime = Asura_Maths::Max(fRewindTime, 1.0f - fMax);
        fRewindTime = Asura_Maths::Min(fRewindTime, 1.0f - fMin);

        fRewindTime = Asura_Maths::Max(fRewindTime, 0.0f);
        fRewindTime = Asura_Maths::Min(fRewindTime, 1.0f);

        return true;
    }


    Asura_AVector3 xV2 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

    {
        float fDot = xV2 * xNormal;
        if (fDot <= 0.0f) {

            xAxis = xNormal;
            return false;
        }
    }


    xNormal = (xV1 - xV0) ^ (xV2 - xV0);
    xNormal.Normalise();




    if ((xNormal * xV0) > 0.0f) {

        Swap(xV1, xV2);
        xNormal = -xNormal;
    }



    unsigned int uPhaseOneIterations = 0;
    while (true) {

        uPhaseOneIterations++;

        if (uPhaseOneIterations > 30) {



            ASURA_ASSERT(0, "Swept_MPR_Test: Too many iterations!");
            return false;
        }




        Asura_AVector3 xV3 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

        if ((xV3 * xNormal) <= 0.0f) {

            xAxis = xNormal;
            return false;
        }


        if (((xV1 ^ xV3) * xV0) < 0.0f) {

            xV2 = xV3;
            xNormal = (xV1 - xV0) ^ (xV3 - xV0);
            xNormal.Normalise();
            continue;
        }


        if (((xV3 ^ xV2) * xV0) < 0.0f) {

            xV1 = xV3;
            xNormal = (xV3 - xV0) ^ (xV2 - xV0);
            xNormal.Normalise();
            continue;
        }

        bool bOriginInside = false;


        unsigned int uPhaseTwoIterations = 0;


        while (true) {

            uPhaseTwoIterations++;


            xNormal = (xV2 - xV1) ^ (xV3 - xV1);


            if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

                ASURA_ASSERT(false, "Potential code bug: notify KJFL");
                return false;
            }


            if (!bOriginInside) {

                float fDist = xNormal * xV1;


                if (fDist >= 0.0f) {

                    bOriginInside = true;
                }
            }


            Asura_AVector3 xV4 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

            float fDelta = (xV4 - xV3) * xNormal;
            fRewindTime = -(xV4 * xNormal);




            if ((fDelta <= fTerminationDistance) || (fRewindTime >= 0.0f) || (uPhaseTwoIterations >= 20)) {

                xAxis = xNormal;

                float fSpeed = Asura_Maths::Max(-(xSweepBody2 * xNormal), 1e-8f);

                fPenetration = -fRewindTime;
                fRewindTime = fPenetration / fSpeed;


                fRewindTime = Asura_Maths::Max(fRewindTime, 1.0f - fMax);
                fRewindTime = Asura_Maths::Min(fRewindTime, 1.0f - fMin);

                fRewindTime = Asura_Maths::Max(fRewindTime, 0.0f);
                fRewindTime = Asura_Maths::Min(fRewindTime, 1.0f);

                return bOriginInside;
            }




            Asura_AVector3 xCross = xV0 ^ xV4;













            if ((xCross * xV1) < 0.0f) {

                if ((xCross * xV2) < 0.0f) {


                    xV1 = xV4;

                } else {


                    xV3 = xV4;
                }

            } else {

                if ((xCross * xV3) < 0.0f) {


                    xV2 = xV4;

                } else {


                    xV1 = xV4;
                }
            }
        }
    }
}

// match: 0x010EABA0
// stop: relocation CRC: ucIgnore scopes 22 and 46, ours 21 and 45; one more scope before the first assert, no PDB block or line entry shows whose
bool Asura_Physics_CCD::Swept_MPR_Test(const Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis)
{

    Asura_AVector3 xVel1 = xBody1.GetCentre() - xBody1.GetPreviousCentre();
    Asura_AVector3 xVel2 = xBody2.GetCentre() - xBody2.GetPreviousCentre();
    Asura_AVector3 xSweepBody2 = xVel1 - xVel2;



    const float fTerminationDistance = 0.000001f;


    Asura_AVector3 xV0;

    xV0 = GetInitialVector(xBody1, xBody2, true);


    Asura_AVector3 xNormal = -xV0;
    xNormal.Normalise();


    Asura_AVector3 xV1 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

    if ((xV1 * xNormal) <= 0.0f) {

        xAxis = xNormal;
        return false;
    }

    xNormal = xV1 ^ xV0;






    if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

        xNormal = xV1 - xV0;
        xNormal.Normalise();
        xAxis = xNormal;

        return true;
    }


    Asura_AVector3 xV2 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

    {
        float fDot = xV2 * xNormal;
        if (fDot <= 0.0f) {

            xAxis = xNormal;
            return false;
        }
    }


    xNormal = (xV1 - xV0) ^ (xV2 - xV0);
    xNormal.Normalise();




    if ((xNormal * xV0) > 0.0f) {

        Swap(xV1, xV2);
        xNormal = -xNormal;
    }



    unsigned int uPhaseOneIterations = 0;
    while (true) {

        uPhaseOneIterations++;

        if (uPhaseOneIterations > 30) {



            ASURA_ASSERT(0, "Swept_MPR_Test: Too many iterations!");
            return false;
        }




        Asura_AVector3 xV3 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

        if ((xV3 * xNormal) <= 0.0f) {

            xAxis = xNormal;
            return false;
        }


        if (((xV1 ^ xV3) * xV0) < 0.0f) {

            xV2 = xV3;
            xNormal = (xV1 - xV0) ^ (xV3 - xV0);
            xNormal.Normalise();
            continue;
        }


        if (((xV3 ^ xV2) * xV0) < 0.0f) {

            xV1 = xV3;
            xNormal = (xV3 - xV0) ^ (xV2 - xV0);
            xNormal.Normalise();
            continue;
        }

        bool bOriginInside = false;


        unsigned int uPhaseTwoIterations = 0;


        while (true) {

            uPhaseTwoIterations++;


            xNormal = (xV2 - xV1) ^ (xV3 - xV1);


            if (xNormal.NormaliseReturningMagnitude() == 0.0f) {

                ASURA_ASSERT(false, "Potential code bug: notify KJFL");
                return false;
            }


            if (!bOriginInside) {

                float fDist = xNormal * xV1;


                if (fDist >= 0.0f) {

                    bOriginInside = true;
                }
            }


            Asura_AVector3 xV4 = xBody2.GetSweptSupportPoint(-xNormal, xSweepBody2) - xBody1.GetSupportPoint(xNormal, false);

            float fDelta = (xV4 - xV3) * xNormal;
            float fSep = -(xV4 * xNormal);




            if ((fDelta <= fTerminationDistance) || (fSep >= 0.0f) || (uPhaseTwoIterations >= 20)) {

                xAxis = xNormal;
                return bOriginInside;
            }




            Asura_AVector3 xCross = xV0 ^ xV4;













            if ((xCross * xV1) < 0.0f) {

                if ((xCross * xV2) < 0.0f) {


                    xV1 = xV4;

                } else {


                    xV3 = xV4;
                }

            } else {

                if ((xCross * xV3) < 0.0f) {


                    xV2 = xV4;

                } else {


                    xV1 = xV4;
                }
            }
        }
    }
}
// match: 0x010EB6D0
bool Asura_Physics_CCD::Swept_MPR_Test_BinarySearch(Asura_Physics_MPR_Body &xBody1, const Asura_Physics_MPR_Body &xBody2, Asura_AVector3 &xAxis, float &fRewindTime)
{
    Asura_AVector3 xNormal;
    if (Asura_Physics_CCD::Swept_MPR_Test(xBody1, xBody2, xNormal)) {
        Asura_AVector3 xEnd = xBody1.GetCentre();
        Asura_AVector3 xStart = xBody1.GetPreviousCentre();
        float fMin = 0.0f;
        float fMax = 1.0f;
        unsigned int uIterations = 7;
        do {
            float fTest = (fMin + fMax) * 0.5f;
            xBody1.SetCentre(((xEnd - xStart) * fTest) + xStart);
            Asura_AVector3 xLatestNormal;
            if (Asura_Physics_CCD::Swept_MPR_Test(xBody1, xBody2, xLatestNormal)) {
                fMax = fTest;
                xNormal = xLatestNormal;
            } else {
                fMin = fTest;
            }

        } while (--uIterations);
        xBody1.SetCentre(xEnd);
        xAxis = xNormal;
        fRewindTime = 1.0f - fMin;
        return true;
    }
    return false;
}
