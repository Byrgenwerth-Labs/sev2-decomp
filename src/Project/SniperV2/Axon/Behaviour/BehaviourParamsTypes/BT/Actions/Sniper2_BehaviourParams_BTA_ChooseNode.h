#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_ChooseNode.h"

class Asura_Chunk_Stream;

// guess: Sniper2_BehaviourParams_BTA_ChooseNode: out-of-line functions in Sniper2_BehaviourParams_BTA_ChooseNode.cpp (3)
// pdbx: 0x16E96, 168 bytes, vtable 0x019D0E98
class Sniper2_BehaviourParams_BTA_ChooseNode : public Axon_BehaviourParams_BTA_ChooseNode {
public:
    typedef Axon_BehaviourParams_BTA_ChooseNode PARENT;
    Sniper2_BehaviourParams_BTA_ChooseNode(const unsigned int uBehaviourType);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
