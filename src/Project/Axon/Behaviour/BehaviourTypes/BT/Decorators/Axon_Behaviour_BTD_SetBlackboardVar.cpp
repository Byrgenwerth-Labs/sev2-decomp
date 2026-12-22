#include "Axon_Behaviour_BTD_SetBlackboardVar.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_SetBlackboardVar.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Axon_Brain.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Rendering/Asura_Font_System.h"




























// match: 0x01848830
Axon_Behaviour_BTD_SetVariable::Axon_Behaviour_BTD_SetVariable(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_SET_VARIABLE, xBrain)
{
}
// match: 0x01848960
void Axon_Behaviour_BTD_SetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_SetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) { return; }
    else { // RULE-EXCEPTION: R17, an else without code (no line entries L59..L60); its $LN labels make the relocation CRC ($LN base +1 without it)
    }
    if (uVersion == 0) {

        unsigned int uNumEvents;
        xStream >> uNumEvents;

        for (unsigned int u = 0; u < uNumEvents; ++u) {

            Asura_Blackboard_Var_Ref xBBVarRef;
            xStream >> xBBVarRef.m_uBlackboardTemplateHashID;
            xStream >> xBBVarRef.m_uBlackboardVarHashID;

            Axon_MetaValue xMetaValue;
            xMetaValue.ReadFromChunkStream(xStream);
        }
    }
}
// match: 0x01848B70
void Axon_Behaviour_BTD_SetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01848BE0
bool Axon_Behaviour_BTD_SetVariable::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_SET_VARIABLE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01848C60
bool Axon_Behaviour_BTD_SetVariable::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (!SetBBVarForEvent(PARAMS_TYPE::EVENT_ONENTRY)) {

        SetInError(true);
        return false;
    }

    if (!GetChild()) {

        SetFinished(true);
        return true;
    }
    else if (!GetChild()->Activate()) {

        SetFinished(true);
        SetInError(true);
        return false;
    }
    else if (GetChild()->IsFinished()) {

        if (GetChild()->IsInError()) {

            if (!SetBBVarForEvent(PARAMS_TYPE::EVENT_ONFAILURE)) {

                SetInError(true);
                return false;
            }

            SetInError(true);

        } else {

            if (!SetBBVarForEvent(PARAMS_TYPE::EVENT_ONSUCCESS)) {

                SetInError(true);
                return false;
            }
        }

        SetFinished(true);
    }

    return true;
}
// match: 0x01848E20
void Axon_Behaviour_BTD_SetVariable::Deactivate()
{
    if (!SetBBVarForEvent(PARAMS_TYPE::EVENT_ONEXIT)) {

        SetInError(true);
    }

    Axon_Behaviour::Deactivate();
}

// match: 0x01848E90
void Axon_Behaviour_BTD_SetVariable::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_SET_VARIABLE)) {

        return;
    }

    const Axon_BehaviourParams_BTD_SetVariable &xSVParams = static_cast<const Axon_BehaviourParams_BTD_SetVariable &>(xParams);

    Asura_String xDebugString("D: ");
    xDebugString += xSVParams.GetName();
    xDebugString += ": (";
    for (unsigned int u = 0; u < PARAMS_TYPE::EVENT_NUMEVENTS; ++u) {

        Asura_Any_Type xValue;

        if (xSVParams.m_axEventParams[u].m_xLHS.ResolveToValue(*this, xValue, Asura_Any_Type::s_xEmpty)) {

            xDebugString += " ";
            xDebugString += PARAMS_TYPE::s_aszEventStrings[u];
            xDebugString += ",";
        }
    }
    xDebugString += " )";



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, xDebugString.GetString());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}











































// match: 0x01849100
void Axon_Behaviour_BTD_SetVariable::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (IsFinished()) {

        return;
    }

    if (!GetChild()) {

        SetInError(true);
        SetFinished(true);
        return;
    }

    if (GetChild()->IsFinished()) {

        if (GetChild()->IsInError()) {

            SetBBVarForEvent(PARAMS_TYPE::EVENT_ONFAILURE);
            SetInError(true);

        } else {

            if (!SetBBVarForEvent(PARAMS_TYPE::EVENT_ONSUCCESS)) {

                SetInError(true);
            }
        }

        SetFinished(true);
    }
}
// match: 0x01849220
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTD_SetVariable::SetBBVarForEvent(const unsigned int uEvent) {
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_SET_VARIABLE)) {

        return false;
    }

    const Axon_BehaviourParams_BTD_SetVariable &xSVParams = static_cast<const Axon_BehaviourParams_BTD_SetVariable &>(xParams);

    Asura_Any_Type xLHSValue;
    if (!xSVParams.m_axEventParams[uEvent].m_xLHS.ResolveToValue(*this, xLHSValue, Asura_Any_Type::s_xEmpty)) {


        return true;
    }

    Asura_Any_Type xRHSValue;
    if (!xSVParams.m_axEventParams[uEvent].m_xRHS.ResolveToValue(*this, xRHSValue, Asura_Any_Type::s_xEmpty)) {







        return false;
    }

    if (xSVParams.m_axEventParams[uEvent].m_xLHS.SetValue(*this, xRHSValue, Asura_Any_Type::s_xEmpty)) {




















        return true;

    } else {




















        return false;
    }
}






