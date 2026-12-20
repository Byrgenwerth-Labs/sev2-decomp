#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1FB54
class Axon_BehaviourParams_BTC_OrientationCheck : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_OrientationCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01868590
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018685E0
    static const char *GetTypeNameStatic() { return "Orientation Check"; }
    /* 0x0044 */ int m_iOrientationCheckMode;
    /* 0x0048 */ Axon_MetaValue m_xPositionOrOrientation;
    /* 0x0068 */ Axon_MetaValue m_xTolerance;
    /* 0x0088 */ bool m_bResolveToPlane;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
