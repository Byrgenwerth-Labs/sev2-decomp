#pragma once
#include "Mesh/Asura_Mesh_PolygonFlags.h"
class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Collision_Object;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_Physics_EnvironmentCache;
class Asura_Physics_EnvironmentCache_Face;
class Asura_Physics_Island;
class Asura_Physics_RigidBodyInstance;
class Asura_Vector_3;

// pdbx: 0x24A3D, 1 bytes
class Asura_Physics_System {
public:
    static float s_fRagdollJointDrag;
    static float s_fRagdollJointAlpha;
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void UpdateThread();
    // match: 0x011255F0
    static bool GetUseNewVehicleMethod() { return s_bUseNewVehicleMethod; }
    // match: 0x010D1E80
    static bool GetDisplayDebugInfo() { return s_bDisplayDebugInfo; }
    // match: 0x014E9AF0
    static void SetDisplayDebugInfo(bool bStatus) { s_bDisplayDebugInfo = bStatus; }
    // match: 0x0112D980
    static bool GetDisplayDebugEnvCaches() { return s_bDisplayDebugEnvCaches; }
    // match: 0x0112D9C0
    static bool GetDisplayBroadPhaseBBs() { return s_bDisplayDebugBroadphaseBBs; }
    static bool GetDisplayCanPlaceAtTests();
    // match: 0x010F7010
    static bool GetDisplayMovementQueries() { return s_bDisplayDebugMovementQueries; }
    // match: 0x010F8ED0
    static bool GetDisplayVehicleQueries() { return s_bDisplayDebugVehicleQueries; }
    static float GetTimeStep();
    static float GetTimeSlice() { return s_fPhysicsTime; } // match: 0x010F9DA0
    // match: 0x010D0970
    static float GetGameTimeScale() { return s_fGameTimeScale; }
    static float GetPreviousTimeSlice();
    static float GetTimeCorrectionScale();
    // match: 0x010D09B0
    static bool IsFirstUpdateThisFrame() { return s_bFirstUpdateThisFrame; }
    static float GetTimeLeft();
    static float GetActorTimeDelta();
    // match: 0x01103800
    static unsigned int GetPhysicsUpdateCount() { return s_uPhysicsUpdateCount; }
    static void SetGravityScalar(const float);
    // match: 0x01112850
    static float GetGravityScalar() { return s_fPhysicsGravityScalar; }
    static void UpdateBroadphaseIfStaticObjectsHaveChanged();
    static void SetGravityDirection(const Asura_AVector3 &xDirection);
    static const Asura_AVector3 &GetGravityDirection();
    static bool DoesOBBIntersectStaticObjects(const Asura_OBB &xOBB, int iHandleOfObjectToIgnore);
    static bool DoesOBBIntersectDynamicObjects(const Asura_OBB &xOBB, int iHandleOfObjectToIgnore);
    static bool CanPlaceObjectAt(const Asura_Vector_3 &xPosition, const Asura_Collision_Object &xObject, const unsigned short usFlagsOfPolysToIgnore, const int iHandleOfObjectToIgnore, const unsigned short usFlagsOfPolysToTestFor, bool bConsiderStaticObjects, bool bConsiderDynamicObjects);
    static bool CanPlaceObjectAt(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Collision_Object &xObject, const unsigned short usFlagsOfPolysToIgnore, const int iHandleOfObjectToIgnore, const unsigned short usFlagsOfPolysToTestFor, bool bConsiderStaticObjects, bool bConsiderDynamicObjects);
    static bool CanPlaceSphereStackAt(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, unsigned short usFlagsOfPolysToIgnore, float fAllowedPenetration);
    static bool MoveParticle(Asura_Vector_3 &xPosition, Asura_Vector_3 &xVelocity, float fElasticity, unsigned short usFlagsOfPolysToIgnore);
    static void DebuggingRender();
    static void DebugRenderCanPlaceAtTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Collision_Object &xObject, bool bSuccess, const Asura_Physics_EnvironmentCache_Face *pxFace);
    static bool RayIntersectsTri(const Asura_AVector3 &alpha, const Asura_AVector3 &beta, const Asura_AVector3 &v0, const Asura_AVector3 &v1, const Asura_AVector3 &v2, bool &facingToward, float &distance);
    static bool SmallestVectorBetweenTwoLines(const Asura_AVector3 &a1, const Asura_AVector3 &a2, const Asura_AVector3 &b1, const Asura_AVector3 &b2, float &out_along_a, float &out_along_b);
    static bool SweptSphereIntersectsTri(const Asura_AVector3 &xOrigin, const Asura_AVector3 &xDirection, const float fRadius, const Asura_AVector3 &xV0, const Asura_AVector3 &xV1, const Asura_AVector3 &xV2, const Asura_AVector3 &xNormal, const Asura_Physics_EnvironmentCache *const pxEnvCache, const float fMaxAllowedDistance, bool &bFacingToward, float &fDistanceToIntersection, bool &bHitEdge, Asura_AVector3 &xContactNormal);
    static Asura_AVector3 ClampToEdge(const Asura_AVector3 &xEdgePoint, const Asura_AVector3 &xEdgeV0, const Asura_AVector3 &xEdgeV1);
    static bool SweptSphereVsEdge(const float fSphereRadius, const Asura_AVector3 &xSphereStart, const Asura_AVector3 &xSphereDir, const Asura_AVector3 &xLineStart, const Asura_AVector3 &xLineEnd, Asura_AVector3 &xCollisionPoint, float &fAllowedSphereMovement);
    static float SquaredDistanceBetweenLineSegments(const Asura_AVector3 &xSeg0Start, const Asura_AVector3 &xSeg0End, const Asura_AVector3 &xSeg1Start, const Asura_AVector3 &xSeg1End);
    static bool IsMultithreaded();
