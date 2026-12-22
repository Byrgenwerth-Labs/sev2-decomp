#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Condition.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Condition.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A18210
const Axon_Behaviour_BTC_Condition::EvalCompFuncPtr Axon_Behaviour_BTC_Condition::s_apfnCompareEvaluateFunc[Axon_Behaviour_BTC_Condition::COMPARE_END_ENUM] = {
    NULL,
    &Axon_Behaviour_BTC_Condition::EvalObjectIsSet,
    &Axon_Behaviour_BTC_Condition::EvalObjectIsUnset,
    &Axon_Behaviour_BTC_Condition::EvalBoolIsTrue,
    &Axon_Behaviour_BTC_Condition::EvalBoolIsFalse,
    &Axon_Behaviour_BTC_Condition::EvalLessThan,
    &Axon_Behaviour_BTC_Condition::EvalLessOrEqual,
    &Axon_Behaviour_BTC_Condition::EvalEqualTo,
    &Axon_Behaviour_BTC_Condition::EvalGreaterOrEqual,
    &Axon_Behaviour_BTC_Condition::EvalGreaterThan,
    &Axon_Behaviour_BTC_Condition::EvalNotEqualTo
};

























// match: 0x018350F0
Axon_Behaviour_BTC_Condition::Axon_Behaviour_BTC_Condition(Axon_Brain &xBrain)
    : Axon_Behaviour_BTC_Base(907u, xBrain)
{
}
// match: 0x01835220
bool Axon_Behaviour_BTC_Condition::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 907u) ? true : Axon_Behaviour_BTC_Base::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018352A0
// stop: CRC: $LN base +5 with the lines exact; if/else chains in place of the early returns reach +4 at most
void Axon_Behaviour_BTC_Condition::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_Condition::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    Axon_Behaviour_BTC_Base::ReadFromChunkStream(xStream);

    if (uVersion == 4u) { return; }


    if (uVersion == 3u) {

        Axon_MetaValue xLHS, xRHS;
        xLHS.ReadFromChunkStream(xStream);
        int iCompareType;
        xStream >> iCompareType;
        xRHS.ReadFromChunkStream(xStream);
        return; }
    if (uVersion == 2u) {


        Asura_Blackboard_Var_Ref xLHSBlackboardVarRef;
        unsigned int uLHSPropertyHashID;
        bool bRHSIsVarNotConstant;
        Asura_Blackboard_Var_Ref xRHSBlackboardVarRef;
        unsigned int uRHSPropertyHashID;
        Asura_Any_Type xRHSConstant;
        int iCompareType;
        xStream >> xLHSBlackboardVarRef.m_uBlackboardTemplateHashID;
        xStream >> xLHSBlackboardVarRef.m_uBlackboardVarHashID;
        xStream >> uLHSPropertyHashID;

        xStream >> iCompareType;
        xStream >> bRHSIsVarNotConstant;
        xStream >> xRHSBlackboardVarRef.m_uBlackboardTemplateHashID;
        xStream >> xRHSBlackboardVarRef.m_uBlackboardVarHashID;
        xStream >> uRHSPropertyHashID;
        xRHSConstant.ReadFromChunkStream(xStream);
        return; }
    if (uVersion == 1u) {


        Asura_Blackboard_Var_Ref xLHSBlackboardVarRef;
        unsigned int uLHSPropertyHashID;
        bool bRHSIsVarNotConstant;
        Asura_Blackboard_Var_Ref xRHSBlackboardVarRef;
        unsigned int uRHSPropertyHashID;
        Asura_Any_Type xRHSConstant;
        int iCompareType;
        xStream >> xLHSBlackboardVarRef.m_uBlackboardTemplateHashID;
        xStream >> xLHSBlackboardVarRef.m_uBlackboardVarHashID;
        xStream >> uLHSPropertyHashID;

        xStream >> iCompareType;
        xStream >> bRHSIsVarNotConstant;
        xStream >> xRHSBlackboardVarRef.m_uBlackboardTemplateHashID;
        xStream >> xRHSBlackboardVarRef.m_uBlackboardVarHashID;
        xStream >> uRHSPropertyHashID;
        xRHSConstant.OldReadFromChunkStream(xStream);
    }



}
// match: 0x01835880
void Axon_Behaviour_BTC_Condition::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Axon_Behaviour_BTC_Base::WriteToChunkStream(xStream);
}


