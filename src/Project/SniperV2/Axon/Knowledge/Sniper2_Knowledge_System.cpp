#include "Knowledge/Sniper2_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Touch.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_SetTargetingPriority.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"





































// data: 0x01E624E8
Sniper2_Knowledge::ValueAndName Sniper2_Knowledge::s_xKnowledgeStates[4] = {
    { Sniper2_Knowledge::STATE_INFO_NOT_SET, "Unknown" },
    { Sniper2_Knowledge::STATE_INFO_CURRENT, "Current" },
    { Sniper2_Knowledge::STATE_INFO_HISTORICAL, "Historical" },
    { Sniper2_Knowledge::STATE_INFO_DONT_CARE, "Don't Care" }
};











// match: 0x014BDC90
Sniper2_Knowledge_System::TargetPriority::TargetPriority()
    : m_iTargetingPriority(Sniper2_Message_SetTargetingPriority::SNIPER2_MAX_NUM_TARGETING_PRIORITIES), m_iTargetType(Sniper2_Message_SetTargetingPriority::SNIPER2_MAX_NUM_TARGET_TYPES), m_uTargetAllegiance(0), m_uSpecificTargetGuid(ASURA_GUID_UNREGISTERED)
{
}












// match: 0x014BDD00
Sniper2_Knowledge_System::Sniper2_Knowledge_System(Axon_Brain &xBrain)
    : m_xBrain(xBrain), m_xSettings(xBrain), m_pxVision(NULL), m_pxHearing(NULL), m_pxTouch(NULL)
{
}
// match: 0x014BDEB0
Sniper2_Knowledge_System::~Sniper2_Knowledge_System()
{
}
// match: 0x014BDF20
void Sniper2_Knowledge_System::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    if (m_pxVision != NULL) m_pxVision->InitialiseFromBlueprint(xBlueprint);
    if (m_pxHearing != NULL) m_pxHearing->InitialiseFromBlueprint(xBlueprint);
    if (m_pxTouch != NULL) m_pxTouch->InitialiseFromBlueprint(xBlueprint);
}

// match: 0x014BE010
void Sniper2_Knowledge_System::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERT(iVersion <= CURRENT_CHUNK_VERSION, "Unsupported chunk version");

    if (iVersion == 0)
    {
        int iOldParentClassChunkVersion;
        xStream >> iOldParentClassChunkVersion;
    }

    if (m_pxVision != NULL) m_pxVision->ReadFromChunkStream(xStream);
    if (m_pxHearing != NULL) m_pxHearing->ReadFromChunkStream(xStream);
    if (m_pxTouch != NULL) m_pxTouch->ReadFromChunkStream(xStream);
}
// match: 0x014BE1F0
void Sniper2_Knowledge_System::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;

    if (m_pxVision != NULL) m_pxVision->WriteToChunkStream(xStream);
    if (m_pxHearing != NULL) m_pxHearing->WriteToChunkStream(xStream);
    if (m_pxTouch != NULL) m_pxTouch->WriteToChunkStream(xStream);
}
// match: 0x014BE2E0
void Sniper2_Knowledge_System::Initialise()
{
    m_pxVision = CreateVisionSense();
    m_pxHearing = CreateHearingSense();
    m_pxTouch = CreateTouchSense();
}
// match: 0x014BE390
void Sniper2_Knowledge_System::Update(const float fTimeslice)
{
    m_xSettings.Update();

    if (m_pxVision != NULL) m_pxVision->Update(fTimeslice);
    if (m_pxHearing != NULL) m_pxHearing->Update(fTimeslice);
    if (m_pxTouch != NULL) m_pxTouch->Update(fTimeslice);
}
// match: 0x014BE4A0
void Sniper2_Knowledge_System::PerFrameUpdate(const float fTimeslice)
{
    if (m_pxVision != NULL) m_pxVision->PerFrameUpdate(fTimeslice);
    if (m_pxHearing != NULL) m_pxHearing->PerFrameUpdate(fTimeslice);
    if (m_pxTouch != NULL) m_pxTouch->PerFrameUpdate(fTimeslice);
}
// match: 0x014BE5A0
void Sniper2_Knowledge_System::Shutdown()
{
    DestroyVisionSense(m_pxVision);
    DestroyHearingSense(m_pxHearing);
    DestroyTouchSense(m_pxTouch);
}
// match: 0x014BE660
bool Sniper2_Knowledge_System::HandleMessage(const Asura_Message *pxMessage)
{
    bool bHandled = false;
    if (m_pxVision != NULL) bHandled |= m_pxVision->HandleMessage(pxMessage);
    if (m_pxHearing != NULL) bHandled |= m_pxHearing->HandleMessage(pxMessage);
    if (m_pxTouch != NULL) bHandled |= m_pxTouch->HandleMessage(pxMessage);

    if (pxMessage->GetMsgID() == SNIPER2_MSGID_SET_TARGETING_PRIORITY)
    {
        const Sniper2_Message_SetTargetingPriority *pxData = static_cast<const Sniper2_Message_SetTargetingPriority *>(pxMessage->GetData());
        if (pxData != NULL)
        {
            m_xTargetingData.m_iTargetingPriority = pxData->GetTargetingPriority();
            m_xTargetingData.m_iTargetType = pxData->GetTargetType();
            m_xTargetingData.m_uTargetAllegiance = pxData->GetAllegiance();
            m_xTargetingData.m_uSpecificTargetGuid = pxData->GetSpecificGuid();
        }
        if (m_pxVision != NULL) m_pxVision->TargetingPrioritiesChanged();
        if (m_pxHearing != NULL) m_pxHearing->TargetingPrioritiesChanged();
        if (m_pxTouch != NULL) m_pxTouch->TargetingPrioritiesChanged();

        bHandled |= true;
    }

    return bHandled;
}

