#pragma once

#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "Collections/Asura_Collection_Vector.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Behaviour;
class Axon_Brain;

// vtable: 0x01A1BC60
class Axon_Behaviour_BTM_Parallel : public Axon_Behaviour_BTM_Base {
public:
    typedef Axon_Behaviour_BTM_Base PARENT;
    Axon_Behaviour_BTM_Parallel(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void DoUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Update(const float fTimeslice);
    // match: 0x0184F470
    virtual void RequestTerminate() { m_bWaitingForChildToTerminate = true; }
    // match: 0x0184F4B0
    virtual unsigned int GetDebugTextColour() const { return 0xFFF9B464; }
private:
    void OnActiveChildFinished(Axon_Behaviour *pxFinishedChild);
    /* 0x0040 */ Asura_Collection_Vector<Axon_Behaviour *> m_xExecutedChildren;
    /* 0x0050 */ bool m_bAnyChildFinishedInError;
    /* 0x0051 */ bool m_bAnyChildFinishedWithSuccess;
    /* 0x0052 */ bool m_bWaitingForChildToTerminate;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
