#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// guess: AxonPhysicsCheckType: read by 3 modules; narrowest common header (3 readers)
// pdbx: 0x7513, 4 bytes
enum AxonPhysicsCheckType {
    AXON_PHYSCHECK_OWNER = 0,
    AXON_PHYSCHECK_OBB = 1,
    AXON_PHYSCHECK_SPHERE = 2,
    AXON_PHYSCHECK_TYPE_NUM_ENTRIES = 3,
};

extern const char *s_aszAxonPhysicsCheckTypeStrings[AXON_PHYSCHECK_TYPE_NUM_ENTRIES];

// vtable: 0x01A1FCD0
class Axon_BehaviourParams_BTC_PhysicsCheck : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_PhysicsCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0044 */ Axon_MetaValue m_xPositionFrom;
    /* 0x0064 */ Axon_MetaValue m_xPositionTo;
    /* 0x0084 */ AxonPhysicsCheckType m_ePhysicsCheckType;
    /* 0x0088 */ Axon_MetaValue m_xObjectForOBB;
    /* 0x00A8 */ Axon_MetaValue m_xSphereRadius;
    /* 0x00C8 */ bool m_bCollideWithStaticObjects;
    /* 0x00C9 */ bool m_bCollideWithExternalControlObjects;
    /* 0x00CA */ bool m_bCollideWithActorObjects;
    /* 0x00CB */ bool m_bCollideWithEnvironment;
    /* 0x00CC */ bool m_bCollideWithDynamicObjects;
    /* 0x00D0 */ Axon_MetaValue m_xSecondObjectToIgnore;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
public:























    // match: 0x01868C10
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01868C60
    static const char *GetTypeNameStatic() { return "Physics Check"; }
};
