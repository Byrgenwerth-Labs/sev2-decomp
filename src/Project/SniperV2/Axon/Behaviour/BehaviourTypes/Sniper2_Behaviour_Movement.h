#pragma once

#include "AI/Asura_Nav_Types.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement_Traversal.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
struct Asura_AI_NavConnection;
class Asura_AVector3;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
template <typename T> class Asura_ListElt;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Project_Brain;
class Sniper2_Behaviour_Movement;

// pdbx: 0x1718E, 60 bytes, vtable 0x019CA358
// vtable: 0x019CA358
class Sniper2_LinkTraverser_Standard : public Axon_LinkTraverser_Standard {
public:
    typedef Axon_LinkTraverser_Standard PARENT;
    Sniper2_LinkTraverser_Standard();
    virtual void UpdateStuckDetection(const float fTimeslice);
    const Asura_Vector_3 GetNearestPointOnPath() const;
    // match: 0x0146ED50
    const Asura_Vector_3 GetFollowPoint() const { return m_xFollowPoint; }
protected:
    virtual void ApplyVelocity();
    Sniper2_Behaviour_Movement &GetSniper2Movement();
};

// guess: Sniper2TestTreeFunctor: out-of-line functions in Sniper2_Behaviour_Movement.cpp (2)
// pdbx: 0x174A5, 12 bytes
class Sniper2TestTreeFunctor {
public:
    Sniper2TestTreeFunctor(const Asura_Vector_3 &xPos, const Asura_Navigation::TestParams &xTestParams);
    void VisitNode(const unsigned int uNodeIndex);
    /* 0x0000 */ const Asura_Vector_3 &m_xTestPosition;
    /* 0x0004 */ const Asura_Navigation::TestParams &m_xTestParams;
    /* 0x0008 */ bool m_bValid;
};

// guess: Sniper2_Traverser_Type: continues Axon_Traverser_Type for the class below; its type record stands among those of Sniper2_Behaviour_Movement.obj
// pdbx: 0x1741F, 4 bytes
enum Sniper2_Traverser_Type {
    SNIPER2_TRAVERSER_TYPE_ENVHOOK = 3,
    NUM_SNIPER2_TRAVERSER_TYPES = 4,
};

// guess: Sniper2_LinkTraverser_EnvHook: out-of-line functions in Sniper2_Behaviour_Movement.cpp (14)
// pdbx: 0x171E2, 40 bytes, vtable 0x019CA4AC
// vtable: 0x019CA4AC
class Sniper2_LinkTraverser_EnvHook : public Axon_LinkTraverser {
public:
    typedef Axon_LinkTraverser PARENT;
    Sniper2_LinkTraverser_EnvHook();
    virtual bool ShouldStart();
    virtual void Start();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void Stop();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos) const;
private:
    virtual unsigned int FindAttractorBP(); // vtable +0x34
    virtual void UseEnvHook(); // vtable +0x38
    virtual bool IsValidLinkToTraverse(const Asura_AI_NavConnection *pxLink);
    virtual bool IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint);
    void UpdateFollowPoint(const Asura_ListElt<Asura_Navigation::PathPoint> **ppxFollowPoint);
    bool TestFollowPointForEnvHook(const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPoint);
    float CalculateLookAheadDistance();
    Axon_Project_Brain &GetActorBrain() const;
    /* 0x0010 */ bool m_bUsedHook;
    /* 0x0014 */ const Asura_ListElt<Asura_Navigation::PathPoint> *m_pxPathPointEltToStart;
    /* 0x0018 */ const Asura_ListElt<Asura_Navigation::PathPoint> *m_pxPathPointEltToEnd;
    /* 0x001C */ Asura_Vector_3 m_xFollowPoint;
};

