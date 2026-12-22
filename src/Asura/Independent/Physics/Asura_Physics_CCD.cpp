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

static const float fCLIPPING_EPSILON = 1e-8f;

// match: 0x010DF900
// stop: incomplete: clipping geometry body not yet reconstructed
static unsigned int ClipPolyToPlane(Asura_AVector3 *, unsigned int, Asura_AVector3 *, Asura_AVector3 &, float)
{
    return 0;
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
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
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
static void ProjectEdgeOntoEdge(const Asura_AVector3 *pxEdgeA, const Asura_AVector3 *pxEdgeB, Asura_AVector3 &xProjectedVertexA, Asura_AVector3 &xProjectedVertexB)
{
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
// stop: bytes and referents identical; relocation CRC differs on switch ucIgnore scope numbering
// Asura_Physics_CCD::FindContactPointsFromSupportFeatures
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
        pxContactPointsForA[0] = axSupportPointsForA[0];




        switch (uNumberOfSupportPointsForB) {
        default:
            {
                ASURA_ASSERT(false, "Unhandled number of support points");
                return 0;
            }
        case 1:
            pxContactPointsForB[0] = axSupportPointsForB[0];
            return 1;
        case 2:
            ProjectVertexOntoEdge(axSupportPointsForA[0], axSupportPointsForB, pxContactPointsForB[0]);
            return 1;
        case 4:
            ProjectVertexOntoFace(axSupportPointsForA[0], axSupportPointsForB, pxContactPointsForB[0]);
            return 1;
        }
    case 2:









        switch (uNumberOfSupportPointsForB) {
        default:
            {
                ASURA_ASSERT(false, "Unhandled number of support points");
                return 0;
            }
        case 1:
            pxContactPointsForB[0] = axSupportPointsForB[0];
            ProjectVertexOntoEdge(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForA[0]);
            return 1;
        case 2:
            ProjectEdgeOntoEdge(axSupportPointsForA, axSupportPointsForB, pxContactPointsForA[0], pxContactPointsForB[0]);
            return 1;
        case 4:
            return ProjectEdgeOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForA, pxContactPointsForB, 4);
        }
    case 4:










        switch (uNumberOfSupportPointsForB) {
        default:
            {
                ASURA_ASSERT(false, "Unhandled number of support points");
                return 0;
            }
        case 1:
            pxContactPointsForB[0] = axSupportPointsForB[0];
            ProjectVertexOntoFace(axSupportPointsForB[0], axSupportPointsForA, pxContactPointsForA[0]);
            return 1;
        case 2:
            return ProjectEdgeOntoFace(axSupportPointsForB, axSupportPointsForA, pxContactPointsForB, pxContactPointsForA, 4);
        case 4:
            return ProjectFaceOntoFace(axSupportPointsForA, axSupportPointsForB, pxContactPointsForA, pxContactPointsForB, 4, 4);
        }
    }
}

// match: 0x010DFD70
// stop: incomplete: SAT OBB vs OBB not yet reconstructed
// Asura_Physics_CCD::FindPenetration_OBBVsOBB
bool Asura_Physics_CCD::FindPenetration_OBBVsOBB(const Asura_OBB &, const Asura_OBB &, float &, Asura_AVector3 &)
{
    return false;
}

// match: 0x010E0390
// Asura_Physics_CCD::FindPenetration_SphereVsTri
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
// stop: incomplete: swept OBB vs OBB SAT not yet reconstructed
// Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsOBB
bool Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsOBB(const Asura_OBB &, const Asura_OBB &, const Asura_AVector3 &, float &, Asura_AVector3 &, bool)
{
    return false;
}

// match: 0x010E0F80
// stop: incomplete: swept OBB vs Tri SAT not yet reconstructed
// Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri
float Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(const Asura_OBB &, const Asura_AVector3 &, const Asura_Physics_Tri &, Asura_AVector3 &, unsigned int &, bool &, bool)
{
    return 0.0f;
}

// match: 0x010E1E10
// stop: incomplete: OBB vs Tri SAT not yet reconstructed
// Asura_Physics_CCD::DoesOBBIntersectTri
bool Asura_Physics_CCD::DoesOBBIntersectTri(const Asura_OBB &, const Asura_Physics_Tri &, float &, Asura_AVector3 &)
{
    return false;
}