// match: 0x014BE8D0
void Sniper2_Knowledge_System::RenderDebugInfo()
{
    if (m_pxVision != NULL) m_pxVision->RenderDebugInfo();
    if (m_pxHearing != NULL) m_pxHearing->RenderDebugInfo();
    if (m_pxTouch != NULL) m_pxTouch->RenderDebugInfo();
}
// match: 0x014BE9B0
void Sniper2_Knowledge_System::RenderKnowledge()
{


































































}

// match: 0x014BE9F0
Sniper2_Knowledge *Sniper2_Knowledge_System::GetKnowledgeByID(unsigned int uKnowledgeID)
{
    Sniper2_Knowledge *pxKnowledge = NULL;

    if (m_pxVision != NULL) pxKnowledge = m_pxVision->GetKnowledgeByID(uKnowledgeID);
    if (pxKnowledge == NULL && m_pxHearing != NULL) pxKnowledge = m_pxHearing->GetKnowledgeByID(uKnowledgeID);
    if (pxKnowledge == NULL && m_pxTouch != NULL) pxKnowledge = m_pxTouch->GetKnowledgeByID(uKnowledgeID);

    return pxKnowledge;
}
// match: 0x014BEAC0
bool Sniper2_Knowledge_System::ShouldIgnoreKnowledge(const Sniper2_Knowledge *pxKnowledge) const
{
    if (pxKnowledge == NULL) return true;
    return ShouldIgnoreTarget(pxKnowledge->m_uSourceGuid);
}
// match: 0x014BEB30
bool Sniper2_Knowledge_System::ShouldIgnoreTarget(unsigned int uSourceGuid) const
{
    if (m_xTargetingData.m_iTargetingPriority == Sniper2_Message_SetTargetingPriority::SNIPER2_TARGETING_IGNORE)
    {
        switch (m_xTargetingData.m_iTargetType)
        {
        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_FACTION:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->GetAllegianceBPHashID() == m_xTargetingData.m_uTargetAllegiance)
                {
                    return true;
                }
                break;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_VEHICLE:
        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_NONE:
            {
                break;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_SPECIFICGUID:
            {
                if (m_xTargetingData.m_uSpecificTargetGuid == uSourceGuid)
                {
                    return true;
                }

                Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(m_xTargetingData.m_uSpecificTargetGuid);
                if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppetGuid() == uSourceGuid)
                {
                    return true;
                }


                Sniper2_ServerEntity_Squad *pxSquad = Sniper2_ServerEntity_Squad::FindEntity(m_xTargetingData.m_uSpecificTargetGuid);
                if (pxSquad != NULL && pxSquad->IsMemberOfSquad(uSourceGuid))
                {
                    return true;
                }

                break;
            }



        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_ALL_BUT_PLAYERS:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->IsPlayer())
                {
                    return false;
                }
                return true;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_SNIPERS:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->IsPlayer())
                {
                    Sniper2_ServerEntity_PlayerInfo *pxPlayer = Sniper2_ServerEntity_PlayerInfo::FindEntity(pxSource->GetPlayerInfoGuid());
                    if (pxPlayer != NULL && pxPlayer->GetPlayerSlot() == SNIPER2_PLAYER_SNIPER)
                    {
                        return true;
                    }
                }
                return false;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_SPOTTERS:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->IsPlayer())
                {
                    Sniper2_ServerEntity_PlayerInfo *pxPlayer = Sniper2_ServerEntity_PlayerInfo::FindEntity(pxSource->GetPlayerInfoGuid());
                    if (pxPlayer != NULL && pxPlayer->GetPlayerSlot() == SNIPER2_PLAYER_SPOTTER)
                    {
                        return true;
                    }
                }
                return false;
            }
        default:
            break;
        }
    }




    return false;
}
// match: 0x014BEE40
bool Sniper2_Knowledge_System::IsPriorityTarget(unsigned int uSourceGuid) const
{
    if (uSourceGuid == ASURA_GUID_UNREGISTERED) return false;
    if (m_xTargetingData.m_iTargetingPriority == Sniper2_Message_SetTargetingPriority::SNIPER2_TARGETING_PRIORITISE)
    {
        switch (m_xTargetingData.m_iTargetType)
        {
        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_FACTION:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->GetAllegianceBPHashID() == m_xTargetingData.m_uTargetAllegiance)
                {
                    return true;
                }
                break;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_VEHICLE:
        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_NONE:
            {
                break;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_SPECIFICGUID:
            {
                if (m_xTargetingData.m_uSpecificTargetGuid == uSourceGuid)
                {
                    return true;
                }

                Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(m_xTargetingData.m_uSpecificTargetGuid);
                if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppetGuid() == uSourceGuid)
                {
                    return true;
                }


                Sniper2_ServerEntity_Squad *pxSquad = Sniper2_ServerEntity_Squad::FindEntity(m_xTargetingData.m_uSpecificTargetGuid);
                if (pxSquad != NULL && pxSquad->IsMemberOfSquad(uSourceGuid))
                {
                    return true;
                }

                break;
            }



        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_ALL_BUT_PLAYERS:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->IsPlayer())
                {
                    return false;
                }
                return true;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_SNIPERS:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->IsPlayer())
                {
                    Sniper2_ServerEntity_PlayerInfo *pxPlayer = Sniper2_ServerEntity_PlayerInfo::FindEntity(pxSource->GetPlayerInfoGuid());
                    if (pxPlayer != NULL && pxPlayer->GetPlayerSlot() == SNIPER2_PLAYER_SNIPER)
                    {
                        return true;
                    }
                }
                return false;
            }

        case Sniper2_Message_SetTargetingPriority::SNIPER2_TARGET_TYPE_SPOTTERS:
            {
                Sniper2_ServerEntity_Actor *pxSource = Sniper2_ServerEntity_Actor::FindEntity(uSourceGuid);
                if (pxSource != NULL && pxSource->IsPlayer())
                {
                    Sniper2_ServerEntity_PlayerInfo *pxPlayer = Sniper2_ServerEntity_PlayerInfo::FindEntity(pxSource->GetPlayerInfoGuid());
                    if (pxPlayer != NULL && pxPlayer->GetPlayerSlot() == SNIPER2_PLAYER_SPOTTER)
                    {
                        return true;
                    }
                }
                return false;
            }
        default:
            break;
        }
    }




    return false;
}
// match: 0x014BF120
Sniper2_Sense_Vision *Sniper2_Knowledge_System::CreateVisionSense()
{
    return new Sniper2_Sense_Vision(this);
}
// match: 0x014BF1D0
void Sniper2_Knowledge_System::DestroyVisionSense(Sniper2_Sense_Vision *&pxSense)
{
    delete pxSense;
    pxSense = NULL;
}
// match: 0x014BF290
Sniper2_Sense_Hearing *Sniper2_Knowledge_System::CreateHearingSense()
{
    return new Sniper2_Sense_Hearing(this);
}
// match: 0x014BF340
void Sniper2_Knowledge_System::DestroyHearingSense(Sniper2_Sense_Hearing *&pxSense)
{
    delete pxSense;
    pxSense = NULL;
}
// match: 0x014BF400
Sniper2_Sense_Touch *Sniper2_Knowledge_System::CreateTouchSense()
{
    return new Sniper2_Sense_Touch(this);
}
// match: 0x014BF4B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Knowledge_System::DestroyTouchSense(Sniper2_Sense_Touch *&pxSense) {
    delete pxSense;
    pxSense = NULL;
}
// match: 0x014BF570
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Sniper2_Knowledge_System::TargetPriority &xValue)
{
    xStream >> xValue.m_iTargetingPriority;
    xStream >> xValue.m_iTargetType;
    xStream >> xValue.m_uTargetAllegiance;
    xStream >> xValue.m_uSpecificTargetGuid;

    return xStream;
}
// match: 0x014BF600
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Sniper2_Knowledge_System::TargetPriority &xValue)
{
    xStream << xValue.m_iTargetingPriority;
    xStream << xValue.m_iTargetType;
    xStream << xValue.m_uTargetAllegiance;
    xStream << xValue.m_uSpecificTargetGuid;

    return xStream;
}
