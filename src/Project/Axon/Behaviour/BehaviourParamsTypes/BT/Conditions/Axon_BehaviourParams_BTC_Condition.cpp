#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Condition.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"



































































// match: 0x01864FC0
// Axon_BehaviourParams_BTC_Condition::Axon_BehaviourParams_BTC_Condition
Axon_BehaviourParams_BTC_Condition::Axon_BehaviourParams_BTC_Condition(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_CONDITION, uBehaviourType), m_iCompareType(0)
{







}
// match: 0x01865160
Axon_BehaviourParams_BTC_Condition::~Axon_BehaviourParams_BTC_Condition()
{



}
// match: 0x018651E0
bool Axon_BehaviourParams_BTC_Condition::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTC_CONDITION) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType); }

// match: 0x01865260
void Axon_BehaviourParams_BTC_Condition::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_Condition::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 4u) {

        m_xLHS.ReadFromChunkStream(xStream);
        xStream >> m_iCompareType;
        m_xRHS.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 3u) {

        m_xLHS.ReadFromChunkStream(xStream);
        m_xRHS.ReadFromChunkStream(xStream);

        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        unsigned int uPropertyHashID;
        bool bRHSIsVarNotConstant;
        xStream >> uPropertyHashID;
        m_xLHS.SetPropertyHashID(0u, uPropertyHashID);

        xStream >> m_iCompareType;


        xStream >> bRHSIsVarNotConstant;

        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        xStream >> uPropertyHashID;

        Asura_Any_Type xConstant;
        xConstant.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 2u) {

        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;

        m_xLHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
        m_xLHS.ForceValue(xBBVarRef);
        unsigned int uPropertyHashID;
        bool bRHSIsVarNotConstant;
        xStream >> uPropertyHashID;
        m_xLHS.SetPropertyHashID(0u, uPropertyHashID);

        xStream >> m_iCompareType;


        xStream >> bRHSIsVarNotConstant;

        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        xStream >> uPropertyHashID;

        Asura_Any_Type xConstant;
        xConstant.ReadFromChunkStream(xStream);

        if (bRHSIsVarNotConstant) {

            m_xRHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
            m_xRHS.ForceValue(xBBVarRef);
            m_xRHS.SetPropertyHashID(0u, uPropertyHashID);

        } else {

            m_xRHS.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
            m_xRHS.ForceValue(xConstant);
        }
    }
    else if (uVersion == 1u) {

        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;

        m_xLHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
        m_xLHS.ForceValue(xBBVarRef);
        unsigned int uPropertyHashID;
        bool bRHSIsVarNotConstant;
        xStream >> uPropertyHashID;
        m_xLHS.SetPropertyHashID(0u, uPropertyHashID);

        xStream >> m_iCompareType;


        xStream >> bRHSIsVarNotConstant;

        xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
        xStream >> xBBVarRef.m_uBlackboardVarHashID;
        xStream >> uPropertyHashID;

        Asura_Any_Type xConstant;
        xConstant.OldReadFromChunkStream(xStream);

        if (bRHSIsVarNotConstant) {

            m_xRHS.ForceMetaType(Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF);
            m_xRHS.ForceValue(xBBVarRef);
            m_xRHS.SetPropertyHashID(0u, uPropertyHashID);

        } else {

            m_xRHS.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
            m_xRHS.ForceValue(xConstant);
        }
    }
    else if (uVersion == 0u)
    { // RULE-EXCEPTION: R17, compiled-out block of version 0, the one version of the chain without code: the $LN labels count its else and its if, the lines 216..220 leave its gap and the CRC is exact only with it
    }
}
// match: 0x018659E0
void Axon_BehaviourParams_BTC_Condition::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xLHS.WriteToChunkStream(xStream);
    xStream << m_iCompareType;
    m_xRHS.WriteToChunkStream(xStream);
}






















































































































































































































































































































































































// match: 0x01865A80
// Axon_BehaviourParams_BTC_ExprCondition::Axon_BehaviourParams_BTC_ExprCondition
Axon_BehaviourParams_BTC_ExprCondition::Axon_BehaviourParams_BTC_ExprCondition(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_EXPR_CONDITION, uBehaviourType)
{



}
// match: 0x01865C00
Axon_BehaviourParams_BTC_ExprCondition::~Axon_BehaviourParams_BTC_ExprCondition()
{
}
// match: 0x01865C70
bool Axon_BehaviourParams_BTC_ExprCondition::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTC_EXPR_CONDITION) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01865CF0
void Axon_BehaviourParams_BTC_ExprCondition::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_ExprCondition::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        m_xExpression.ReadFromChunkStream(xStream);
    }
}
// match: 0x01865E40
void Axon_BehaviourParams_BTC_ExprCondition::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xExpression.WriteToChunkStream(xStream);
}
