#include "Axon_BehaviourParams_BTA_TurnTo.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x01860990
Axon_BehaviourParams_BTA_TurnTo::Axon_BehaviourParams_BTA_TurnTo(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_TURN_TO, uBehaviourType)
    , m_xTurnTo(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_uMarkerHashID(0)
    , m_xTolerance(3.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_bExitOnAlignment(true)
    , m_bFlattenToLocalSpace(true)
{
}



// match: 0x01860BE0
bool Axon_BehaviourParams_BTA_TurnTo::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_TURN_TO) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01860C60
void Axon_BehaviourParams_BTA_TurnTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_TurnTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 6) {
        m_xTurnTo.ReadFromChunkStream(xStream);
        xStream >> m_uMarkerHashID;
        m_xTolerance.ReadFromChunkStream(xStream);
        xStream >> m_bExitOnAlignment;
        xStream >> m_bFlattenToLocalSpace;
    } else if (uVersion == 5) {
        m_xTurnTo.ReadFromChunkStream(xStream);
        xStream >> m_uMarkerHashID;
        m_xTolerance.ReadFromChunkStream(xStream);
        xStream >> m_bExitOnAlignment;
    } else if (uVersion == 4) {
        m_xTurnTo.ReadFromChunkStream(xStream);
        xStream >> m_uMarkerHashID;
        m_xTolerance.ReadFromChunkStream(xStream);
    } else if (uVersion == 3) {
        m_xTurnTo.ReadFromChunkStream(xStream);
        m_xTolerance.ReadFromChunkStream(xStream);
    } else if (uVersion == 2) {
        m_xTurnTo.ReadFromChunkStream(xStream);
    } else if (uVersion == 1) {
        Axon_MetaValue xDummyObjectGuidMetaValue;
        xDummyObjectGuidMetaValue.ReadFromChunkStream(xStream);
    } else if (uVersion == 0) {
        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        m_xTurnTo.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
        m_xTurnTo.ForceValue(xBBVarRef);
    }
}



// match: 0x01860FE0
void Axon_BehaviourParams_BTA_TurnTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xTurnTo.WriteToChunkStream(xStream);
    xStream << m_uMarkerHashID;
    m_xTolerance.WriteToChunkStream(xStream);
    xStream << m_bExitOnAlignment;
    xStream << m_bFlattenToLocalSpace;
}
