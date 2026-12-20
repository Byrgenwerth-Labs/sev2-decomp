#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x16D6D, 68 bytes, vtable 0x019D15A4
class Sniper2_BehaviourParams_BTA_FireWeapon : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_FireWeapon(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ Axon_MetaValue m_xTargetValue;
    /* 0x0040 */ bool m_bExitOnReload;
    /* 0x0041 */ bool m_bExitOnTargetDead;
    /* 0x0042 */ bool m_bFullAuto;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