private:
    static void MoveDynamicObject(Asura_Physics_RigidBodyInstance *pxInstance);
    static void MoveActorIsland(Asura_Physics_Island *pxIsland);
    static void AddConsoleCommands();
    static bool SweptSphereVsPoint(const float fSphereRadius, const Asura_AVector3 &xSphereStart, const Asura_AVector3 &xSphereDir, const Asura_AVector3 &xPoint, Asura_AVector3 &xCollisionPoint, float &fAllowedSphereMovement);
    static bool SweptSphereVsLineSegment(const float fSphereRadius, const Asura_AVector3 &xSphereStart, const Asura_AVector3 &xSphereDir, const Asura_AVector3 &xLineStart, const Asura_AVector3 &xLineEnd, Asura_AVector3 &xCollisionPoint, float &fAllowedSphereMovement);
    static float s_fGameTimeScale;
    static float s_fPhysicsGravityScalar;
    static float s_fPhysicsTime;
    static float s_fPreviousPhysicsTime;
    static float s_fTimeCorrectionScale;
    static unsigned int s_uPhysicsUpdateCount;
    static bool s_bFirstUpdateThisFrame;
    static bool s_bStaticObjectsChanged;
    static bool s_bMultithread;
    static bool s_bUseNewVehicleMethod;
    static bool s_bDisplayDebugInfo;
    static bool s_bDisplayDebugEnvCaches;
    static bool s_bDisplayDebugBroadphaseBBs;
    static bool s_bDisplayDebugCollisionFX;
    static bool s_bDisplayDebugCanPlaceAtTests;
    static bool s_bDisplayDebugMovementQueries;
    static bool s_bDisplayDebugVehicleQueries;
    static unsigned int s_uNumActiveActors;
    static unsigned int s_uNumActiveVehicleActors;
    static Asura_AVector3 s_xGravityDirection;
};
// guess: Asura_Animation_Sound: read by 1 modules; narrowest common header (35 readers)
// pdbx: 0x669E, 20 bytes
class Asura_Animation_Sound {
public:
    /* 0x0000 */ float m_fStartTime;
    /* 0x0004 */ float m_fEndTime;
    /* 0x0008 */ int m_iAnimSoundID;
    /* 0x000C */ unsigned int m_uFlags;
    /* 0x0010 */ unsigned int m_uMarkerPoint;
};
