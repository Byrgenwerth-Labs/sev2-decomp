#include "Sniper2_Behaviour_BTA_SelectEmergePoint.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SelectEmergePoint.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Maths.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Sniper2_ServerNode_CoverpointNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"






















// match: 0x01493BB0
Sniper2_Behaviour_BTA_SelectEmergePoint::Sniper2_Behaviour_BTA_SelectEmergePoint(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_SELECTEMERGEPOINT, xBrain), m_xProjectBrain(xBrain), m_xThreatPosition(Asura_Maths::ZeroVector3), m_uCoverNodeGuid(ASURA_GUID_UNREGISTERED), m_xEmergePosition(Asura_Maths::ZeroVector3), m_xEmergeOrientation(Asura_Maths::IdentityQuat), m_bHasThreatPos(true)
{

}


// match: 0x01493D60
bool Sniper2_Behaviour_BTA_SelectEmergePoint::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_SELECTEMERGEPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x01493DE0
void Sniper2_Behaviour_BTA_SelectEmergePoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_SelectEmergePoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion > 1) {

        xStream >> m_xThreatPosition;
        xStream >> m_uCoverNodeGuid;
        xStream >> m_xEmergePosition;
        xStream >> m_xEmergeOrientation;
    }
}


// match: 0x01493F60
void Sniper2_Behaviour_BTA_SelectEmergePoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xThreatPosition;
    xStream << m_uCoverNodeGuid;
    xStream << m_xEmergePosition;
    xStream << m_xEmergeOrientation;
}


// match: 0x01494010
bool Sniper2_Behaviour_BTA_SelectEmergePoint::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    const Axon_BehaviourParams &xParams = GetParams();
    Asura_Any_Type xAnyType;

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_SELECTEMERGEPOINT)) {

        const Sniper2_BehaviourParams_BTA_SelectEmergePoint &xSEPParams = static_cast<const Sniper2_BehaviourParams_BTA_SelectEmergePoint &>(xParams);

        Asura_Guid_Wrapper xGuid(ASURA_GUID_UNREGISTERED);

        if (xSEPParams.m_xCoverNode.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Guid_Wrapper>(xGuid)) {

            m_uCoverNodeGuid = xGuid.m_uGuid;

        } else {


            bOk = false;
        }

        if (xSEPParams.m_xThreatPosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(m_xThreatPosition)) { // RULE-EXCEPTION: R17, an empty then-branch: the target jumps over the else at L119 (+0xFE jmp), which only an empty then with an else emits



        } else {


            bOk = false;
            m_bHasThreatPos = false;
        }
    }

    bOk = SelectEmergePoint();

    if (!bOk) {

        SetInError(true);
    }

    SetFinished(true);

    return bOk;
}


