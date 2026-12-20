#pragma once

#include "Behaviour/BehaviourTypes/BT/Axon_Behaviour_BT_Base.h"

// vtable: 0x01A14180
class Axon_Behaviour_BTA_Base : public Axon_Behaviour_BT_Base {
    typedef Axon_Behaviour_BT_Base PARENT;
public:
    Axon_Behaviour_BTA_Base(const unsigned int, Axon_Brain &);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual bool IsBaseOrDerivativeOf(const unsigned int) const;

private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
