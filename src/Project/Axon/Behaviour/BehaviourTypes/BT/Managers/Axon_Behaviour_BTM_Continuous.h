#pragma once

#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "Collections/Deprecated/Asura_LinkList.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Behaviour;
class Axon_BehaviourParams;
class Axon_Brain;

// pdbx: 0x4DE2, 92 bytes, vtable 0x01A1BA78
class Axon_Behaviour_BTM_Continuous : public Axon_Behaviour_BTM_Base {
public:
    typedef Axon_Behaviour_BTM_Base PARENT;
    Axon_Behaviour_BTM_Continuous(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual void DoUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Update(const float fTimeslice);
    // match: 0x0184D010
    virtual void RequestTerminate() { m_bExternallyRequestedChildToTerminate = 1; }
    // match: 0x0184D060
    virtual unsigned int GetDebugTextColour() const { return 0xFFFF0000; }
private:
    void OnActiveChildFinished();
    /* 0x0040 */ float m_fUpdatePeriod;
    /* 0x0044 */ float m_fUpdateTimer;
    /* 0x0048 */ Asura_LinkList<Axon_Behaviour *> m_xExecutedChildren;
    union {
        /* 0x0054 */ unsigned int m_uContinuousNodeFlags;
        struct {
            /* 0x0054:0 */ unsigned int m_bAnyChildFinishedInError : 1;
            /* 0x0054:1 */ unsigned int m_bAnyChildFinishedWithSuccess : 1;
            /* 0x0054:2 */ unsigned int m_bWaitingForChildToTerminate : 1;
            /* 0x0054:3 */ unsigned int m_bExternallyRequestedChildToTerminate : 1;
        };
    };
    /* 0x0058 */ Axon_Behaviour *m_pxActiveChild;
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
