#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_TimerFilter: out-of-line functions in Axon_Behaviour_BTD_TimerFilter.cpp (10)
// pdbx: 0x540B, 72 bytes, vtable 0x01A1B768
class Axon_Behaviour_BTD_TimerFilter : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_TimerFilter(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void Deactivate();
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
private:
    /* 0x003C */ float m_fFilterDuration;
    /* 0x0040 */ float m_fNextAllowedTime;
    union {
        /* 0x0044 */ unsigned short m_usTimerFilterFlags;
        struct {
            /* 0x0044:0 */ unsigned short m_bOnSuccess : 1;
            /* 0x0044:1 */ unsigned short m_bOnFailure : 1;
            /* 0x0044:2 */ unsigned short m_bOnTermination : 1;
            /* 0x0044:3 */ unsigned short m_bDidWork : 1;
        };
    };
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