// match: 0x010E26B0
// stop: incomplete: OBB vs Tri SAT not yet reconstructed
// Asura_Physics_CCD::DoesOBBIntersectTri
bool Asura_Physics_CCD::DoesOBBIntersectTri(const Asura_OBB &, const Asura_Physics_Tri &)
{
    return false;
}

// match: 0x010E2D40
// stop: incomplete: OBB vs Sphere SAT not yet reconstructed
// Asura_Physics_CCD::DoesOBBIntersectSphere
bool Asura_Physics_CCD::DoesOBBIntersectSphere(const Asura_OBB &, const Asura_AVector3 &, const float, float &, Asura_AVector3 &)
{
    return false;
}

// match: 0x010E3360
// stop: incomplete: primitive vs tri contact points not yet reconstructed
// Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri
unsigned int Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(Asura_AVector3 *, const Asura_Physics_RigidBodyInstance *, const Asura_Physics_Tri &, const Asura_AVector3 &)
{
    return 0;
}

// match: 0x010E39C0
// stop: incomplete: primitive vs tri contact points not yet reconstructed
// Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri
unsigned int Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(Asura_AVector3 *, Asura_AVector3 *, const Asura_Physics_RigidBodyInstance *, const Asura_Physics_Tri &, const Asura_AVector3 &)
{
    return 0;
}

// match: 0x010E3F30
// stop: incomplete: primitive vs tri contact points not yet reconstructed
// Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri
unsigned int Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(Asura_AVector3 *, const Asura_Physics_MPR_Body *, const Asura_Physics_Tri &, const Asura_AVector3 &)
{
    return 0;
}

// match: 0x010E45A0
// Asura_Physics_Tri::Asura_Physics_Tri
Asura_Physics_Tri::Asura_Physics_Tri(const unsigned int uFaceID)
{
    m_xV[0] = Asura_Physics_Environment::GetFaceVertex(uFaceID, 0);
    m_xV[1] = Asura_Physics_Environment::GetFaceVertex(uFaceID, 1);
    m_xV[2] = Asura_Physics_Environment::GetFaceVertex(uFaceID, 2);
}

// match: 0x010E4660
// Asura_Physics_Tri::GetSupportFeature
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
// Asura_Physics_SphereGroup::Asura_Physics_SphereGroup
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
// Asura_Physics_SphereGroup::Asura_Physics_SphereGroup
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
// Asura_Physics_SphereGroup::GetNumberOfSpheres
unsigned int Asura_Physics_SphereGroup::GetNumberOfSpheres() const
{
    return m_uNumberOfSpheres;
}

// match: 0x010E5870
// Asura_Physics_SphereGroup::GetSphereCentres
const Asura_AVector3 *Asura_Physics_SphereGroup::GetSphereCentres() const
{
    return m_axSphereCentres;
}

// match: 0x010E58B0
// Asura_Physics_SphereGroup::GetSphereRadius
float Asura_Physics_SphereGroup::GetSphereRadius() const
{
    return m_fRadius;
}

// match: 0x010E58F0
// Asura_Physics_SphereGroup::Displace
void Asura_Physics_SphereGroup::Displace(const Asura_AVector3 &xDisplacement)
{
    for (unsigned int u = 0; u < m_uNumberOfSpheres; u++) {
        m_axSphereCentres[u] += xDisplacement;
    }
}

// match: 0x010E5980
// stop: incomplete: swept spheres vs environment not yet reconstructed
// Asura_Physics_SphereGroup::SweptSpheresVsEnvironment
float Asura_Physics_SphereGroup::SweptSpheresVsEnvironment(const Asura_AVector3 &, const float, const Asura_Physics_EnvironmentCache &, Asura_AVector3 &, unsigned int &, bool &)
{
    return 0.0f;
}

// match: 0x010E5F00
// stop: incomplete: swept spheres vs environment not yet reconstructed
// Asura_Physics_SphereGroup::SweptSpheresVsEnvironment
float Asura_Physics_SphereGroup::SweptSpheresVsEnvironment(const Asura_AVector3 &, const float, const Asura_Physics_EnvironmentCache &, Asura_Physics_CollisionData *, unsigned int &, unsigned int)
{
    return 0.0f;
}

