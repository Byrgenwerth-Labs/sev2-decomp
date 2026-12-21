#include "Axon_BehaviourParams_BTA_SetBlackboardVar.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
















































// match: 0x0185F980
Axon_BehaviourParams_BTA_SetVariable::Axon_BehaviourParams_BTA_SetVariable(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTA_SET_VARIABLE, uBehaviourType)
{











}
// match: 0x0185FB80
bool Axon_BehaviourParams_BTA_SetVariable::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_SET_VARIABLE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x0185FC00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_BehaviourParams_BTA_SetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_SetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 3u)
    {
        m_xLHS.ReadFromChunkStream(xStream);
        m_xRHS.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 2u)
    {
        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        m_xLHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
        m_xLHS.ForceValue(xBBVarRef);

        m_xRHS.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 1u)
    {
        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        m_xLHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
        m_xLHS.ForceValue(xBBVarRef);

        Asura_Any_Type xAnyType;
        xAnyType.ReadFromChunkStream(xStream);
        m_xRHS.ForceValue(xAnyType);
    }
    else if (uVersion == 0u)
    {
        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        m_xLHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
        m_xLHS.ForceValue(xBBVarRef);

        Asura_Any_Type xAnyType;
        xAnyType.OldReadFromChunkStream(xStream);
        m_xRHS.ForceValue(xAnyType);
    }
}
// match: 0x0185FFE0
void Axon_BehaviourParams_BTA_SetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xLHS.WriteToChunkStream(xStream);
    m_xRHS.WriteToChunkStream(xStream);
}






























































































































// match: 0x01860070
Axon_BehaviourParams_BTA_ExprSetVariable::Axon_BehaviourParams_BTA_ExprSetVariable(const unsigned int uBehaviourType) : PARENT(AXON_BP_TYPE_BTA_EXPR_SET_VARIABLE, uBehaviourType)
{



}
// match: 0x01860250
bool Axon_BehaviourParams_BTA_ExprSetVariable::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_EXPR_SET_VARIABLE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018602D0
void Axon_BehaviourParams_BTA_ExprSetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_ExprSetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0u)
    {
        m_xExpression.ReadFromChunkStream(xStream);
    }
}
// match: 0x01860420
void Axon_BehaviourParams_BTA_ExprSetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xExpression.WriteToChunkStream(xStream);
}
