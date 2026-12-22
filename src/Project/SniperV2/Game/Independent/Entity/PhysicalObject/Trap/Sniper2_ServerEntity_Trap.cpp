#include "Sniper2_ServerEntity_Trap.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Trap/Sniper2_Trap_Messages.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "AI/Asura_AI_Navigation.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Network/Sniper2_Player.h"
// data: 0x01E649BC
Asura_Hashed_List<Sniper2_ServerEntity_Trap> Sniper2_ServerEntity_Trap::s_xList(4, false);











// match: 0x015D1680
Sniper2_ServerEntity_Trap::Sniper2_ServerEntity_Trap(unsigned short usClassification, unsigned int uGuid, unsigned int uOwnerGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , PARENT(usClassification, ASURA_GUID_UNREGISTERED)
    , m_bCanBeShot(true)
    , m_bContact(false)
    , m_bExploded(false)
    , m_fNearRange(0.0f)
    , m_fFarRange(0.0f)
    , m_fDamageNear(0.0f)
    , m_fCreationTimestamp(0.0f)
    , m_fTimeBeforeActive(0.0f)
    , m_uDestroyedByPlayer(ASURA_GUID_UNREGISTERED)
    , m_uAttacker(ASURA_GUID_UNREGISTERED)
    , m_uDamageTicket(0)
    , m_eTrapType(Sniper2_InventoryItem_Trap::NUM_TRAP_TYPES)
{
    SetOwnerGuid(uOwnerGuid);
    const Sniper2_ServerEntity_PhysicalObject *pxOwner = Sniper2_ServerEntity_PhysicalObject::FindEntity(uOwnerGuid);
    if (pxOwner != NULL)
    {
        SetAllegianceBPHashID(pxOwner->GetAllegianceBPHashID());
    }
    SetNeverUpdateClient();
    s_xList.AddToList(this, true);
}






// match: 0x015D1940
void Sniper2_ServerEntity_Trap::SetBlueprintHashes(unsigned int uBPType, unsigned int uBP)
{
    SetBlueprintTypeHashID(uBPType);
    SetBlueprintHashID(uBP);
}


// match: 0x015D19D0
void Sniper2_ServerEntity_Trap::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    m_xBoomBox.Zero();

    Asura_Value xValue;
    if (xBlueprint.GetParameterValueByHashID(0x46464AF8, xValue))
    {
        m_bContact = xValue.GetBoolValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0x5CE659D4, xValue))
    {
        m_fTimeBeforeActive = xValue.GetFloatValue();
    }

    if (m_bContact)
    {
        if (xBlueprint.GetParameterValueByHashID(0x47E96FB3, xValue))
        {
            m_xBoomBox.MinX = xValue.GetFloatValue();
        }
        if (xBlueprint.GetParameterValueByHashID(0x47E96EC5, xValue))
        {
            m_xBoomBox.MaxX = xValue.GetFloatValue();
        }
        if (xBlueprint.GetParameterValueByHashID(0x47E9E412, xValue))
        {
            m_xBoomBox.MinY = xValue.GetFloatValue();
        }
        if (xBlueprint.GetParameterValueByHashID(0x47E9E324, xValue))
        {
            m_xBoomBox.MaxY = xValue.GetFloatValue();
        }
        if (xBlueprint.GetParameterValueByHashID(0x47EA5871, xValue))
        {
            m_xBoomBox.MinZ = xValue.GetFloatValue();
        }
        if (xBlueprint.GetParameterValueByHashID(0x47EA5783, xValue))
        {
            m_xBoomBox.MaxZ = xValue.GetFloatValue();
        }
    }

    if (xBlueprint.GetParameterValueByHashID(0xB735025C, xValue))
    {
        SetHealth(xValue.GetFloatValue());
        SetDestructible(xValue.GetFloatValue() != 0.0f);
    }

    if (xBlueprint.GetParameterValueByHashID(0x4728CC13, xValue))
    {
        m_uPFXExplosion = xValue.GetHashIDValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0xEAE512D6, xValue))
    {
        m_fNearRange = xValue.GetFloatValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0x5C3EDFA5, xValue))
    {
        m_fFarRange = xValue.GetFloatValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0x3E470834, xValue))
    {
        m_fDamageNear = xValue.GetFloatValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0xDE875A88, xValue))
    {
        m_uRadialDamageTypeHash = xValue.GetHashIDValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0x35E57D, xValue))
    {
        SetSkinID(xValue.GetHashIDValue(), false);
    }

    if (xBlueprint.GetParameterValueByHashID(0x8060C0E6, xValue))
    {
        m_eTrapType = static_cast<Sniper2_InventoryItem_Trap::TrapType>(xValue.GetIntValue());
    }

    m_fCreationTimestamp = Asura_Timers::GetServerAbsoluteTime();
}