// match: 0x01849470
Axon_Behaviour_BTD_ExprSetVariable::Axon_Behaviour_BTD_ExprSetVariable(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_EXPR_SET_VARIABLE, xBrain)
{
}
// match: 0x018495A0
void Axon_Behaviour_BTD_ExprSetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_ExprSetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) { return; }
    else { // RULE-EXCEPTION: R17, an else without code (no line entries L366..L368); its $LN labels make the relocation CRC ($LN base +1 without it)

    }
    if (uVersion == 0) {

        unsigned int uNumEvents;
        xStream >> uNumEvents;

        for (unsigned int u = 0; u < uNumEvents; ++u) {

            bool bInUse;
            xStream >> bInUse;
            Asura_Any_Expression xExpression;
            xExpression.ReadFromChunkStream(xStream);
        }
    }
}
// match: 0x01849790
void Axon_Behaviour_BTD_ExprSetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01849800
bool Axon_Behaviour_BTD_ExprSetVariable::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_EXPR_SET_VARIABLE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01849880
bool Axon_Behaviour_BTD_ExprSetVariable::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (!EvaluateExpressionForEvent(PARAMS_TYPE::EVENT_ONENTRY)) {

        SetInError(true);
        return false;
    }

    if (!GetChild()) {

        SetFinished(true);
        return true;
    }
    else if (!GetChild()->Activate()) {

        SetFinished(true);
        SetInError(true);
        return false;
    }
    else if (GetChild()->IsFinished()) {

        if (GetChild()->IsInError()) {

            if (!EvaluateExpressionForEvent(PARAMS_TYPE::EVENT_ONFAILURE)) {

                SetInError(true);
                return false;
            }

            SetInError(true);

        } else {

            if (!EvaluateExpressionForEvent(PARAMS_TYPE::EVENT_ONSUCCESS)) {

                SetInError(true);
                return false;
            }
        }

        SetFinished(true);
    }

    return true;
}
// match: 0x01849A40
void Axon_Behaviour_BTD_ExprSetVariable::Deactivate()
{
    if (!EvaluateExpressionForEvent(PARAMS_TYPE::EVENT_ONEXIT)) {

        SetInError(true);
    }

    Axon_Behaviour::Deactivate();
}

// match: 0x01849AB0
void Axon_Behaviour_BTD_ExprSetVariable::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_EXPR_SET_VARIABLE)) {

        return;
    }


    const Axon_BehaviourParams_BTD_ExprSetVariable &xESVParams = static_cast<const Axon_BehaviourParams_BTD_ExprSetVariable &>(xParams);

    Asura_Any_Expression::Context xContext(GetBrain().GetOwnerGuid(), *this);
    Asura_String xDebugString("D: ");
    xDebugString += GetParams().GetName();
    xDebugString += ": (";
    for (unsigned int u = 0; u < PARAMS_TYPE::EVENT_NUMEVENTS; ++u) {

        if (xESVParams.m_axEventParams[u].m_bInUse) {

            static const unsigned int uEXPR_STRING_MAX_LENGTH = 64;
            char szExpressionString[uEXPR_STRING_MAX_LENGTH];
            xESVParams.m_axEventParams[u].m_xExpression.GetExpressionString(szExpressionString, uEXPR_STRING_MAX_LENGTH, xContext);

            xDebugString += " ";
            xDebugString += szExpressionString;
            xDebugString += ",";
        }
    }
    xDebugString += " )";



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, xDebugString.GetString());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}





































// match: 0x01849D90
void Axon_Behaviour_BTD_ExprSetVariable::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (IsFinished()) {

        return;
    }

    if (!GetChild()) {

        SetInError(true);
        SetFinished(true);
        return;
    }

    if (GetChild()->IsFinished()) {

        if (GetChild()->IsInError()) {

            EvaluateExpressionForEvent(PARAMS_TYPE::EVENT_ONFAILURE);
            SetInError(true);

        } else {

            if (!EvaluateExpressionForEvent(PARAMS_TYPE::EVENT_ONSUCCESS)) {

                SetInError(true);
            }
        }

        SetFinished(true);
    }
}
// match: 0x01849EB0
bool Axon_Behaviour_BTD_ExprSetVariable::EvaluateExpressionForEvent(const unsigned int uEvent)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_EXPR_SET_VARIABLE)) {

        return false;
    } else { // RULE-EXCEPTION: R17, an else without code (no line entries L574..L576); its $LN labels make the relocation CRC ($LN base +1 without it)

    }
    const Axon_BehaviourParams_BTD_ExprSetVariable &xESVParams = static_cast<const Axon_BehaviourParams_BTD_ExprSetVariable &>(xParams);

    if (xESVParams.m_axEventParams[uEvent].m_bInUse) {

        Asura_Any_Type xDummyResult;
        Asura_Any_Expression::Context xContext(GetBrain().GetOwnerGuid(), *this);
        const bool bOk = xESVParams.m_axEventParams[uEvent].m_xExpression.Evaluate(xDummyResult, xContext);







        return bOk;

    } else {

        return true;
    }
}
