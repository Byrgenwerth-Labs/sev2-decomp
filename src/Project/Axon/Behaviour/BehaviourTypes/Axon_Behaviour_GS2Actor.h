#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Collections/Deprecated/Asura_LinkList.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Behaviour_GS2Interface;
class Axon_Brain;



















// vtable: 0x01A12AF0
class Axon_Behaviour_GS2Actor : public Axon_Behaviour {
public:
    enum LinkChoiceResult {
        LCR_NO_LINKS_EXIST = 0,
        LCR_NO_LINKS_AVAILABLE = 1,
        LCR_LINK_CHOSEN = 2,
        LCR_ERROR = 3,
    };
    enum State {
        UNSET = 0,
        MOVING_TO_ATTRACTOR = 1,
        AT_NODE = 2,
        ON_LINK = 3,
        FINISHED = 4,
        NUM_STATES = 5,
    };
    typedef Axon_Behaviour PARENT;
    Axon_Behaviour_GS2Actor(Axon_Brain &xBrain);
    virtual ~Axon_Behaviour_GS2Actor();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;

    // match: 0x01467680
    virtual const char *GetName() const { return "GS2 Actor"; }
    // match: 0x01879520
    void SetInitialNodeGuid(const unsigned int uGuid) { m_uInitialNodeGuid = uGuid; }
    // match: 0x01879570
    void SetTeleportToInitialNode(const bool bVal) { m_bTeleportToInitialNode = bVal; }






    // match: 0x017FBAE0
    unsigned int GetCurrentEntityGuid() const { return m_uCurrentEntityGuid; }

    // match: 0x01806960
    const Asura_LinkList<unsigned int> &GetLinksToTake() const { return m_xLinksToTake; }
    // match: 0x018069A0
    const Asura_LinkList<unsigned int> &GetRoute() const { return m_xRoute; }
    // match: 0x017FD230
    void IncrementAlongRoute() { m_xRoute.PopFront(); }
    // match: 0x018069E0
    void ClearRoute() { m_xRoute.Clear(); }
    void AppendRoute(const Asura_LinkList<unsigned int> &xRoute);
    static bool FollowSurfaceTest(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, float &fDistanceToIntersection, Asura_Vector_3 &xSurfaceNormal);
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
public:
protected:
    virtual Axon_Behaviour_GS2Actor::LinkChoiceResult ChooseLinkToTake(const unsigned int uSourceNodeGuid, unsigned int &uLinkGuid); // vtable +0x74








    // match: 0x017FEBE0
    int GetCurrentState() const { return m_iState; }
    bool ShouldSkipNextNode() const;
    bool ShouldSkipAllNodes() const;
    const Asura_LinkList<unsigned int> &GetNodesToSkip() const;
    void SetSkipNextNode(bool);
    void SetSkipAllNodes(bool);
    virtual const char *GetStateString() const; // vtable +0x78
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
public:
protected:
    void SwitchToState(const int iNextState, const unsigned int uNextEntityGuid);
    virtual void EnterState(const int iState, const unsigned int uNextEntityGuid); // vtable +0x7C
    virtual void ExitState(const int iState); // vtable +0x80
private:
    void UpdateStateMovingToAttractor();
    void UpdateStateAtNode();
    void UpdateStateOnLink();
    Axon_Behaviour_GS2Interface *GetInterface(Axon_Behaviour *pxBehaviour);
    /* 0x0024 */ int m_iState;
    /* 0x0028 */ bool m_bLeaveNode;
    /* 0x0029 */ bool m_bTeleportToInitialNode;
    /* 0x002C */ float m_fRemainingTimeslice;
    /* 0x0030 */ unsigned int m_uInitialNodeGuid;
    /* 0x0034 */ unsigned int m_uCurrentEntityGuid;
    /* 0x0038 */ unsigned int m_uPendingBTHash;
    /* 0x003C */ Asura_LinkList<unsigned int> m_xLinksToTake;
    /* 0x0048 */ bool m_bSkipNextNode;
    /* 0x0049 */ bool m_bSkipAllNodes;
    /* 0x004C */ Asura_LinkList<unsigned int> m_xNodesToSkip;
    /* 0x0058 */ Asura_LinkList<unsigned int> m_xRoute;
    static const char *s_pszStateStrings[5];
    static const unsigned int uCURRENT_CHUNK_VERSION = 12u;
};