// match: 0x010E6740
// Asura_Physics_MPR_Body::Asura_Physics_MPR_Body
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
// Asura_Physics_MPR_Body::Asura_Physics_MPR_Body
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
// Asura_Physics_MPR_Body::Asura_Physics_MPR_Body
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
// Asura_Physics_MPR_Body::Asura_Physics_MPR_Body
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
// Asura_Physics_MPR_Body::Asura_Physics_MPR_Body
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
// stop: incomplete: MPR support point dispatch (3398 bytes) not yet reconstructed
// Asura_Physics_MPR_Body::GetSupportPoint
Asura_AVector3 Asura_Physics_MPR_Body::GetSupportPoint(const Asura_AVector3 &, bool) const
{
    return Asura_Maths::ZeroAVector3;
}

// match: 0x010E81E0
// Asura_Physics_MPR_Body::GetSweptSupportPoint
Asura_AVector3 Asura_Physics_MPR_Body::GetSweptSupportPoint(const Asura_AVector3 &xAxis, const Asura_AVector3 &xSweep) const
{
    Asura_AVector3 xSupport = GetSupportPoint(xAxis, false);
    if ((xSweep * xAxis) < 0.0f) {
        xSupport += xSweep;
    }
    return xSupport;
}

// match: 0x010E82D0
// Asura_Physics_MPR_Body::GetCentre
Asura_AVector3 Asura_Physics_MPR_Body::GetCentre() const
{
    return m_xEnd;
}

// match: 0x010E8340
// Asura_Physics_MPR_Body::GetPreviousCentre
Asura_AVector3 Asura_Physics_MPR_Body::GetPreviousCentre() const
{
    return m_xStart;
}

// match: 0x010E83A0
// Asura_Physics_MPR_Body::GetLargestHalfExtent
Asura_AVector3 Asura_Physics_MPR_Body::GetLargestHalfExtent() const
{
    if (m_pxBody != NULL) {
        return m_pxBody->GetLargestHalfExtent();
    }
    return Asura_Maths::ZeroAVector3;
}
// match: 0x010E8440
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Physics_CCD::GetInitialVector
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
// stop: incomplete: MPR test (1847 bytes) not yet reconstructed
// Asura_Physics_CCD::MPR_Test
bool Asura_Physics_CCD::MPR_Test(const Asura_Physics_MPR_Body &, const Asura_Physics_MPR_Body &, Asura_AVector3 &, float &, bool)
{
    return false;
}

// match: 0x010E9250
// stop: incomplete: MPR test ragdoll vs tri (1871 bytes) not yet reconstructed
// Asura_Physics_CCD::MPR_Test
bool Asura_Physics_CCD::MPR_Test(const Asura_Physics_Ragdoll_CollisionObject &, const Asura_Physics_Tri &, Asura_AVector3 &, float &)
{
    return false;
}

// match: 0x010E9B80
// stop: incomplete: swept MPR test (3296 bytes) not yet reconstructed
// Asura_Physics_CCD::Swept_MPR_Test
bool Asura_Physics_CCD::Swept_MPR_Test(const Asura_Physics_MPR_Body &, const Asura_Physics_MPR_Body &, Asura_AVector3 &, float &, float &)
{
    return false;
}

// match: 0x010EABA0
// stop: incomplete: swept MPR test (2287 bytes) not yet reconstructed
// Asura_Physics_CCD::Swept_MPR_Test
bool Asura_Physics_CCD::Swept_MPR_Test(const Asura_Physics_MPR_Body &, const Asura_Physics_MPR_Body &, Asura_AVector3 &)
{
    return false;
}

// match: 0x010EB6D0
// Asura_Physics_CCD::Swept_MPR_Test_BinarySearch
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
            uIterations--;
        } while (uIterations != 0);
        xBody1.SetCentre(xEnd);
        xAxis = xNormal;
        fRewindTime = 1.0f - fMin;
        return true;
    }
    return false;
}
