#pragma once

#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"

struct Asura_AI_NavConnection;
template <typename T> class Asura_ListElt;
class Asura_Message;
namespace Asura_Navigation { struct PathPoint; }
class Asura_ServerNode_GS2Node;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Traverser_Type: its values are the types of the LinkTraverser classes below; its type record stands among those of Axon_Behaviour_Movement.obj
// pdbx: 0x8CE4, 4 bytes
enum Axon_Traverser_Type {
    AXON_TRAVERSER_TYPE_NONE = 0,
    AXON_TRAVERSER_TYPE_STANDARD = 1,
    AXON_TRAVERSER_TYPE_GS2 = 2,
    AXON_TRAVERSER_TYPE_FIRST_PROJECT_SPECIFIC = 3,
};

// pdbx: 0x4ACB, 16 bytes, vtable 0x019CA3AC
// vtable: 0x019CA3AC
class Axon_LinkTraverser {
public:
    // match: 0x01469280
    Axon_LinkTraverser(const unsigned int uType)
        : m_pxMovement(NULL)
        , m_uType(uType)
        , m_uFlags(0)
    {}
    // match: 0x01467C90
    virtual ~Axon_LinkTraverser() {} // vtable +0x00
    // match: 0x0180EE10
    void SetMovement(Axon_Behaviour_Movement &xMovement) { m_pxMovement = &xMovement; }
    // match: 0x01467CD0
    virtual bool ShouldStart() { return false; } // vtable +0x04
    // match: 0x014679C0
    virtual bool CanBeInterrupted() const { return true; } // vtable +0x08
    // match: 0x01467D10
    virtual void Start()
    {
        m_bFinished = false;
        m_bStuck = false;
        m_bInError = false;
    } // vtable +0x0C
    // match: 0x01467A00
    virtual bool HandleMessage(const Asura_Message *) { return false; } // vtable +0x10
    // match: 0x01467D80
    virtual void PerFrameUpdate(const float) {} // vtable +0x14
    // match: 0x01467A40
    virtual void Update(const float) {} // vtable +0x18
    // match: 0x01467A80
    virtual void Stop() {} // vtable +0x1C
    // match: 0x01467AC0
    virtual void Pause() {} // vtable +0x20
    // match: 0x01467B00
    virtual void Unpause() {} // vtable +0x24
    // match: 0x01467DC0
    virtual void RenderDebugInfo(Asura_Vector_2 &) const {} // vtable +0x28
    // match: 0x0146ED10
    unsigned int GetType() const { return m_uType; }
    // match: 0x0180F6E0
    bool IsFinished() const { return m_bFinished; }
    // match: 0x0180F720
    bool IsStuck() const { return m_bStuck; }
    // match: 0x0180EB00
    bool IsInError() const { return m_bInError; }
protected:
    // match: 0x01467E00
    virtual bool IsValidLinkToTraverse(const Asura_AI_NavConnection *) { return true; } // vtable +0x2C
    // match: 0x01467E40
    virtual bool IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *) { return true; } // vtable +0x30













    // match: 0x01468060
    Axon_Behaviour_Movement &GetMovement() const
    {
        ASURA_ASSERT(m_pxMovement, "GetMovement - this must/can never be NULL");
        return *m_pxMovement;
    }
    Axon_Brain &GetBrain() const;
    // match: 0x0146A240
    void SetFinished(bool bFinished) { m_bFinished = bFinished; }
    // match: 0x01811200
    void SetStuck(bool bStuck) { m_bStuck = bStuck; }
    // match: 0x01469E40
    void SetInError(bool bInError) { m_bInError = bInError; }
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

// vtable: 0x01A13E20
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

// vtable: 0x01A13ED8
class Axon_LinkTraverser_GS2 : public Axon_LinkTraverser {
public:
    typedef Axon_LinkTraverser PARENT;
    Axon_LinkTraverser_GS2();
    virtual bool ShouldStart();
    virtual void Start();
    virtual void Stop();
    virtual void PerFrameUpdate(const float fTimeslice);
    // match: 0x01812190
    virtual bool CanBeInterrupted() const { return false; }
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
// vtable: 0x01A23B58
// vtable: 0x019CAC50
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




// match: 0x01467B40
inline bool Axon_LinkTraverser_Standard::ShouldStart() { return true; }






















































































// match: 0x01470370
template <typename T1, typename T2>
inline Axon_Behaviour_Movement_Traversal<T1, T2>::Axon_Behaviour_Movement_Traversal(Axon_Brain &xBrain)
    : Axon_Behaviour_Movement(xBrain)
{
    RegisterTraverser(&m_xGS2LinkTraverser);
    RegisterTraverser(&m_xStandardLinkTraverser);
}

// match: 0x01470430
template <typename T1, typename T2>
inline const T1 &Axon_Behaviour_Movement_Traversal<T1, T2>::GetStandardTraverser() const { return m_xStandardLinkTraverser; }
