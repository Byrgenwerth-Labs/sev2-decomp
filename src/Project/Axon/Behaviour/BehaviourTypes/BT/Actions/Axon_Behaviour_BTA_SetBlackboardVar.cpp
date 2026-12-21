#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_SetBlackboardVar.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_SetBlackboardVar.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Rendering/Asura_Font_System.h"

































// match: 0x01820560
// Axon_Behaviour_BTA_SetVariable::Axon_Behaviour_BTA_SetVariable
Axon_Behaviour_BTA_SetVariable::Axon_Behaviour_BTA_SetVariable(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(110u, xBrain)
{
}
// match: 0x01820690
bool Axon_Behaviour_BTA_SetVariable::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 110u) ? true : Axon_Behaviour_BTA_Base::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01820710
// stop: relocation CRC only (bytes, lines and referents exact; $LN base +1: $LN15..$LN24 -> $LN16..$LN25, compiler-internal label numbering)
void Axon_Behaviour_BTA_SetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_SetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 4u) return;



    if (uVersion == 3u) {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 2u) {

        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef;
        xStream >> xBBVarRef;

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 1u) {

        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef;
        xStream >> xBBVarRef;

        Asura_Any_Type xAnyType;
        xAnyType.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 0u) {

        Asura_Blackboard_Var_Ref xBBVarRef;
        xStream >> xBBVarRef;
        xStream >> xBBVarRef;

        Asura_Any_Type xAnyType;
        xAnyType.OldReadFromChunkStream(xStream);
    }
}
// match: 0x01820AA0
void Axon_Behaviour_BTA_SetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01820B10
bool Axon_Behaviour_BTA_SetVariable::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    SetFinished(true);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(110u)) {

        return false;
    }


    const Axon_BehaviourParams_BTA_SetVariable &xSVParams = static_cast<const Axon_BehaviourParams_BTA_SetVariable &>(xParams);

    Asura_Any_Type xRHSValue;
    if (!xSVParams.m_xRHS.ResolveToValue(*this, xRHSValue, Asura_Any_Type::s_xEmpty)) {






        SetInError(true);
        return false;
    }
    // RULE-EXCEPTION: R17, empty if-branch matches target's je+2/jmp
    if (xSVParams.m_xLHS.SetValue(*this, xRHSValue, Asura_Any_Type::s_xEmpty)) {

















    } else {

















        SetInError(true);
        return false;
    }

    return true;
}

// match: 0x01820CE0
void Axon_Behaviour_BTA_SetVariable::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(110u)) {

        return;
    }


    const Axon_BehaviourParams_BTA_SetVariable &xSVParams = static_cast<const Axon_BehaviourParams_BTA_SetVariable &>(xParams);

    Asura_Any_Type xFinalValue;
    if (!xSVParams.m_xRHS.ResolveToValue(*this, xFinalValue, Asura_Any_Type::s_xEmpty)) {



        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s - ERROR - can't resolve RHS to a value", xSVParams.GetName());
        xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;

    } else {














        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", xSVParams.GetName());
        xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;
    }

}










































// match: 0x01820F10
// Axon_Behaviour_BTA_ExprSetVariable::Axon_Behaviour_BTA_ExprSetVariable
Axon_Behaviour_BTA_ExprSetVariable::Axon_Behaviour_BTA_ExprSetVariable(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(121u, xBrain)
{
}
// match: 0x01821040
bool Axon_Behaviour_BTA_ExprSetVariable::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 121u) ? true : Axon_Behaviour_BTA_Base::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018210C0
// stop: relocation CRC only (bytes, lines and referents exact; $LN base +1: $LN9..$LN12 -> $LN10..$LN13, compiler-internal label numbering)
void Axon_Behaviour_BTA_ExprSetVariable::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_ExprSetVariable::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1u) return;



    if (uVersion == 0u) {

        Asura_Any_Expression xExpression;
        xExpression.ReadFromChunkStream(xStream);
    }
}
// match: 0x01821240
void Axon_Behaviour_BTA_ExprSetVariable::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x018212B0
// stop: relocation CRC only (bytes, lines and referents exact; $LN base +1: $LN5..$LN8 -> $LN6..$LN9, compiler-internal label numbering)
bool Axon_Behaviour_BTA_ExprSetVariable::Activate() {
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    SetFinished(true);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(121u)) {

        return false;
    }


    const Axon_BehaviourParams_BTA_ExprSetVariable &xESVParams = static_cast<const Axon_BehaviourParams_BTA_ExprSetVariable &>(xParams);

    Asura_Any_Type xDummyResult;
    Asura_Any_Expression::Context xContext(GetBrain().GetOwnerGuid(), *this);
    const bool bOk = xESVParams.m_xExpression.Evaluate(xDummyResult, xContext);







    SetInError(!bOk);

    return !IsInError();
}

// match: 0x018214F0
void Axon_Behaviour_BTA_ExprSetVariable::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(121u)) {

        return;
    }


    const Axon_BehaviourParams_BTA_ExprSetVariable &xESVParams = static_cast<const Axon_BehaviourParams_BTA_ExprSetVariable &>(xParams);
    static const unsigned int uEXPR_STRING_MAX_LENGTH = 64;
    char szExpressionString[uEXPR_STRING_MAX_LENGTH];

    Asura_Any_Expression::Context xContext(GetBrain().GetOwnerGuid(), *this);
    xESVParams.m_xExpression.GetExpressionString(szExpressionString, uEXPR_STRING_MAX_LENGTH, xContext);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s: %s", GetParams().GetName(), szExpressionString);
    xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;
}
