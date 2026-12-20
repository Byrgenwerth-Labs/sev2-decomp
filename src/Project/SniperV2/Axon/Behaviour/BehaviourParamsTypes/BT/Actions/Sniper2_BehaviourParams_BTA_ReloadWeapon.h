#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x019D25BC
class Sniper2_BehaviourParams_BTA_ReloadWeapon : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_ReloadWeapon(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B1720
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B1770
    static const char *GetTypeNameStatic() { return "Reload Weapon"; }
    /* 0x0020 */ Axon_MetaValue m_xTargetValue;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
