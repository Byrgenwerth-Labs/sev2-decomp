#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1D730
class Axon_BehaviourParams_BTA_MoveAwayFrom : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_MoveAwayFrom(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;










    // match: 0x0185D660
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185D6B0
    static const char *GetTypeNameStatic() { return "Move Away From"; }
    /* 0x0020 */ Axon_MetaValue m_xSource;
    /* 0x0040 */ Axon_MetaValue m_xMaximumRange;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
