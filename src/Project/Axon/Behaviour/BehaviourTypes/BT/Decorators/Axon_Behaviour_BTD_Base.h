#pragma once

#include "Behaviour/BehaviourTypes/BT/Axon_Behaviour_BT_Base.h"
// vtable: 0x019D00B8
class Axon_Behaviour_BTD_Base : public Axon_Behaviour_BT_Base {
    typedef Axon_Behaviour_BT_Base PARENT;
public:
    // match: 0x014A7AF0
    Axon_Behaviour_BTD_Base(const unsigned int uBehaviourType, Axon_Brain &xBrain) : PARENT(uBehaviourType, xBrain) {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual bool IsBaseOrDerivativeOf(const unsigned int) const;
protected:
    virtual unsigned int GetDebugTextColour() const { return 0xFFA937CF; } // match: 0x014A7B60

private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
