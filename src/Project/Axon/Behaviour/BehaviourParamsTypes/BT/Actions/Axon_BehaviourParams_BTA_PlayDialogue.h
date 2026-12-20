#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1DAC0
class Axon_BehaviourParams_BTA_PlayDialogue : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_PlayDialogue(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185E740
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185E790
    static const char *GetTypeNameStatic() { return "Play Dialogue"; }
    /* 0x0020 */ Axon_MetaValue m_xDialogueMeta;
    union {
        /* 0x0040 */ unsigned int m_uFlags;
        struct {
            /* 0x0040:0 */ unsigned int m_bWaitForDialogueCompletion : 1;
        };
    };
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