// match: 0x01494220
bool Sniper2_Behaviour_BTA_SelectEmergePoint::SelectEmergePoint()
{
    Sniper2_ServerNode_Coverpoint *pxCoverPoint = static_cast<Sniper2_ServerNode_Coverpoint *>(Asura_ServerNode_Coverpoint::FindEntity(m_uCoverNodeGuid));

    if (pxCoverPoint == NULL) {

        return false;
    }

    unsigned int uNumEmergePoints = pxCoverPoint->GetEmergePointCount();

    ASURA_ASSERTF(uNumEmergePoints, "Coverpoint %d has no emerge points", pxCoverPoint->GetGuid());

    bool *abEmergePoints = new bool[uNumEmergePoints];
    unsigned int uNumEmergePointsCanSee = 0;

    for (unsigned int u = 0; u < uNumEmergePoints; ++u) {

        abEmergePoints[u] = false;
        Asura_Vector_3 xEmergePosition(pxCoverPoint->GetEmergePointPosition(u));
        xEmergePosition.y -= pxCoverPoint->GetCharacterHeightForCover();

        Asura_Vector_3 xDir = m_xThreatPosition - xEmergePosition;
        float fDistance = xDir.Normalise();

        unsigned char ucMin = 0;
        unsigned char ucMax = 0;

        pxCoverPoint->EmergePointTestFunction(u, xDir, ucMin, ucMax);


        if ((256.0f > fDistance && static_cast<unsigned char>(Asura_Maths::FloatToInt(fDistance)) < ucMax) || !m_bHasThreatPos) {

            uNumEmergePointsCanSee++;
            abEmergePoints[u] = true;
        }
    }


    if (uNumEmergePointsCanSee == 0) {

        for (unsigned int u = 0; u < uNumEmergePoints; ++u) {

            uNumEmergePointsCanSee++;
            abEmergePoints[u] = true;
        }
    }

    unsigned int *abIndexOfEmergePointsCanSee = new unsigned int[uNumEmergePointsCanSee];
    unsigned int uCount = 0;

    for (unsigned int u = 0; u < uNumEmergePoints; ++u) {

        if (abEmergePoints[u] == true) {

            abIndexOfEmergePointsCanSee[uCount] = u;
            uCount++;
        }
    }

    unsigned int uRand = Asura_Random::GetIntU(0u, uNumEmergePointsCanSee - 1);

    unsigned int uEmergeIndexToUse = abIndexOfEmergePointsCanSee[uRand];

    m_xEmergePosition = pxCoverPoint->GetEmergePointPosition(uEmergeIndexToUse);


    if (0) { // RULE-EXCEPTION: R17, the target emits xor eax,eax; je over this block (constant-false condition)

        Asura_Vector_3 xActorPos(m_xProjectBrain.GetActor().GetPosition());

        Asura_Vector_3 xDirection = m_xEmergePosition - xActorPos;
        xDirection.Normalise();

        Asura_Matrix_3x3 xCoverOri;
        pxCoverPoint->GetOrientation(xCoverOri);

        Asura_Vector_3 xLeft = xCoverOri.GetColumn0();

        Asura_Vector_3 xTestPos = pxCoverPoint->GetPosition() + xLeft;

        float fDistanceFromCover = (m_xEmergePosition - pxCoverPoint->GetPosition()).MagnitudeSquared();
        float fDistanceFromTestPos = (m_xEmergePosition - xTestPos).MagnitudeSquared();

        if (fDistanceFromTestPos > fDistanceFromCover) {

            m_xEmergePosition = m_xEmergePosition + xDirection * 0.2f;

        } else {

            m_xEmergePosition = m_xEmergePosition + xDirection * -0.2f;

        }
    }
    Asura_Euler_3 xOriEuler(pxCoverPoint->GetEmergePointOrientation(uEmergeIndexToUse));
    m_xEmergeOrientation.FromEuler(xOriEuler);

    const Axon_BehaviourParams &xParams = GetParams();

    bool bOK = false;

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_SELECTEMERGEPOINT)) {

        const Sniper2_BehaviourParams_BTA_SelectEmergePoint &xSEPParams = static_cast<const Sniper2_BehaviourParams_BTA_SelectEmergePoint &>(xParams);

        bOK = xSEPParams.m_xPosition.SetValue(*this, Asura_Any_Type(m_xEmergePosition), Asura_Any_Type::s_xEmpty);
        bOK = bOK & xSEPParams.m_xOrientation.SetValue(*this, Asura_Any_Type(m_xEmergeOrientation), Asura_Any_Type::s_xEmpty);


        bOK = bOK & CalculateAnimsToUse();
    }

    delete[] abEmergePoints;
    delete[] abIndexOfEmergePointsCanSee;

    return bOK;
}

