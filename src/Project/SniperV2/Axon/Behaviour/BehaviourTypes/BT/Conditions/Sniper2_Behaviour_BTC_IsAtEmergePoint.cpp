#include "Sniper2_Behaviour_BTC_IsAtEmergePoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_IsAtEmergePoint.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"
#include "Rendering/Asura_Font_System.h"

































// match: 0x014A6180
Sniper2_Behaviour_BTC_IsAtEmergePoint::Sniper2_Behaviour_BTC_IsAtEmergePoint(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTC_IS_AT_EMERGE_POINT, xBrain)
{
}
// match: 0x014A6300
bool Sniper2_Behaviour_BTC_IsAtEmergePoint::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTC_IS_AT_EMERGE_POINT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A6380
void Sniper2_Behaviour_BTC_IsAtEmergePoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION))
    {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTC_IsAtEmergePoint::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014A64C0
void Sniper2_Behaviour_BTC_IsAtEmergePoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014A6530
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Behaviour_BTC_IsAtEmergePoint::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext) {
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTC_IS_AT_EMERGE_POINT))
    {
        return false;
    }

    const Sniper2_BehaviourParams_BTC_IsAtEmergePoint &xIAEPParams = static_cast<const Sniper2_BehaviourParams_BTC_IsAtEmergePoint &>(xParams);

    Asura_Any_Type xAny;
    Asura_GuidAndUserData xCoverpoint;
    Asura_Vector_3 xPositionToTest;
    if (!(xIAEPParams.m_xCoverpoint.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) && xAny.CopyTo(xCoverpoint)))
    {
        return false;
    }

    if (!(xIAEPParams.m_xPositionToTest.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) && xAny.CopyTo(xPositionToTest)))
    {
        return false;
    }

    float fRangeForTest;
    if (!(xIAEPParams.m_xRangeToTest.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) && xAny.CopyTo(fRangeForTest)))
    {
        return false;
    }

    Asura_ServerNode_Coverpoint *pxCoverpoint = Asura_ServerNode_Coverpoint::FindEntity(xCoverpoint.m_uGuid);
    if (pxCoverpoint == NULL)
    {
        return false;
    }

    unsigned int uNearestEmergePoint = 0xFFFFFFFF;
    float fBestRangeSq = fRangeForTest * fRangeForTest;
    for (unsigned int u = 0; u < pxCoverpoint->GetEmergePointCount(); ++u)
    {
        Asura_Vector_3 xEmergePointPos(pxCoverpoint->GetEmergePointPosition(u));
        float fRangeSq = (xEmergePointPos - xPositionToTest).MagnitudeSquared();
        if (fRangeSq < fBestRangeSq)
        {
            uNearestEmergePoint = u;
            fBestRangeSq = fRangeSq;
        }
    }

    if (uNearestEmergePoint == 0xFFFFFFFF)
    {
        return false;
    }

    if (eContext == Axon_Behaviour_BTC_Base::CCC_CAN_RUN)
    { // RULE-EXCEPTION: R17, original has explicit empty branch for CCC_CAN_RUN
    }
    else
    {
        Asura_Matrix_3x3 xCoverOri;
        pxCoverpoint->GetOrientation(xCoverOri);

        Asura_Vector_3 xLeft(xCoverOri.e11, xCoverOri.e21, xCoverOri.e31);
        Asura_Vector_3 xPosition(pxCoverpoint->GetPosition());
        Asura_Vector_3 xDirToEmerge = pxCoverpoint->GetEmergePointPosition(uNearestEmergePoint) - xPosition;

        float fDistOrigToPlane = 0.0f;
        float fDistToPlane = 0.0f;
        xDirToEmerge.Normalise();
        fDistOrigToPlane = xLeft * xPosition;
        fDistToPlane = fDistOrigToPlane - (xLeft * pxCoverpoint->GetEmergePointPosition(uNearestEmergePoint));

        if (fDistToPlane == 0.0f)
        {
            if (pxCoverpoint->GetIsLowCover())
            {
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_LOW_POPIN_BEHIND, ASURA_HASH_RT_ANIM);
                xIAEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            }
            else
            { // RULE-EXCEPTION: R17, original has empty else branch for high cover behind
            }
        }
        else if (fDistToPlane <= 0.0f)
        {
            if (pxCoverpoint->GetIsLowCover())
            {
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_LOW_POPIN_LEFT, ASURA_HASH_RT_ANIM);
                xIAEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            }
            else
            {
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_HIGH_POPIN_LEFT, ASURA_HASH_RT_ANIM);
                xIAEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            }
        }
        else
        {
            if (pxCoverpoint->GetIsLowCover())
            {
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_LOW_POPIN_RIGHT, ASURA_HASH_RT_ANIM);
                xIAEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            }
            else
            {
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_HIGH_POPIN_RIGHT, ASURA_HASH_RT_ANIM);
                xIAEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            }
        }
    }

    return true;
}





































// match: 0x014A6E40
void Sniper2_Behaviour_BTC_IsAtEmergePoint::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
