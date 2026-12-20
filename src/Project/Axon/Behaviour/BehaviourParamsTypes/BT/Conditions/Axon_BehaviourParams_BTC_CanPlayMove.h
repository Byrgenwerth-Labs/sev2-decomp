#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1EDF8
// pdbx: 0x765D, 108 bytes, vtable 0x01A1EDF8
class Axon_BehaviourParams_BTC_CanPlayMove : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_CanPlayMove(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;



























    // match: 0x018645C0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01864610
    static const char *GetTypeNameStatic() { return "Can Play Move"; }
    /* 0x0044 */ Axon_MetaValue m_xObjectToCheck;
    /* 0x0064 */ unsigned int m_uMoveHashID;
    union {
        /* 0x0068 */ unsigned char m_ucFlags;
        struct {
            /* 0x0068:0 */ unsigned char m_bTrueOrFalse : 1;
        };
    };
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
