#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_RangeCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_RangeCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/Axon_Brain.h"
// data: 0x01A3B18C
const char *Axon_Behaviour_BTC_RangeCheck::s_aszRangeCheckModeStrings[3] = {
    "Lower Than",
    "Between",
    "Higher Than"
};
// data: 0x01A3B198
const char *Axon_Behaviour_BTC_RangeCheck::s_aszRangeCheckShapeStrings[2] = {
    "Sphere",
    "Cylinder"
};





























// match: 0x0183F100
// Axon_Behaviour_BTC_RangeCheck::Axon_Behaviour_BTC_RangeCheck
Axon_Behaviour_BTC_RangeCheck::Axon_Behaviour_BTC_RangeCheck(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK, xBrain)
{
}
// match: 0x0183F230
bool Axon_Behaviour_BTC_RangeCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0183F2B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_Behaviour_BTC_RangeCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_RangeCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 3) { return; }
    else { // RULE-EXCEPTION: R17, an else without code (no line entries L74..L75); its $LN labels make the relocation CRC ($LN base +1 without it)
    }
    if (uVersion == 2) {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        int iMode;
        xStream >> iMode;
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 1) {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        int iMode;
        xStream >> iMode;
        float fLimit;
        float fHighLimit;
        xStream >> fLimit;
        xMetaValue.ForceValue(Asura_Any_Type(fLimit));
        xMetaValue.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);


        xStream >> fHighLimit;
        xMetaValue.ForceValue(Asura_Any_Type(fHighLimit));
        xMetaValue.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);

        xMetaValue.ReadFromChunkStream(xStream);
    }
    else if (uVersion == 0) {
        unsigned int uCheckObjectGuid;
        int iMode;

        xStream >> uCheckObjectGuid;


        xStream >> iMode;

        Axon_MetaValue xMetaValue;
        float fLimit;
        xStream >> fLimit;
        xMetaValue.ForceValue(Asura_Any_Type(fLimit));
        xMetaValue.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);

        float fHighLimit;
        xStream >> fHighLimit;
        xMetaValue.ForceValue(Asura_Any_Type(fHighLimit));
        xMetaValue.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
    }
}
// match: 0x0183F770
void Axon_Behaviour_BTC_RangeCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x0183F7E0
void Axon_Behaviour_BTC_RangeCheck::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_RANGE_CHECK)) {

        return;
    }


    const Axon_BehaviourParams_BTC_RangeCheck &xRCParams = static_cast<const Axon_BehaviourParams_BTC_RangeCheck &>(xParams);


    Asura_Any_Type xAnyType;
    Asura_Vector_3 xPosition1;
    if (!xRCParams.m_xPositionOne.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xPosition1)) {



        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        return;
    }

    Asura_Vector_3 xPosition2;
    if (!xRCParams.m_xPositionTwo.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xPosition2)) {



        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        return;
    }

    float fLowLimitOne = 0.0f;
    float fLowLimitTwo = 0.0f;
    if (!xRCParams.m_xLowLimitOne.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(fLowLimitOne)) {



        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        return;
    }

    if (xRCParams.m_iRangeCheckShape == RCS_CYLINDER) {

        if (!xRCParams.m_xLowLimitTwo.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(fLowLimitTwo)) {



            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
            return;
        }
    }

    float fHighLimitOne = 0.0f;
    float fHighLimitTwo = 0.0f;
    if (xRCParams.m_iRangeCheckMode == RCM_BETWEEN) {

        if (!xRCParams.m_xHighLimitOne.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(fHighLimitOne)) {



            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
            return;
        }

        if (xRCParams.m_iRangeCheckShape == RCS_CYLINDER) {

            if (!xRCParams.m_xHighLimitTwo.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(fHighLimitTwo)) {



                Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
                xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
                return;
            }
        }
    }

    if (xRCParams.m_iRangeCheckShape == RCS_SPHERE) {

        Asura_Vector_3 xDisplacement = xPosition1 - xPosition2;
        const float fRange = xDisplacement.Magnitude();

        if (xRCParams.m_iRangeCheckMode == RCM_LOWER_THAN) {



            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s. Range %.1f < %.1f", GetConditionString(), GetName(), fRange, fLowLimitOne);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
        else if (xRCParams.m_iRangeCheckMode == RCM_HIGHER_THAN) {



            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s. Range %.1f > %.1f", GetConditionString(), GetName(), fRange, fLowLimitOne);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
        else if (xRCParams.m_iRangeCheckMode == RCM_BETWEEN) {



            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s. Range %.1f ( %.1f <-> %.1f )", GetConditionString(), GetName(), fRange, fLowLimitOne, fHighLimitOne);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
        else {



            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
    }
    else {

        Asura_Vector_3 xDisplacement = xPosition1 - xPosition2;
        const float fXZRange = Asura_Maths::Sqrt(xDisplacement.x * xDisplacement.x + xDisplacement.z * xDisplacement.z);
        const float fYRange = Asura_Maths::Sqrt(xDisplacement.y * xDisplacement.y);

        if (xRCParams.m_iRangeCheckMode == RCM_LOWER_THAN) {




            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s. Range {%.1f,%.1f} < {%.1f,%.1f}", GetConditionString(), GetName(), fXZRange, fYRange, fLowLimitOne, fLowLimitTwo);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
        else if (xRCParams.m_iRangeCheckMode == RCM_HIGHER_THAN) {




            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s. Range {%.1f,%.1f} < {%.1f,%.1f}", GetConditionString(), GetName(), fXZRange, fYRange, fLowLimitOne, fLowLimitTwo);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
        else if (xRCParams.m_iRangeCheckMode == RCM_BETWEEN) {




            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s. Range {%.1f,%.1f} ( {%.1f,%.1f} <-> {%.1f,%.1f} )", GetConditionString(), GetName(), fXZRange, fYRange, fLowLimitOne, fLowLimitTwo, fHighLimitOne, fHighLimitTwo);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
        else {




            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s - ERROR", GetConditionString(), GetName());
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
    }
}


































































































































































































// match: 0x01840860
// Axon_Behaviour_BTC_RangeCheck::CheckCondition
bool Axon_Behaviour_BTC_RangeCheck::CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_RANGE_CHECK)) {


        return false;
    }


    const Axon_BehaviourParams_BTC_RangeCheck &xRCParams = static_cast<const Axon_BehaviourParams_BTC_RangeCheck &>(xParams);

    Asura_Any_Type xAnyType;
    Asura_Vector_3 xPosition1;
    if (!xRCParams.m_xPositionOne.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xPosition1)) {


        return false;
    }

    Asura_Vector_3 xPosition2;
    if (!xRCParams.m_xPositionTwo.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xPosition2)) {


        return false;
    }

    float fLowLimitOneSq = 0.0f;
    float fLowLimitTwoSq = 0.0f;
    if (xRCParams.m_xLowLimitOne.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fLowLimitOneSq)) {

        fLowLimitOneSq = fLowLimitOneSq * fLowLimitOneSq;
    }
    else {


        return false;
    }

    if (xRCParams.m_iRangeCheckShape == RCS_CYLINDER) {

        if (xRCParams.m_xLowLimitTwo.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fLowLimitTwoSq)) {

            fLowLimitTwoSq = fLowLimitTwoSq * fLowLimitTwoSq;
        }
        else {


            return false;
        }
    }

    float fHighLimitOneSq = 0.0f;
    float fHighLimitTwoSq = 0.0f;
    if (xRCParams.m_iRangeCheckMode == RCM_BETWEEN) {

        if (xRCParams.m_xHighLimitOne.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fHighLimitOneSq)) {

            fHighLimitOneSq = fHighLimitOneSq * fHighLimitOneSq;
        }
        else {


            return false;
        }

        if (xRCParams.m_iRangeCheckShape == RCS_CYLINDER) {

            if (xRCParams.m_xHighLimitTwo.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fHighLimitTwoSq)) {

                fHighLimitTwoSq = fHighLimitTwoSq * fHighLimitTwoSq;
            }
            else {


                return false;
            }
        }
    }

    if (xRCParams.m_iRangeCheckShape == RCS_SPHERE) {

        Asura_Vector_3 xDisplacement = xPosition1 - xPosition2;
        const float fRangeSq = xDisplacement.MagnitudeSquared();
        switch (xRCParams.m_iRangeCheckMode) {
        case RCM_LOWER_THAN:
            return fLowLimitOneSq > fRangeSq;
        case RCM_BETWEEN: return fRangeSq >= fLowLimitOneSq && fHighLimitOneSq >= fRangeSq;
        case RCM_HIGHER_THAN: return fRangeSq > fLowLimitOneSq;
        default:


            return false;
        }

    } else {

        Asura_Vector_3 xDisplacement = xPosition1 - xPosition2;
        const float fXZRangeSq = xDisplacement.x * xDisplacement.x + xDisplacement.z * xDisplacement.z;
        const float fYRangeSq = xDisplacement.y * xDisplacement.y;

        switch (xRCParams.m_iRangeCheckMode) {
        case RCM_LOWER_THAN:
            return fLowLimitOneSq > fXZRangeSq && fLowLimitTwoSq > fYRangeSq;


        case RCM_BETWEEN:
            return (fXZRangeSq >= fLowLimitOneSq || fYRangeSq >= fLowLimitTwoSq) && fHighLimitOneSq >= fXZRangeSq && fHighLimitTwoSq >= fYRangeSq;
        case RCM_HIGHER_THAN:
            return fXZRangeSq > fLowLimitOneSq || fYRangeSq > fLowLimitTwoSq;


        default:
            return false;
        }
    }
}