// match: 0x015D1E30
Sniper2_ServerEntity_Trap::~Sniper2_ServerEntity_Trap()
{
    s_xList.RemoveFromList(this);
}


// match: 0x015D1F50
void Sniper2_ServerEntity_Trap::Update()
{
    if (Sniper2_Settings::ShouldMoveTestsVolumesBeRendered())
    {
        Asura_OBB xOBB;
        GetTriggerOBB(xOBB);
        Asura_DebugLineRender::AddOBB(xOBB, 0xFFFF0000);
    }

    if (m_fTimeBeforeActive + m_fCreationTimestamp < Asura_Timers::GetServerAbsoluteTime())
    {
        bool bShouldExplode = false;
        unsigned int uTriggering = GetTriggeringGuid();
        if (uTriggering != ASURA_GUID_UNREGISTERED)
        {
            bShouldExplode = true;
        }

        if (bShouldExplode)
        {
            Explode();
        }
    }

    if (GetHealth() <= 0.0f)
    {
        Explode();
    }
}

// match: 0x015D2150
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
unsigned int Sniper2_ServerEntity_Trap::GetTriggeringGuid() const
{
    if (m_eTrapType == Sniper2_InventoryItem_Trap::SNIPER2_TNT)
    {
        return ASURA_GUID_UNREGISTERED;
    }

    Asura_Bounding_Box xActorBB;
    Asura_OBB xActorOBB;
    Asura_OBB xTrapOBB;
    GetTriggerOBB(xTrapOBB);

    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Actor> xIt(Sniper2_ServerEntity_Actor::GetList(), true); !xIt.Done(); xIt.Next())
    {
        const Sniper2_ServerEntity_Actor *pxActor = xIt.GetCurrent();
        if (!pxActor->IsDead() && pxActor->GetAllegianceBPHashID() != GetAllegianceBPHashID())
        {
            if (pxActor->IsProned())
            {
                xActorBB.MaxX = 0.3f;
                xActorBB.MinX = -0.3f;
                xActorBB.MaxZ = 1.0f;
                xActorBB.MinZ = -1.0f;
                xActorBB.MinY = -0.45f;
                xActorBB.MaxY = 0.02f;
            }
            else if (pxActor->IsCrouching())
            {
                xActorBB.MaxX = 0.35f;
                xActorBB.MinX = -0.25f;
                xActorBB.MaxZ = 0.55f;
                xActorBB.MinZ = -0.2f;
                xActorBB.MinY = -1.3f;
                xActorBB.MaxY = 0.02f;
            }
            else
            {
                xActorBB.MaxX = 0.3f;
                xActorBB.MinX = -0.2f;
                xActorBB.MaxZ = 0.4f;
                xActorBB.MinZ = -0.25f;
                xActorBB.MinY = -1.9f;
                xActorBB.MaxY = 0.02f;
            }

            if (Sniper2_Settings::ShouldMoveTestsVolumesBeRendered())
            {
                Asura_DebugLineRender::AddBoundingBox(xActorBB, pxActor->GetPosition(), pxActor->GetOrientation(), 0xFFFF0000);
            }

            xActorOBB = Asura_OBB(xActorBB, Asura_AVector3(pxActor->GetPosition()), Asura_AMatrix3x3(pxActor->GetOrientation()));
            if (xTrapOBB.Intersects(xActorOBB))
            {
                return pxActor->GetGuid();
            }
        }
    }

    return ASURA_GUID_UNREGISTERED;
}

