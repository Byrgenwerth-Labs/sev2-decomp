#pragma once

#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"

struct Asura_AI_NavConnection;
template <typename T> class Asura_ListElt;
class Asura_Message;
namespace Asura_Navigation { struct PathPoint; }
class Asura_ServerNode_GS2Node;
class Asura_Vector_2;
class Axon_Brain;

// pdbx: 0x4ACB, 16 bytes, vtable 0x019CA3AC
class Axon_LinkTraverser {
public:
    Axon_LinkTraverser(const unsigned int uType);
    virtual ~Axon_LinkTraverser(); // vtable +0x00
    // match: 0x0180EE10
    void SetMovement(Axon_Behaviour_Movement &xMovement) { m_pxMovement = &xMovement; }
    virtual bool ShouldStart(); // vtable +0x04
    virtual bool CanBeInterrupted() const; // vtable +0x08
    virtual void Start(); // vtable +0x0C
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x10
    virtual void PerFrameUpdate(const float fTimeslice); // vtable +0x14
    virtual void Update(const float fTimeslice); // vtable +0x18
    virtual void Stop(); // vtable +0x1C
    virtual void Pause(); // vtable +0x20
    virtual void Unpause(); // vtable +0x24
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos) const; // vtable +0x28
    unsigned int GetType() const;
    // match: 0x0180F6E0
    bool IsFinished() const { return m_bFinished; }
    // match: 0x0180F720
    bool IsStuck() const { return m_bStuck; }
    // match: 0x0180EB00
    bool IsInError() const { return m_bInError; }
protected:
    virtual bool IsValidLinkToTraverse(const Asura_AI_NavConnection *pxLink); // vtable +0x2C
    virtual bool IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint); // vtable +0x30
    Axon_Behaviour_Movement &GetMovement() const;
    Axon_Brain &GetBrain() const;
    void SetFinished(bool bFinished);
    void SetStuck(bool bStuck);
    void SetInError(bool bInError);
private:
    /* 0x0004 */ Axon_Behaviour_Movement *m_pxMovement;
    /* 0x0008 */ unsigned int m_uType;
    union {
        /* 0x000C */ unsigned int m_uFlags;
        struct {
            /* 0x000C:0 */ unsigned int m_bFinished : 1;
            /* 0x000C:1 */ unsigned int m_bStuck : 1;
            /* 0x000C:2 */ unsigned int m_bInError : 1;
        };
    };
};

// pdbx: 0x4B12, 60 bytes, vtable 0x01A13E20
class Axon_LinkTraverser_Standard : public Axon_LinkTraverser {
public:
    typedef Axon_LinkTraverser PARENT;
    Axon_LinkTraverser_Standard();
    virtual bool ShouldStart();
    virtual void Start();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void UpdateStuckDetection(const float fTimeslice); // vtable +0x34
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos) const;
    float GetStuckDetectionScore() const;
protected:
    virtual bool IsValidLinkToTraverse(const Asura_AI_NavConnection *pxLink);
    virtual bool IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint);
    bool CanTraverseFromCurrentPathPointToFollowPoint(const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPathPoint);
    virtual void UpdateFollowPoint(); // vtable +0x38
    virtual void CalculateVelocity(); // vtable +0x3C
    virtual void ApplyVelocity(); // vtable +0x40
    void UpdateNearestPointOnPath();
    /* 0x0010 */ float m_fStuckDetectionScore;
    /* 0x0014 */ float m_fDistanceToPathEnd;
    /* 0x0018 */ Asura_Vector_3 m_xNearestPointOnPath;
    /* 0x0024 */ Asura_Vector_3 m_xFollowPoint;
    /* 0x0030 */ Asura_Vector_3 m_xVelocity;
};

// pdbx: 0x4B31, 20 bytes, vtable 0x01A13ED8
class Axon_LinkTraverser_GS2 : public Axon_LinkTraverser {
public:
    typedef Axon_LinkTraverser PARENT;
    Axon_LinkTraverser_GS2();
    virtual bool ShouldStart();
    virtual void Start();
    virtual void Stop();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool CanBeInterrupted() const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos) const;
protected:
    virtual bool IsValidLinkToTraverse(const Asura_AI_NavConnection *pxLink);
    virtual bool IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint);
    void UpdateFollowPoint(const Asura_ListElt<Asura_Navigation::PathPoint> **ppxFollowPoint);
    bool TestFollowPointForGS2(const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPoint);
    Asura_ServerNode_GS2Node *GetGS2NodeFromWaypointID(unsigned short usWaypointID);
    void UseGS2Node(const Asura_ServerNode_GS2Node *pxStartGS2Node);
private:
    /* 0x0010 */ Asura_ServerNode_GS2Node *m_pxStartGS2Node;
};

// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Axon_Behaviour_Movement_Traversal : public Axon_Behaviour_Movement {
public:
    typedef Axon_Behaviour_Movement PARENT;
    Axon_Behaviour_Movement_Traversal(Axon_Brain &);
protected:
    const T1 &GetStandardTraverser() const;
    const T2 &GetGS2Traverser() const;
    T2 &GetGS2Traverser();
private:
    /* 0x0080 */ T1 m_xStandardLinkTraverser;
    /* 0x00BC */ T2 m_xGS2LinkTraverser;
};