// match: 0x01494CF0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Behaviour_BTA_SelectEmergePoint::CalculateAnimsToUse()
{
    const Axon_BehaviourParams &xParams = GetParams();

    bool bOK = false;

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_SELECTEMERGEPOINT)) {

        const Sniper2_BehaviourParams_BTA_SelectEmergePoint &xSEPParams = static_cast<const Sniper2_BehaviourParams_BTA_SelectEmergePoint &>(xParams);
        Sniper2_ServerNode_Coverpoint *pxCoverPoint = static_cast<Sniper2_ServerNode_Coverpoint *>(Asura_ServerNode_Coverpoint::FindEntity(m_uCoverNodeGuid));

        if (pxCoverPoint == NULL) {

            return false;
        }
        Asura_Matrix_3x3 xCoverOri;
        pxCoverPoint->GetOrientation(xCoverOri);
        Asura_Vector_3 xLeft(xCoverOri.e11, xCoverOri.e21, xCoverOri.e31);
        Asura_Vector_3 xPosition(pxCoverPoint->GetPosition());
        Asura_Vector_3 xDirToEmerge = m_xEmergePosition - xPosition;
        float fDistOrigToPlane = 0.0f;
        float fDistToPlane = 0.0f;


        xDirToEmerge.Normalise();

        fDistOrigToPlane = xLeft * xPosition;

        fDistToPlane = fDistOrigToPlane - (xLeft * m_xEmergePosition);




        if (fDistToPlane == 0.0f) {




            if (pxCoverPoint->GetIsLowCover()) {

                Asura_Hash_ID_Wrapper xPopOutHashID(uSNIPER2_COVER_LOW_POPOUT_BEHIND, ASURA_HASH_RT_ANIM);
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_LOW_POPIN_BEHIND, ASURA_HASH_RT_ANIM);
                bOK = xSEPParams.m_xPopOutAnim.SetValue(*this, Asura_Any_Type(xPopOutHashID), Asura_Any_Type::s_xEmpty);
                bOK = bOK & xSEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            } else { // RULE-EXCEPTION: R17, no high-cover behind anims: an else without code (no line entries L305..L311) whose $LN labels the relocation CRC needs




            }

        } else




        if (0.0f >= fDistToPlane) {




            if (pxCoverPoint->GetIsLowCover()) {

                Asura_Hash_ID_Wrapper xPopOutHashID(uSNIPER2_COVER_LOW_POPOUT_LEFT, ASURA_HASH_RT_ANIM);
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_LOW_POPIN_LEFT, ASURA_HASH_RT_ANIM);
                bOK = xSEPParams.m_xPopOutAnim.SetValue(*this, Asura_Any_Type(xPopOutHashID), Asura_Any_Type::s_xEmpty);
                bOK = bOK & xSEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);




            } else {

                Asura_Hash_ID_Wrapper xPopOutHashID(uSNIPER2_COVER_HIGH_POPOUT_LEFT, ASURA_HASH_RT_ANIM);
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_HIGH_POPIN_LEFT, ASURA_HASH_RT_ANIM);
                bOK = xSEPParams.m_xPopOutAnim.SetValue(*this, Asura_Any_Type(xPopOutHashID), Asura_Any_Type::s_xEmpty);
                bOK = bOK & xSEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            }




        } else {




            if (pxCoverPoint->GetIsLowCover()) {

                Asura_Hash_ID_Wrapper xPopOutHashID(uSNIPER2_COVER_LOW_POPOUT_RIGHT, ASURA_HASH_RT_ANIM);
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_LOW_POPIN_RIGHT, ASURA_HASH_RT_ANIM);
                bOK = xSEPParams.m_xPopOutAnim.SetValue(*this, Asura_Any_Type(xPopOutHashID), Asura_Any_Type::s_xEmpty);
                bOK = bOK & xSEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);




            } else {

                Asura_Hash_ID_Wrapper xPopOutHashID(uSNIPER2_COVER_HIGH_POPOUT_RIGHT, ASURA_HASH_RT_ANIM);
                Asura_Hash_ID_Wrapper xPopInHashID(uSNIPER2_COVER_HIGH_POPIN_RIGHT, ASURA_HASH_RT_ANIM);
                bOK = xSEPParams.m_xPopOutAnim.SetValue(*this, Asura_Any_Type(xPopOutHashID), Asura_Any_Type::s_xEmpty);
                bOK = bOK & xSEPParams.m_xPopInAnim.SetValue(*this, Asura_Any_Type(xPopInHashID), Asura_Any_Type::s_xEmpty);
            }
        }
    }

    return bOK;
}



// match: 0x01495520
void Sniper2_Behaviour_BTA_SelectEmergePoint::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "A: Select Emerge Point");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