// match: 0x015D2900
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ServerEntity_Trap::GetTriggerOBB(Asura_OBB &xOBB) const
{
    xOBB.SetHalfExtents(m_xBoomBox);
    xOBB.SetOrientation(Asura_AMatrix3x3(GetOrientation()));
    Asura_Vector_3 xCentre = m_xBoomBox.CalculateCentre();
    xCentre = xCentre * GetOrientation();
    xCentre += GetPosition();
    xOBB.SetCentre(Asura_AVector3(xCentre));
}
// match: 0x015D2AD0
bool Sniper2_ServerEntity_Trap::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID())
    {
    case ASURA_MSG_CLIENT_REQUESTCREATEMSG:
        MakeCreateMessage(pxMessage->GetFromGuid(), true);
        return true;
    default:
        break;
    }

    return PARENT::HandleMessage(pxMessage);
}



// match: 0x015D2BB0
void Sniper2_ServerEntity_Trap::OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{
    PARENT::OnApplyDamage(xDamage);
    if (GetHealth() <= 0.0f)
    {
        if (xDamage.GetParentGuid() == ASURA_GUID_UNREGISTERED)
        {
            m_uAttacker = xDamage.GetAttackerGuid();
            Sniper2_ServerEntity_Actor *pxAttacker = Sniper2_ServerEntity_Actor::FindEntity(xDamage.GetAttackerGuid());
            if (pxAttacker != NULL)
            {
                m_uDestroyedByPlayer = pxAttacker->GetPlayerInfoGuid();
            }
        }
        else
        {
            m_uAttacker = xDamage.GetParentGuid();
            Sniper2_ServerEntity_Actor *pxParent = Sniper2_ServerEntity_Actor::FindEntity(xDamage.GetParentGuid());
            if (pxParent != NULL)
            {
                m_uDestroyedByPlayer = pxParent->GetPlayerInfoGuid();
            }
        }

        m_uDamageTicket = xDamage.GetDamageTicket();

        Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, xDamage.GetDamageType());
        if (pxBlueprint != NULL && !pxBlueprint->GetParameterAsBool(0xE2AF55FB, false))
        {
            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
            if (pxMessage != NULL)
            {
                Asura_Message_TriggerRewardEvent *pxData = static_cast<Asura_Message_TriggerRewardEvent *>(pxMessage->GetData());
                pxData->SetEventHash(0x664C29C9);
                Asura_Blueprint *pxTrapBP = GetBlueprint();
                if (pxTrapBP != NULL)
                {
                    pxData->SetEventData(pxTrapBP->GetParameterAsInt(0x51DDE356, 0));
                }
                pxMessage->UseGuaranteedDelivery();
                Send(pxMessage, m_uDestroyedByPlayer);
            }
        }
    }
}



// match: 0x015D2E20
void Sniper2_ServerEntity_Trap::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_uOwnerGuid;
    xStream << m_uPFXExplosion;
    xStream << m_uRadialDamageTypeHash;
    xStream << m_xBoomBox;
    xStream << m_bCanBeShot;
    xStream << m_bContact;
    xStream << m_bExploded;
    xStream << m_fNearRange;
    xStream << m_fFarRange;
    xStream << m_fDamageNear;
    xStream << m_fCreationTimestamp;
    xStream << m_fTimeBeforeActive;
    xStream << m_uDestroyedByPlayer;
    int iType = m_eTrapType;
    xStream << iType;
}






// match: 0x015D2FB0
void Sniper2_ServerEntity_Trap::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, ~0u);
    PARENT::ReadFromChunkStream(xStream);
    xReadHelper.Read(0, m_uOwnerGuid);
    xReadHelper.Read(0, m_uPFXExplosion);
    xReadHelper.Read(0, m_uRadialDamageTypeHash);
    xReadHelper.Read(0, m_xBoomBox);
    xReadHelper.Read(0, m_bCanBeShot);
    xReadHelper.Read(0, m_bContact);
    xReadHelper.Read(0, m_bExploded);
    xReadHelper.Read(0, m_fNearRange);
    xReadHelper.Read(0, m_fFarRange);
    xReadHelper.SkipOld(0, 1, sizeof(float));
    xReadHelper.Read(0, m_fDamageNear);
    xReadHelper.Read(0, m_fCreationTimestamp);
    xReadHelper.Read(0, m_fTimeBeforeActive);
    xReadHelper.Read(0, m_uDestroyedByPlayer);
    int iType;
    xReadHelper.Read(0, iType);
    m_eTrapType = static_cast<Sniper2_InventoryItem_Trap::TrapType>(iType);
}



