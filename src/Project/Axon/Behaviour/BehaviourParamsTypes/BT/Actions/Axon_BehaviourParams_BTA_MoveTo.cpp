#include "Axon_BehaviourParams_BTA_MoveTo.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x0185DA50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams_BTA_MoveTo::Axon_BehaviourParams_BTA_MoveTo(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_MOVE_TO, uBehaviourType)
    , m_xDestination(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xDestinationOffsetMin(0.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xDestinationOffsetMax(0.0f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xArrivalRange(0.2f, Axon_MetaValue::METATYPE_CONSTANT)
{
    SetRequestUpdateOnFinish(true);
}







// match: 0x0185DD90
bool Axon_BehaviourParams_BTA_MoveTo::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_MOVE_TO) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185DE10
void Axon_BehaviourParams_BTA_MoveTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_MoveTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if ((uVersion == 4) || (uVersion == 3)) {
        m_xDestination.ReadFromChunkStream(xStream);
        m_xDestinationOffsetMin.ReadFromChunkStream(xStream);
        m_xDestinationOffsetMax.ReadFromChunkStream(xStream);
        m_xArrivalRange.ReadFromChunkStream(xStream);
    } else if (uVersion == 2) {
        m_xDestination.ReadFromChunkStream(xStream);
        m_xDestinationOffsetMax.ReadFromChunkStream(xStream);
        m_xArrivalRange.ReadFromChunkStream(xStream);
    } else if (uVersion == 1) {
        m_xDestination.ReadFromChunkStream(xStream);
        m_xDestinationOffsetMax.ReadFromChunkStream(xStream);
    } else if (uVersion == 0) {
        Asura_Blackboard_Var_Ref xBlackboardVarMoveTo;
        xStream >> xBlackboardVarMoveTo.m_uBlackboardTemplateHashID;
        xStream >> xBlackboardVarMoveTo.m_uBlackboardVarHashID;
        m_xDestination.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
        m_xDestination.ForceValue(xBlackboardVarMoveTo);

        float fArrivalRange;
        xStream >> fArrivalRange;
        m_xDestinationOffsetMax.ForceValue(fArrivalRange);
    }

    if (uVersion < 4) {
        SetRequestUpdateOnFinish(true);
    }
}



// match: 0x0185E140
void Axon_BehaviourParams_BTA_MoveTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xDestination.WriteToChunkStream(xStream);
    m_xDestinationOffsetMin.WriteToChunkStream(xStream);
    m_xDestinationOffsetMax.WriteToChunkStream(xStream);
    m_xArrivalRange.WriteToChunkStream(xStream);
}