// match: 0x018358F0
void Axon_Behaviour_BTC_Condition::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s", GetConditionString(), GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x018359F0
bool Axon_Behaviour_BTC_Condition::IsBinaryCompareType(const int iCompareType)
{
    switch (iCompareType) {
    case LESS_THAN:
    case LESS_OR_EQUAL:
    case EQUAL_TO:
    case GREATER_OR_EQUAL:
    case GREATER_THAN:
    case NOT_EQUAL_TO:

        return true;
    default:

        return false;
    }
}
// match: 0x01835A50
bool Axon_Behaviour_BTC_Condition::CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(907u)) {
        return false;
    }

    const Axon_BehaviourParams_BTC_Condition &xConditionParams = static_cast<const Axon_BehaviourParams_BTC_Condition &>(xParams);

    Asura_Any_Type xLHSValue;
    if (!xConditionParams.m_xLHS.ResolveToValue(*this, xLHSValue, Asura_Any_Type::s_xEmpty)) {
        SetInError(true);
        return false;
    }

    Asura_Any_Type xRHSValue;
    if (IsBinaryCompareType(xConditionParams.m_iCompareType) && !xConditionParams.m_xRHS.ResolveToValue(*this, xRHSValue, Asura_Any_Type::s_xEmpty)) {
        SetInError(true);
        return false;
    }

    if (s_apfnCompareEvaluateFunc[xConditionParams.m_iCompareType] != NULL) {
        return (this->*s_apfnCompareEvaluateFunc[xConditionParams.m_iCompareType])(xLHSValue, xRHSValue);
    } else {
        SetInError(true);
        return false;
    }
}












// match: 0x01835CE0
bool Axon_Behaviour_BTC_Condition::EvalObjectIsSet(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &)
{
    Asura_GuidAndUserData xGuidAndType;
    if (xLHSValue.CopyTo<Asura_GuidAndUserData>(xGuidAndType)) {
        return xGuidAndType.m_uGuid != ASURA_GUID_UNREGISTERED;
    } else {
        SetInError(true);
        return false;
    }
}



// match: 0x01835DB0
bool Axon_Behaviour_BTC_Condition::EvalObjectIsUnset(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &)
{
    Asura_GuidAndUserData xGuidAndType;
    if (xLHSValue.CopyTo<Asura_GuidAndUserData>(xGuidAndType)) {
        return xGuidAndType.m_uGuid == ASURA_GUID_UNREGISTERED;
    } else {
        SetInError(true);
        return false;
    }
}



// match: 0x01835E80
bool Axon_Behaviour_BTC_Condition::EvalBoolIsTrue(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &)
{
    bool bVal;
    if (xLHSValue.CopyTo<bool>(bVal)) {
        return bVal;
    } else {
        SetInError(true);
        return false;
    }
}



// match: 0x01835F30
bool Axon_Behaviour_BTC_Condition::EvalBoolIsFalse(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &)
{
    bool bVal;
    if (xLHSValue.CopyTo<bool>(bVal)) {
        return !bVal;
    } else {
        SetInError(true);
        return false;
    }
}



// match: 0x01835FF0
bool Axon_Behaviour_BTC_Condition::EvalLessThan(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue)
{
    if (xLHSValue.GetType() == xRHSValue.GetType()) {
        switch (xLHSValue.GetType()) {
        case Asura_Any_Types::TYPE_INT:
            {
                int iLHS = 0;
                int iRHS = 0;
                xLHSValue.CopyTo<int>(iLHS);
                xRHSValue.CopyTo<int>(iRHS);
                return iLHS < iRHS;
            }
        case Asura_Any_Types::TYPE_FLOAT:
            {
                float fLHS = 0.0f;
                float fRHS = 0.0f;
                xLHSValue.CopyTo<float>(fLHS);
                xRHSValue.CopyTo<float>(fRHS);
                return fLHS < fRHS;
            }
        case Asura_Any_Types::TYPE_USHORT:
            {
                unsigned short usLHS = 0;
                unsigned short usRHS = 0;
                xLHSValue.CopyTo<unsigned short>(usLHS);
                xRHSValue.CopyTo<unsigned short>(usRHS);
                return usLHS < usRHS;
            }
        case Asura_Any_Types::TYPE_UCHAR:
            {
                unsigned char ucLHS = 0;
                unsigned char ucRHS = 0;
                xLHSValue.CopyTo<unsigned char>(ucLHS);
                xRHSValue.CopyTo<unsigned char>(ucRHS);
                return ucLHS < ucRHS;
            }
        default:
            SetInError(true);
            return false;
        }
    } else {
        SetInError(true);
        return false;
    }
}