// match: 0x015D31C0
void Sniper2_ServerEntity_Trap::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    PARENT::WriteToClientCreateStream(xStream);
    xStream << GetOwnerGuid();
    xStream << GetCreationTimeStamp();
}

// match: 0x015D3290
void Sniper2_ServerEntity_Trap::HandleCreateMessage(const Sniper2_Message_CreateTrap &xData)
{
    Asura_Matrix_3x3 xOri;
    xData.GetOrientation().ToMatrix(xOri);
    TeleportTo(xData.GetPosition(), xOri, false);
}


// match: 0x015D3400
void Sniper2_ServerEntity_Trap::Explode()
{
    m_bExploded = true;
    float fTimeStamp = Asura_Timers::GetServerAbsoluteTime();
    unsigned int uParent = m_uOwnerGuid;
    if (m_uAttacker != ASURA_GUID_UNREGISTERED)
    {
        uParent = m_uAttacker;
    }

    if (Sniper2_ServerEntity_PlayerInfo::IsPlayer(uParent) && m_uDamageTicket == 0)
    {
        m_uDamageTicket = Sniper2_MessageBuffer::TakeShotTicket();
    }

    Sniper2_EntityDamage_RequestRadial xDamage(
        GetPosition(),
        m_uRadialDamageTypeHash,
        GetBlueprintHashID(),
        GetGuid(),
        0,
        fTimeStamp,
        m_fDamageNear,
        1.0f,
        GetGuid(),
        m_fNearRange,
        m_fFarRange,
        true,
        false,
        uParent,
        0,
        m_uDamageTicket
    );
    xDamage.Apply();
    SetThisAndClientsAsDestroyed();
}




// match: 0x015D3630
void Sniper2_ServerEntity_Trap::SetThisAndClientsAsDestroyed()
{
    SetAsDestroyed();
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, sizeof(Sniper2_Message_DestructTrap), 0, NULL);
    if (pxMessage != NULL)
    {
        Sniper2_Message_DestructTrap *pxData = static_cast<Sniper2_Message_DestructTrap *>(pxMessage->GetData());
        pxData->SetShouldClientMakeExplosion(m_bExploded);
        pxMessage->UseGuaranteedDelivery();
        Send(pxMessage, 2);
    }
}


// match: 0x015D3770
Sniper2_ServerEntity_Trap *Sniper2_ServerEntity_Trap::Create(const Asura_Message *pxMsg)
{
    if (pxMsg != NULL)
    {
        return Create(static_cast<const Sniper2_Message_CreateTrap *>(pxMsg->GetData()), pxMsg->GetFromGuid());
    }
    else
    {
        return NULL;
    }
}
// match: 0x015D37E0
Sniper2_ServerEntity_Trap *Sniper2_ServerEntity_Trap::Create(const Sniper2_Message_CreateTrap *pxData, const unsigned int uOwnerGuid)
{
    Sniper2_ServerEntity_Trap *pxServer = Sniper2_InventoryItem_Trap::CreateTrapFromMessage(pxData, uOwnerGuid);
    pxServer->InitFromBlueprint();
    pxServer->MakeCreateMessage(ASURA_GUID_UNREGISTERED, true);
    return pxServer;
}





// match: 0x015D38A0
Asura_Entity *Sniper2_ServerEntity_Trap::CreateForChunkRead(unsigned int uGuid)
{
    return new Sniper2_ServerEntity_Trap(SNIPER2_ENTITYCLASS_TRAP, uGuid, ASURA_GUID_UNREGISTERED);
}

// match: 0x015D39B0
bool Sniper2_ServerEntity_Trap::LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData) const {
    if (!m_bCanBeShot)
    {
        return false;
    }
    else
    {
        Asura_Collision_Box xVolumeBox(m_xBoomBox);
        if (!xVolumeBox.LOSTest(GetPosition(), GetOrientation(), pxInputData, pxOutputData))
        {
            return false;
        }
        else
        {
            return true;
        }
    }
}
// match: 0x015D3B60
bool Sniper2_ServerEntity_Trap::VolumeOverlapsTrigger(const Asura_Bounding_Box &xBox) const
{
    if (!m_bCanBeShot)
    {
        return false;
    }
    else
    {
        Asura_Bounding_Box xTestBox = m_xBoomBox;
        xTestBox.Displace(GetPosition());
        return xTestBox.Intersects(xBox);
    }
}
