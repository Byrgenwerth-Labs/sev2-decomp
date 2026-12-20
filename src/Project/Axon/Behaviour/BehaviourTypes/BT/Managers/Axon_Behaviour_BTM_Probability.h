#pragma once

#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "Collections/Asura_Collection_Vector.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Behaviour;
class Axon_BehaviourParams;
class Axon_Brain;

// pdbx: 0x4E86, 88 bytes, vtable 0x01A1C000
class Axon_Behaviour_BTM_Probability : public Axon_Behaviour_BTM_Base {
public:
    typedef Axon_Behaviour_BTM_Base PARENT;
    Axon_Behaviour_BTM_Probability(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual void DoUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Update(const float fTimeslice);
    // match: 0x01852070
    virtual unsigned int GetDebugTextColour() const { return 0xFF00FF36; }
private:
    Axon_Behaviour *PickChildToRun(const Axon_Behaviour *pxOldActiveChild);
    void OnActiveChildFinished();
    /* 0x0040 */ Asura_Collection_Vector<Axon_Behaviour *> m_xExecutedChildren;
    /* 0x0050 */ bool m_bAnyChildFinishedInError;
    /* 0x0051 */ bool m_bAnyChildFinishedWithSuccess;
    /* 0x0054 */ Axon_Behaviour *m_pxActiveChild;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