// match: 0x01836300
bool Axon_Behaviour_BTC_Condition::EvalLessOrEqual(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue)
{
    if (xLHSValue.GetType() == xRHSValue.GetType()) {
        switch (xLHSValue.GetType()) {
        case Asura_Any_Types::TYPE_INT:
            {
                int iLHS = 0;
                int iRHS = 0;
                xLHSValue.CopyTo<int>(iLHS);
                xRHSValue.CopyTo<int>(iRHS);
                return iLHS <= iRHS;
            }
        case Asura_Any_Types::TYPE_FLOAT:
            {
                float fLHS = 0.0f;
                float fRHS = 0.0f;
                xLHSValue.CopyTo<float>(fLHS);
                xRHSValue.CopyTo<float>(fRHS);
                return fLHS <= fRHS;
            }
        case Asura_Any_Types::TYPE_USHORT:
            {
                unsigned short usLHS = 0;
                unsigned short usRHS = 0;
                xLHSValue.CopyTo<unsigned short>(usLHS);
                xRHSValue.CopyTo<unsigned short>(usRHS);
                return usLHS <= usRHS;
            }
        case Asura_Any_Types::TYPE_UCHAR:
            {
                unsigned char ucLHS = 0;
                unsigned char ucRHS = 0;
                xLHSValue.CopyTo<unsigned char>(ucLHS);
                xRHSValue.CopyTo<unsigned char>(ucRHS);
                return ucLHS <= ucRHS;
            }
        default:
            SetInError(true);
            return false;
        }
    } else {
        SetInError(true);
        return false;
    }
}







// match: 0x01836610
bool Axon_Behaviour_BTC_Condition::EvalEqualTo(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue)
{
    if (xLHSValue.GetType() == xRHSValue.GetType()) {
        switch (xLHSValue.GetType()) {
        case Asura_Any_Types::TYPE_INT:
            {
                int iLHS = 0;
                int iRHS = 0;
                xLHSValue.CopyTo<int>(iLHS);
                xRHSValue.CopyTo<int>(iRHS);
                return iLHS == iRHS;
            }
        case Asura_Any_Types::TYPE_FLOAT:
            {
                float fLHS = 0.0f;
                float fRHS = 0.0f;
                xLHSValue.CopyTo<float>(fLHS);
                xRHSValue.CopyTo<float>(fRHS);
                return Asura_Maths::Abs(fLHS - fRHS) < 0.0001f;
            }
        case Asura_Any_Types::TYPE_VECTOR_3:
            {
                Asura_Vector_3 xLHS(Asura_Maths::ZeroVector3);
                Asura_Vector_3 xRHS(Asura_Maths::ZeroVector3);
                xLHSValue.CopyTo<Asura_Vector_3>(xLHS);
                xRHSValue.CopyTo<Asura_Vector_3>(xRHS);
                return xLHS.ApproximatelyEquals(xRHS, 0.000001f);
            }
        case Asura_Any_Types::TYPE_USHORT:
            {
                unsigned short usLHS = 0;
                unsigned short usRHS = 0;
                xLHSValue.CopyTo<unsigned short>(usLHS);
                xRHSValue.CopyTo<unsigned short>(usRHS);
                return usLHS == usRHS;
            }
        case Asura_Any_Types::TYPE_UCHAR:
            {
                unsigned char ucLHS = 0;
                unsigned char ucRHS = 0;
                xLHSValue.CopyTo<unsigned char>(ucLHS);
                xRHSValue.CopyTo<unsigned char>(ucRHS);
                return ucLHS == ucRHS;
            }
        case Asura_Any_Types::TYPE_GUID_AND_TYPE:
            {
                Asura_GuidAndUserData xLHS;
                Asura_GuidAndUserData xRHS;
                xLHSValue.CopyTo<Asura_GuidAndUserData>(xLHS);
                xRHSValue.CopyTo<Asura_GuidAndUserData>(xRHS);
                return xLHS == xRHS;
            }
        case Asura_Any_Types::TYPE_GUID_WRAPPER:
            {
                Asura_Guid_Wrapper xLHS(ASURA_GUID_UNREGISTERED);
                Asura_Guid_Wrapper xRHS(ASURA_GUID_UNREGISTERED);
                xLHSValue.CopyTo<Asura_Guid_Wrapper>(xLHS);
                xRHSValue.CopyTo<Asura_Guid_Wrapper>(xRHS);
                return xLHS.m_uGuid == xRHS.m_uGuid;
            }
        case Asura_Any_Types::TYPE_ENUM_WRAPPER:
            {
                Asura_Enum_Wrapper xLHS;
                Asura_Enum_Wrapper xRHS;
                xLHSValue.CopyTo<Asura_Enum_Wrapper>(xLHS);
                xRHSValue.CopyTo<Asura_Enum_Wrapper>(xRHS);
                return xLHS == xRHS;
            }
        default:
            SetInError(true);
            return false;
        }
    } else {
        SetInError(true);
        return false;
    }
}







