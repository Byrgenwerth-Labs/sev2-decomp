#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x16C67, 224 bytes, vtable 0x019D2890
class Sniper2_BehaviourParams_BTA_SelectEmergePoint : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_SelectEmergePoint(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Axon_MetaValue m_xCoverNode;
    /* 0x0040 */ Axon_MetaValue m_xThreatPosition;
    /* 0x0060 */ Axon_MetaValue m_xPosition;
    /* 0x0080 */ Axon_MetaValue m_xOrientation;
    /* 0x00A0 */ Axon_MetaValue m_xPopOutAnim;
    /* 0x00C0 */ Axon_MetaValue m_xPopInAnim;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};






















// match: 0x014B2080
inline const char *Sniper2_BehaviourParams_BTA_SelectEmergePoint::GetTypeName() const { return Sniper2_BehaviourParams_BTA_SelectEmergePoint::GetTypeNameStatic(); }
// match: 0x014B20D0
inline const char *Sniper2_BehaviourParams_BTA_SelectEmergePoint::GetTypeNameStatic() { return "Select Emerge Point"; }