// pdbx: 0x171BB, 348 bytes, vtable 0x019CA510
// vtable: 0x019CA510
class Sniper2_Behaviour_Movement : public Axon_Behaviour_Movement_Traversal<Sniper2_LinkTraverser_Standard,Axon_LinkTraverser_GS2> {
    friend class Sniper2_LinkTraverser_Standard;
    friend class Sniper2_LinkTraverser_EnvHook;
public:
    enum MOVEMENT_MODE {
        MOVEMENT_IDLE = 0,
        MOVEMENT_MOVING = 1,
        MOVEMENT_ENV_HOOK = 2,
    };
    class OBBAndColour {
    public:
        OBBAndColour(const Asura_OBB &xOBB, unsigned int uColour);
        /* 0x0000 */ Asura_OBB m_xOBB;
        /* 0x0050 */ unsigned int m_uColour;
    };
    typedef Axon_Behaviour_Movement_Traversal<Sniper2_LinkTraverser_Standard,Axon_LinkTraverser_GS2> PARENT;
    Sniper2_Behaviour_Movement(Axon_Project_Brain &xBrain);
    virtual void Update(const float fTimeslice);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool StartPathTraversal();
    virtual bool StopPathTraversal();
    virtual bool FindPathToWithOri(const Asura_Vector_3 &xDestPos, const Asura_Matrix_3x3 &xDestOri);
    virtual Asura_Navigation::NavigationFunctor::Status AsynchFindPathTo(const Asura_Vector_3 &xDestPos);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    bool IsOnEnvHook() const;
    // match: 0x01481BE0
    bool IsMoving() const { return m_eMovementMode == MOVEMENT_MOVING; }
    bool IsIdle() const;
    void GetDestinationPosition(Asura_Vector_3 &xDestPos);
    void SetShouldForceMoveDirection(bool bVal);
protected:
    virtual void CalculateIsAtFinalDestination();
    virtual void OnPathChanged();
    void UpdateDestinationPositionForActor(const Asura_Vector_3 &xDestPos, Asura_Vector_3 &xNewDestPos);
    void GetOriginalPathCollisionOBB(Asura_OBB &) const;
    void MakeCollisionOBB(const Asura_Vector_3 &xStartPosition, const Asura_Vector_3 &xEndPosition, const Asura_Bounding_Box &xBoundingBox, Asura_OBB &xCollisionOBB);
    void ResetCollisionAvoidanceIfRequired();
    bool IsPointInWaypointedSpace(const Asura_Vector_3 &xPoint);
    void ExtrudeAvoidPositions(unsigned int &uNumberOfAvoidPositions, Asura_AVector3 *pxPositions);
    bool ValidatePoint(const Asura_Vector_3 &xPosition, const Asura_Bounding_Box &xActorBB);
    bool ActorAtPointInOBB(const Asura_Vector_3 &xPosition, const Asura_Bounding_Box &xActorBB, const Asura_OBB &xOBBToTest);
    void StringPull(Asura_ListElt<Asura_Navigation::PathPoint> *pxStartPoint, Asura_ListElt<Asura_Navigation::PathPoint> *pxEndPoint, const Asura_Bounding_Box &xActorBB);
    bool TestLink(const Asura_Vector_3 &xStartOfLink, const Asura_Vector_3 &xEndOfLink, const Asura_Bounding_Box &xActorBB);
    void DoCollisionAvoidance();
private:
    void SetMovementMode(Sniper2_Behaviour_Movement::MOVEMENT_MODE eMode);
    Sniper2_Behaviour_Movement::MOVEMENT_MODE GetMovementMode() const;
    void SetMovementType();
    Axon_Project_Brain &GetActorBrain() const;
    /* 0x00D0 */ Sniper2_Behaviour_Movement::MOVEMENT_MODE m_eMovementMode;
    /* 0x00D4 */ Sniper2_LinkTraverser_EnvHook m_xEnvHookTraverser;
    /* 0x00FC */ bool m_bForceMoveDir;
    /* 0x00FD */ bool m_bTurnRequested;
    /* 0x00FE */ bool m_bStopWithOrientationRequired;
    /* 0x0100 */ Asura_Matrix_3x3 m_xStopOrientation;
    /* 0x0124 */ bool m_bAvoidingCollision;
    /* 0x0128 */ unsigned int m_uEntityBeingAvoided;
    /* 0x012C */ Asura_Vector_3 m_xEntityPosition;
    /* 0x0138 */ Asura_ListElt<Asura_Navigation::PathPoint> *m_pxPathPointOfAvoidance;
public:
private:
    /* 0x013C */ Asura_Collection_LinkedList<Sniper2_Behaviour_Movement::OBBAndColour> s_xDebugRenderList;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
























// match: 0x01469110
inline void Sniper2_Behaviour_Movement::SetShouldForceMoveDirection(bool bVal) { m_bForceMoveDir = bVal; }


















// match: 0x0146A2A0
inline void Sniper2_Behaviour_Movement::SetMovementMode(Sniper2_Behaviour_Movement::MOVEMENT_MODE eMode) { m_eMovementMode = eMode; }

























// match: 0x0146EDB0
inline Sniper2_Behaviour_Movement::OBBAndColour::OBBAndColour(const Asura_OBB &xOBB, unsigned int uColour)
    : m_xOBB(xOBB)
    , m_uColour(uColour)
{
}
