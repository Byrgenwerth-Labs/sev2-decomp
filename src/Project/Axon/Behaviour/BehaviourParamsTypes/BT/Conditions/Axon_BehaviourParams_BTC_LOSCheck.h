#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1F850
class Axon_BehaviourParams_BTC_LOSCheck : public Axon_BehaviourParams_BTC_Base {
public:
    enum TestAgainstType {
        TEST_AGAINST_ENVIRONMENT = 0,
        TEST_AGAINST_ENTITIES = 1,
        TEST_AGAINST_EVERYTHING = 2,
        NUM_TEST_AGAINST_TYPES = 3,
    };
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_LOSCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0044 */ Axon_MetaValue m_xSourcePosition;
    /* 0x0064 */ unsigned int m_uSourceHashID;
    /* 0x0068 */ Axon_MetaValue m_xTargetPosition;
    /* 0x0088 */ unsigned int m_uTargetHashID;
    /* 0x008C */ Axon_MetaValue m_xTargetObject;
    /* 0x00AC */ float m_fMaxRange;
    /* 0x00B0 */ Axon_MetaValue m_xObjectToIgnore;
    /* 0x00D0 */ unsigned int m_uFlagsToIgnore;
    /* 0x00D4 */ unsigned int m_uFlagsToTestFor;
    /* 0x00D8 */ bool m_bBoundingBoxOnly;
    /* 0x00DC */ unsigned int m_uTestAgainstType;
    // match: 0x014B69D0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B6A20
    static const char *GetTypeNameStatic() { return "LOS Check"; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
public:




    // match: 0x014B69D0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B6A20
    static const char *GetTypeNameStatic() { return "LOS Check"; }
};