// match: 0x01836C10
bool Axon_Behaviour_BTC_Condition::EvalGreaterOrEqual(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue)
{
    if (xLHSValue.GetType() == xRHSValue.GetType()) {
        switch (xLHSValue.GetType()) {
        case Asura_Any_Types::TYPE_INT:
            {
                int iLHS = 0;
                int iRHS = 0;
                xLHSValue.CopyTo<int>(iLHS);
                xRHSValue.CopyTo<int>(iRHS);
                return iLHS >= iRHS;
            }
        case Asura_Any_Types::TYPE_FLOAT:
            {
                float fLHS = 0.0f;
                float fRHS = 0.0f;
                xLHSValue.CopyTo<float>(fLHS);
                xRHSValue.CopyTo<float>(fRHS);
                return fLHS >= fRHS;
            }
        case Asura_Any_Types::TYPE_USHORT:
            {
                unsigned short usLHS = 0;
                unsigned short usRHS = 0;
                xLHSValue.CopyTo<unsigned short>(usLHS);
                xRHSValue.CopyTo<unsigned short>(usRHS);
                return usLHS >= usRHS;
            }
        case Asura_Any_Types::TYPE_UCHAR:
            {
                unsigned char ucLHS = 0;
                unsigned char ucRHS = 0;
                xLHSValue.CopyTo<unsigned char>(ucLHS);
                xRHSValue.CopyTo<unsigned char>(ucRHS);
                return ucLHS >= ucRHS;
            }
        default:
            SetInError(true);
            return false;
        }
    } else {
        SetInError(true);
        return false;
    }
}







// match: 0x01836F20
bool Axon_Behaviour_BTC_Condition::EvalGreaterThan(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue)
{
    if (xLHSValue.GetType() == xRHSValue.GetType()) {
        switch (xLHSValue.GetType()) {
        case Asura_Any_Types::TYPE_INT:
            {
                int iLHS = 0;
                int iRHS = 0;
                xLHSValue.CopyTo<int>(iLHS);
                xRHSValue.CopyTo<int>(iRHS);
                return iLHS > iRHS;
            }
        case Asura_Any_Types::TYPE_FLOAT:
            {
                float fLHS = 0.0f;
                float fRHS = 0.0f;
                xLHSValue.CopyTo<float>(fLHS);
                xRHSValue.CopyTo<float>(fRHS);
                return fLHS > fRHS;
            }
        case Asura_Any_Types::TYPE_USHORT:
            {
                unsigned short usLHS = 0;
                unsigned short usRHS = 0;
                xLHSValue.CopyTo<unsigned short>(usLHS);
                xRHSValue.CopyTo<unsigned short>(usRHS);
                return usLHS > usRHS;
            }
        case Asura_Any_Types::TYPE_UCHAR:
            {
                unsigned char ucLHS = 0;
                unsigned char ucRHS = 0;
                xLHSValue.CopyTo<unsigned char>(ucLHS);
                xRHSValue.CopyTo<unsigned char>(ucRHS);
                return ucLHS > ucRHS;
            }
        default:
            SetInError(true);
            return false;
        }
    } else {
        SetInError(true);
        return false;
    }
}







