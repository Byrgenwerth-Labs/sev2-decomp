#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D1F18
class Sniper2_BehaviourParams_BTA_PlayDialogue : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_PlayDialogue(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;































    // match: 0x014B0420
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B0470
    static const char *GetTypeNameStatic() { return "S2 Play Dialogue"; }
    /* 0x0020 */ Axon_MetaValue m_xDialogueTypeValue;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
