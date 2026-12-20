#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_SetBlackboardVar.h"

#include "Blackboard/Asura_Blackboard_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"

// data: 0x01A3B3B0
const char *Axon_BehaviourParams_BTD_SetVariable::s_aszEventStrings[EVENT_NUMEVENTS] = {
    "On Entry",
    "On Exit",
    "On Success",
    "On Failure"
};

// data: 0x01A3B3C0
const char *Axon_BehaviourParams_BTD_ExprSetVariable::s_aszEventStrings[EVENT_NUMEVENTS] = {
    "On Entry",
    "On Exit",
    "On Success",
    "On Failure"
};
























// match: 0x0186EE10
Axon_BehaviourParams_BTD_SetVariable::Axon_BehaviourParams_BTD_SetVariable(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_SET_VARIABLE, uBehaviourType)
{
}
















// match: 0x0186F0D0
bool Axon_BehaviourParams_BTD_SetVariable::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_SET_VARIABLE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186F150
void Axon_BehaviourParams_BTD_SetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_SetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;
        for (unsigned int u = 0; u < uNumEvents; ++u) {
            m_axEventParams[u].m_xLHS.ReadFromChunkStream(xStream);
            m_axEventParams[u].m_xRHS.ReadFromChunkStream(xStream);
        }
    } else if (uVersion == 0) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;
        for (unsigned int u = 0; u < uNumEvents; ++u) {
            Asura_Blackboard_Var_Ref xBBVarRef;
            xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
            xStream >> xBBVarRef.m_uBlackboardVarHashID;
            m_axEventParams[u].m_xLHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
            m_axEventParams[u].m_xLHS.ForceValue(xBBVarRef);
            m_axEventParams[u].m_xRHS.ReadFromChunkStream(xStream);
        }
    }
}








// match: 0x0186F430
void Axon_BehaviourParams_BTD_SetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << static_cast<unsigned int>(EVENT_NUMEVENTS);
    for (unsigned int u = 0; u < EVENT_NUMEVENTS; ++u) {
        m_axEventParams[u].m_xLHS.WriteToChunkStream(xStream);
        m_axEventParams[u].m_xRHS.WriteToChunkStream(xStream);
    }
}































































































































































// match: 0x0186F500
Axon_BehaviourParams_BTD_ExprSetVariable::Axon_BehaviourParams_BTD_ExprSetVariable(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_EXPR_SET_VARIABLE, uBehaviourType)
{
}







// match: 0x0186F7C0
bool Axon_BehaviourParams_BTD_ExprSetVariable::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_EXPR_SET_VARIABLE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0186F840
void Axon_BehaviourParams_BTD_ExprSetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_ExprSetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        unsigned int uNumEvents;
        xStream >> uNumEvents;
        for (unsigned int u = 0; u < uNumEvents; ++u) {
            xStream >> m_axEventParams[u].m_bInUse;
            m_axEventParams[u].m_xExpression.ReadFromChunkStream(xStream);
        }
    }
}



// match: 0x0186F9F0
void Axon_BehaviourParams_BTD_ExprSetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << static_cast<unsigned int>(EVENT_NUMEVENTS);
    for (unsigned int u = 0; u < EVENT_NUMEVENTS; ++u) {
        xStream << m_axEventParams[u].m_bInUse;
        m_axEventParams[u].m_xExpression.WriteToChunkStream(xStream);
    }
}