// match: 0x01837230
bool Axon_Behaviour_BTC_Condition::EvalNotEqualTo(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue)
{
    if (xLHSValue.GetType() == xRHSValue.GetType()) {
        switch (xLHSValue.GetType()) {
        case Asura_Any_Types::TYPE_INT:
            {
                int iLHS = 0;
                int iRHS = 0;
                xLHSValue.CopyTo<int>(iLHS);
                xRHSValue.CopyTo<int>(iRHS);
                return iLHS != iRHS;
            }
        case Asura_Any_Types::TYPE_FLOAT:
            {
                float fLHS = 0.0f;
                float fRHS = 0.0f;
                xLHSValue.CopyTo<float>(fLHS);
                xRHSValue.CopyTo<float>(fRHS);
                return Asura_Maths::Abs(fLHS - fRHS) >= 0.0001f;
            }
        case Asura_Any_Types::TYPE_VECTOR_3:
            {
                Asura_Vector_3 xLHS(Asura_Maths::ZeroVector3);
                Asura_Vector_3 xRHS(Asura_Maths::ZeroVector3);
                xLHSValue.CopyTo<Asura_Vector_3>(xLHS);
                xRHSValue.CopyTo<Asura_Vector_3>(xRHS);
                return !xLHS.ApproximatelyEquals(xRHS, 0.000001f);
            }
        case Asura_Any_Types::TYPE_USHORT:
            {
                unsigned short usLHS = 0;
                unsigned short usRHS = 0;
                xLHSValue.CopyTo<unsigned short>(usLHS);
                xRHSValue.CopyTo<unsigned short>(usRHS);
                return usLHS != usRHS;
            }
        case Asura_Any_Types::TYPE_UCHAR:
            {
                unsigned char ucLHS = 0;
                unsigned char ucRHS = 0;
                xLHSValue.CopyTo<unsigned char>(ucLHS);
                xRHSValue.CopyTo<unsigned char>(ucRHS);
                return ucLHS != ucRHS;
            }
        case Asura_Any_Types::TYPE_GUID_AND_TYPE:
            {
                Asura_GuidAndUserData xLHS;
                Asura_GuidAndUserData xRHS;
                xLHSValue.CopyTo<Asura_GuidAndUserData>(xLHS);
                xRHSValue.CopyTo<Asura_GuidAndUserData>(xRHS);
                return xLHS != xRHS;
            }
        case Asura_Any_Types::TYPE_GUID_WRAPPER:
            {
                Asura_Guid_Wrapper xLHS(ASURA_GUID_UNREGISTERED);
                Asura_Guid_Wrapper xRHS(ASURA_GUID_UNREGISTERED);
                xLHSValue.CopyTo<Asura_Guid_Wrapper>(xLHS);
                xRHSValue.CopyTo<Asura_Guid_Wrapper>(xRHS);
                return xLHS.m_uGuid != xRHS.m_uGuid;
            }
        case Asura_Any_Types::TYPE_ENUM_WRAPPER:
            {
                Asura_Enum_Wrapper xLHS;
                Asura_Enum_Wrapper xRHS;
                xLHSValue.CopyTo<Asura_Enum_Wrapper>(xLHS);
                xRHSValue.CopyTo<Asura_Enum_Wrapper>(xRHS);
                return xLHS != xRHS;
            }
        default:
            SetInError(true);
            return false;
        }
    } else {
        SetInError(true);
        return false;
    }
}













// match: 0x01837840
Axon_Behaviour_BTC_ExprCondition::Axon_Behaviour_BTC_ExprCondition(Axon_Brain &xBrain)
    : Axon_Behaviour_BTC_Base(920u, xBrain)
{
}
// match: 0x01837970
bool Axon_Behaviour_BTC_ExprCondition::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 920u) ? true : Axon_Behaviour_BTC_Base::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018379F0
// stop: CRC: if (uVersion == 2u) {} else {...} gives bytes, lines and CRC exact, but it is an empty branch with no dropped call: not applied
void Axon_Behaviour_BTC_ExprCondition::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_Condition::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    Axon_Behaviour_BTC_Base::ReadFromChunkStream(xStream);

    if (uVersion == 2u) {


        return;
    }
    Asura_Any_Expression xExpression;
    xExpression.ReadFromChunkStream(xStream);

}
// match: 0x01837B70
void Axon_Behaviour_BTC_ExprCondition::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Axon_Behaviour_BTC_Base::WriteToChunkStream(xStream);
}




























// match: 0x01837BE0
void Axon_Behaviour_BTC_ExprCondition::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(920u)) {
        return;
    }

    const Axon_BehaviourParams_BTC_ExprCondition &xECParams = static_cast<const Axon_BehaviourParams_BTC_ExprCondition &>(xParams);
    static const unsigned int uEXPR_STRING_MAX_LENGTH = 64;
    char szExpressionString[uEXPR_STRING_MAX_LENGTH];
    Asura_Any_Expression::Context xContext(GetBrain().GetOwnerGuid(), *this);
    xECParams.m_xExpression.GetExpressionString(szExpressionString, uEXPR_STRING_MAX_LENGTH, xContext);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s: %s", GetConditionString(), GetName(), szExpressionString);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}







// match: 0x01837E00
bool Axon_Behaviour_BTC_ExprCondition::CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(920u)) {
        return false;
    }

    const Axon_BehaviourParams_BTC_ExprCondition &xECParams = static_cast<const Axon_BehaviourParams_BTC_ExprCondition &>(xParams);
    Asura_Any_Type xResult;
    Asura_Any_Expression::Context xContext(GetBrain().GetOwnerGuid(), *this);
    const bool bOk = xECParams.m_xExpression.Evaluate(xResult, xContext);
    if (bOk && xResult.GetType() == Asura_Any_Types::TYPE_BOOLEAN) {
        return *xResult.ToPtr<bool>();
    } else {
        SetInError(true);
        return false;
    }
}
