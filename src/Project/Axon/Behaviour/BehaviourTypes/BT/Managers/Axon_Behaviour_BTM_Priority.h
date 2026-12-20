#pragma once

#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "Collections/Deprecated/Asura_LinkList.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Behaviour;
class Axon_Brain;

// vtable: 0x01A1BE38
class Axon_Behaviour_BTM_Serial : public Axon_Behaviour_BTM_Base {
public:
    typedef Axon_Behaviour_BTM_Base PARENT;
    Axon_Behaviour_BTM_Serial(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void DoUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Update(const float fTimeslice);
    // match: 0x01850F00
    virtual unsigned int GetDebugTextColour() const { return 0xFFB0D6FB; }
private:
    void OnActiveChildFinished();
    /* 0x0040 */ Asura_LinkList<Axon_Behaviour *> m_xExecutedChildren;
    /* 0x004C */ bool m_bAnyChildFinishedInError;
    /* 0x004D */ bool m_bAnyChildFinishedWithSuccess;
    /* 0x0050 */ Axon_Behaviour *m_pxActiveChild;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
