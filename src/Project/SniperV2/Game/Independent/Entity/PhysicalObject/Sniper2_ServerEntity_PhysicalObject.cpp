#include "Sniper2_ServerEntity_PhysicalObject.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "AnimTemplates/AxonSniper2_GS2_AnimTemplates.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Entity/Sniper2_Entity_Property.h"
#include "Entity/Container/Sniper2_ServerEntity_Container.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEntity.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestVictim.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Entity/SNIPER2_ENTITY_EVENT.h"
#include "Entity/Triggers/Sniper2_ServerEntity_MultiDamageVolume.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Message_Data.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Rendering/Asura_Project_Skin_Elements.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Camera/Sniper2_Bullet_Camera.h"















// data: 0x01E6421C
Asura_Hashed_List<Sniper2_ServerEntity_PhysicalObject> Sniper2_ServerEntity_PhysicalObject::s_xList(5, false);
// match: 0x0153C6E0
Sniper2_ServerEntity_PhysicalObject::Sniper2_ServerEntity_PhysicalObject(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , Asura_ServerEntity_PhysicalObject(usClassification, uGuid)
    , m_xLinVelocity(Asura_Maths::ZeroVector3)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xOrientation(Asura_Maths::IdentityMatrix3x3)
    , m_uOwnerGuid(ASURA_GUID_UNREGISTERED)
    , m_uCFXHash(0)
    , m_uSurfaceTypeHash(0)
    , m_uAllegianceBPHashID(uSNIPER2_BP_NAME_NEUTRAL)
    , m_uLastAttacker(ASURA_GUID_UNREGISTERED)
    , m_uBulletCamBlueprintOverride(0)
    , m_bIsTagged(false)
    , m_uFlags(0)
    , m_fDamageTime(0.0f)
    , m_fDamageRate(0.0f)
    , m_uTimedAttackerGuid(ASURA_GUID_UNREGISTERED)
{
    m_bIgnoreForSurfaceReorientation = true;

    SetBlueprintTypeHashID(uSNIPER2_BLUEPRINT_TYPE_PHYSICAL_OBJECT);

    s_xList.AddToList(this, true);
}
// match: 0x0153CD80
Sniper2_ServerEntity_PhysicalObject::~Sniper2_ServerEntity_PhysicalObject()
{
    s_xList.RemoveFromList(this);
}
// match: 0x0153CE70
void Sniper2_ServerEntity_PhysicalObject::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(CURRENT_CHUNK_VERSION);

    PARENT_ASURA::WriteToChunkStream(xStream);


    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xWriteBitfieldWrapper(m_uFlags);
    xWriteBitfieldWrapper.Add(m_bResetNoCollFlagOnUnhide, 1);
    xWriteBitfieldWrapper.Add(m_bIgnoreForSurfaceReorientation, 1);
    xStream << xWriteBitfieldWrapper;

    xStream << m_uCFXHash;
    xStream << m_uSurfaceTypeHash;
    xStream << m_uAllegianceBPHashID;

    xStream << m_uBulletCamBlueprintOverride;

    xStream << m_uLastAttacker;

    xStream << m_bIsTagged;
}

// match: 0x0153D000
void Sniper2_ServerEntity_PhysicalObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT_ASURA::ReadFromChunkStream(xStream);

    if (uVersion == 7 || uVersion == CURRENT_CHUNK_VERSION)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
        xStream >> xReadBitfieldWrapper;

        xStream >> m_uCFXHash;
        xStream >> m_uSurfaceTypeHash;
        xStream >> m_uAllegianceBPHashID;

        xStream >> m_uBulletCamBlueprintOverride;

        xStream >> m_uLastAttacker;

        xStream >> m_bIsTagged;

        SetIgnoreForSurfaceReorientation(m_bIgnoreForSurfaceReorientation);

        if (uVersion == 7)
        {



            if (m_uLastAttacker != ASURA_GUID_UNREGISTERED && m_uBulletCamBlueprintOverride == ASURA_GUID_UNREGISTERED)
            {
                m_uBulletCamBlueprintOverride = m_uLastAttacker;
            }
            m_uLastAttacker = ASURA_GUID_UNREGISTERED;
        }
    }
    else if (uVersion == 6)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
        xStream >> xReadBitfieldWrapper;

        xStream >> m_uCFXHash;
        xStream >> m_uSurfaceTypeHash;
        xStream >> m_uAllegianceBPHashID;

        xStream >> m_uBulletCamBlueprintOverride;

        xStream >> m_bIsTagged;

        SetIgnoreForSurfaceReorientation(m_bIgnoreForSurfaceReorientation);
    }
    else if (uVersion == 5)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
        xStream >> xReadBitfieldWrapper;

        xStream >> m_uCFXHash;
        xStream >> m_uSurfaceTypeHash;
        xStream >> m_uAllegianceBPHashID;

        xStream >> m_uBulletCamBlueprintOverride;

        SetIgnoreForSurfaceReorientation(m_bIgnoreForSurfaceReorientation);
    }
    else if (uVersion == 3 || uVersion == 4)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
        xStream >> xReadBitfieldWrapper;
        if (uVersion == 3)
        {


            bool bResetNoCollFlagOnUnhide = m_bResetNoCollFlagOnUnhide;
            bool bIgnoreForSurfaceReorientation = m_bIgnoreForSurfaceReorientation;
            m_uFlags = 0;
            m_bResetNoCollFlagOnUnhide = bResetNoCollFlagOnUnhide;
            m_bIgnoreForSurfaceReorientation = bIgnoreForSurfaceReorientation;
        }

        xStream >> m_uCFXHash;
        xStream >> m_uSurfaceTypeHash;
        xStream >> m_uAllegianceBPHashID;

        SetIgnoreForSurfaceReorientation(m_bIgnoreForSurfaceReorientation);
    }
    else if (uVersion == 2)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
        xStream >> xReadBitfieldWrapper;

        xStream >> m_uCFXHash;
        xStream >> m_uSurfaceTypeHash;

        SetIgnoreForSurfaceReorientation(m_bIgnoreForSurfaceReorientation);
    }
    else if (uVersion == 1)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
        xStream >> xReadBitfieldWrapper;

        SetIgnoreForSurfaceReorientation(m_bIgnoreForSurfaceReorientation);
    }
    else if (uVersion == 0)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(m_uFlags);
        xStream >> xReadBitfieldWrapper;

        SetIgnoreForSurfaceReorientation(true);
    }
    else
    {
        ASURA_ASSERTF(false, "Sniper2_ServerEntity_PhysicalObject::ReadFromChunkStream - unsupported chunk version (%u)", uVersion);
    }
}
// match: 0x0153D6C0
void Sniper2_ServerEntity_PhysicalObject::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{

    Asura_Message_PhysicalObject_ClientUpdate xPhysicalObjectClientUpdate;
    xPhysicalObjectClientUpdate.FillPhysical(this);

    xStream << xPhysicalObjectClientUpdate.m_xOrientation;
    xStream << xPhysicalObjectClientUpdate.m_xPosition;
    xStream << xPhysicalObjectClientUpdate.m_fHealth;

    for (int i = 0; i < 3; i++)
    {
        xStream << xPhysicalObjectClientUpdate.m_auSkinID[i];
    }

    xStream << xPhysicalObjectClientUpdate.m_uAnimID;
    xStream << xPhysicalObjectClientUpdate.m_iAnimFlags;
    xStream << xPhysicalObjectClientUpdate.m_fAnimTimer;
    xStream << xPhysicalObjectClientUpdate.m_fAnimEndTime;

    xStream << xPhysicalObjectClientUpdate.m_uPhysicalObjectFlags;

    xStream << xPhysicalObjectClientUpdate.m_uParentGuid;
    xStream << xPhysicalObjectClientUpdate.m_uParentMarkerHashID;
    xStream << xPhysicalObjectClientUpdate.m_uBlueprintHashID;
    xStream << xPhysicalObjectClientUpdate.m_sTextureAnimSpeed;
    xStream << xPhysicalObjectClientUpdate.m_ucTextureAnimSequence;



    xStream << GetBlueprintTypeHashID();

    xStream << static_cast<bool>(m_bIgnoreForSurfaceReorientation);

    xStream << IsDestructible();

    xStream << m_uCFXHash;
    xStream << m_uSurfaceTypeHash;
    xStream << m_uAllegianceBPHashID;

    bool bHasBrain = false;

    if (GetBrain() != NULL)
    {
        bHasBrain = true;
    }

    xStream << bHasBrain;

    xStream << m_uBulletCamBlueprintOverride;

    xStream << m_bIsTagged;
}
// match: 0x0153DA50
bool Sniper2_ServerEntity_PhysicalObject::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID())
    {
    case ASURA_MSG_HIDE:
    {
        PARENT_ASURA::HandleMessage(pxMsg);


        m_bResetNoCollFlagOnUnhide = !IsPhysicsObjectIgnored();
        SetIgnoreForPhysicsFlag(true);

        return true;
    }

    case ASURA_MSG_UNHIDE:
    {
        PARENT_ASURA::HandleMessage(pxMsg);


        if (m_bResetNoCollFlagOnUnhide)
        {
            SetIgnoreForPhysicsFlag(false);
        }

        return true;
    }

    case ASURA_MSG_COLLISIONSON:
    case ASURA_MSG_COLLISIONSOFF:
    {
        PARENT_ASURA::HandleMessage(pxMsg);


        Asura_Network::Forward(pxMsg, 2, GetGuid(), true, true);

        return true;
    }

    case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_VICTIM:
    case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_VICTIM_COMPRESSED:
    {
        Sniper2_EntityDamage_RequestVictim xDamage;
        Sniper2_Message_EntityDamage_RequestVictim::Receive(xDamage, pxMsg->GetData());
        xDamage.Apply();
        return true;
    }

    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY_COMPRESSED:
    {
        Asura_Network::Forward(pxMsg, 2, GetGuid(), false, true);
        return true;
    }

    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT_COMPRESSED:
    {
        Asura_Network::Forward(pxMsg, 8, GetGuid(), false, true);
        return true;
    }
    case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM:
    case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM_INSTANT:
    case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM:
    case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM_INSTANT:
    case SNIPER2_MSGID_INVENTORY_COLLECT_ITEM:
    case SNIPER2_MSGID_INVENTORY_REMOVE_ITEM:
    {
        if (GetInventorySystem() != NULL)
        {
            GetInventorySystem()->HandleMessage(pxMsg);
        }
        Asura_Network::Forward(pxMsg, 2, GetGuid(), false, true);
        return true;
    }
    case SNIPER2_MSGID_PHYSICALOBJECT_SETHEALTH:
    {
        const Sniper2_Message_PhysicalObject_SetHealth *const pxData = static_cast<const Sniper2_Message_PhysicalObject_SetHealth *>(pxMsg->GetData());
        if (pxData != NULL)
        {
            pxData->ApplyToEntity(*this);
        }
        return true;
    }
    case SNIPER2_MSGID_AUTO_TAG:
    {
        if (IsEntityActive() && !IsPlayer() && !IsDead() && !HasBeenTagged())
        {

            Asura_Message *pxTagMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_TAGGED, sizeof(Sniper2_Message_Tag_Complete), 0, NULL);
            if (pxTagMsg != NULL)
            {
                Sniper2_Message_Tag_Complete *pxMsgData = static_cast<Sniper2_Message_Tag_Complete *>(pxTagMsg->GetData());
                pxMsgData->SetTagGuid(GetGuid());
                pxMsgData->SetOwnerGuid(ASURA_GUID_UNREGISTERED);
                pxMsgData->SetIsNewTag(true);
                pxMsgData->SetTaggedByPlayer(false);
                pxMsgData->SetAsEnvironmentTag(false);

                pxTagMsg->SetToGuid(0);
                pxTagMsg->SetFromGuid(GetGuid());

                Asura_Network::Send(pxTagMsg, true, true);
            }
        }

        return true;
    }
    case SNIPER2_MSGID_TAGGED:
    {
        const Sniper2_Message_Tag_Complete *pxData = static_cast<const Sniper2_Message_Tag_Complete *>(pxMsg->GetData());

        if (pxData != NULL)
        {
            if (pxData->IsNewTag())
            {
                if (!HasBeenTagged())
                {
                    SendMessagesForEvent(SNIPER2_ENTITY_EVENT_ONTAGGED);
                    SetIsTagged(true);
                }
            }
            else
            {
                SetIsTagged(false);
            }
        }

        return true;
    }


    case SNIPER2_MSGID_SET_BULLETCAM_OVERRIDE_BLUEPRINT:
    {
        const Sniper2_Message_SetBulletCamOverrideBlueprint *pxData = static_cast<const Sniper2_Message_SetBulletCamOverrideBlueprint *>(pxMsg->GetData());

        m_uBulletCamBlueprintOverride = pxData->GetOverrideBlueprint();

        Asura_Network::Forward(pxMsg, 2, GetGuid(), true, true);

        return true;
    }


    default:
        return PARENT_ASURA::HandleMessage(pxMsg);
    }



}

// match: 0x0153E4E0
bool Sniper2_ServerEntity_PhysicalObject::GetBoundingSphere(Asura_Vector_3 &xBSCentre, float &fBSRadius) const
{
    const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(GetGuid(), true);


    const Asura_Animation *pxAnimation = (pxClient == NULL) ? NULL : pxClient->GetSkinInstance().GetAnimation();

    if (!pxAnimation)
    {
        const Asura_Bounding_Box *pxBB = GetBB();


        if (pxBB == NULL)
        {
            return false;
        }
        else
        {
            const Asura_Vector_3 &xPosition = GetPosition();
            const Asura_Matrix_3x3 &xOrientation = GetOrientation();

            fBSRadius = pxBB->CalculateRadius();
            xBSCentre = pxBB->CalculateCentre() * xOrientation + xPosition;
            return true;
        }
    }
    else
    {
        xBSCentre = pxAnimation->GetBoundingSphereCentre();
        fBSRadius = pxAnimation->GetCoarseBoundingSphereRadius();
        return fBSRadius >= 0.0f;
    }
}


// match: 0x0153E720
bool Sniper2_ServerEntity_PhysicalObject::GetObjectSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const
{
    const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(GetGuid(), true);

    return pxClient && pxClient->GetObjectSpaceMarkerPoint(uMarkerPointHash, pxPosition, pxOrientation);
}


// match: 0x0153E7E0
bool Sniper2_ServerEntity_PhysicalObject::GetWorldSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const
{
    const Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(GetGuid(), true);

    return pxClient && pxClient->GetWorldSpaceMarkerPoint(uMarkerPointHash, pxPosition, pxOrientation);
}
// match: 0x0153E8A0
void Sniper2_ServerEntity_PhysicalObject::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();





    WriteToClientCreateStream(xStream);

    unsigned int uSize = xStream.GetPosition();

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTCREATE, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL)
    {
        pxMessage->SetToGuid(2);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed)
        {
            pxMessage->UseGuaranteedDelivery();
        }

        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}
// match: 0x0153E9F0
void Sniper2_ServerEntity_PhysicalObject::MakeCreateMessage()
{
    if (IsADeadBody() && Sniper2_Settings::IsMultiPlayer())
    {
        return;
    }

    Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();





    WriteToClientCreateStream(xStream);

    unsigned int uSize = xStream.GetPosition();

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTCREATE, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL)
    {
        pxMessage->SetToGuid(2);
        pxMessage->SetFromGuid(GetGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x0153EB50
void Sniper2_ServerEntity_PhysicalObject::OnEntityActivate()
{
    Asura_Entity_Server::OnEntityActivate();


    if (m_pxDynamicObject != NULL)
    {
        const bool bIgnoreForPhysics = HasIgnoreForPhysicsFlag();
        const bool bMergedWithEnv = IsMergedWithEnvironment();

        m_pxDynamicObject->SetIgnore(bIgnoreForPhysics);

        if (!bIgnoreForPhysics)
        {
            m_pxDynamicObject->SetIgnore(bMergedWithEnv);
        }
    }
}
// match: 0x0153EC50
void Sniper2_ServerEntity_PhysicalObject::OnEntityDeactivate()
{
    Asura_Entity_Server::OnEntityDeactivate();


    if (m_pxDynamicObject != NULL)
    {
        const bool bIgnoreForPhysics = HasIgnoreForPhysicsFlag();
        const bool bMergedWithEnv = IsMergedWithEnvironment();

        m_pxDynamicObject->SetIgnore(!bIgnoreForPhysics);

        if (bIgnoreForPhysics)
        {
            m_pxDynamicObject->SetIgnore(!bMergedWithEnv);
        }
    }
}
// match: 0x0153ED70
void Sniper2_ServerEntity_PhysicalObject::OnOutOfWorld()
{
    SendOnDestructionMessages();
    SetThisAndClientsAsDestroyed();
}
// match: 0x0153EE10
void Sniper2_ServerEntity_PhysicalObject::Update()
{
    PARENT_ASURA::Update();


    if (m_pxDynamicObject != NULL && m_pxDynamicObject->GetType() != ASURA_PHYSICS_OBJECT_STATIC && !m_pxDynamicObject->IsAsleep())
    {
        bool bOutOfWorld = false;
        if (GetPosition().y > Sniper2_Settings::s_fPhysicsObjectOutOfWorldKillCoordMP_Y)
        {
            bOutOfWorld = true;
        }

















        if (bOutOfWorld)
        {
            OnOutOfWorld();
        }
    }


    if (m_fDamageTime > 0.0f && m_fDamageRate > 0.0f)
    {
        TakeDamage(m_fDamageRate * Asura_Timers::GetGameTimeSlice());
    }

    m_fDamageTime = Asura_Maths::Max(0.0f, m_fDamageTime - Asura_Timers::GetGameTimeSlice());

    if (m_fDamageTime <= 0.0f)
    {
        m_fDamageRate = 0.0f;
        m_uTimedAttackerGuid = ASURA_GUID_UNREGISTERED;
    }
}
// match: 0x0153F0A0
void Sniper2_ServerEntity_PhysicalObject::MakeDead()
{

    PARENT_ASURA::MakeDead();


    if (m_pxDynamicObject != NULL)
    {
        m_xPosition = m_pxDynamicObject->GetPosition();
        m_xOrientation = m_pxDynamicObject->GetOrientation();
    }
}

// match: 0x0153F190
void Sniper2_ServerEntity_PhysicalObject::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{

    if (IsEntityActive() && ShouldTakeDamage(xDamage))
    {
        bool bWasDead = IsDead();
        const float fImpulseStrength = xDamage.GetImpulseStrength();

        Asura_Vector_3 xDirection;
        Asura_Vector_3 xNormal;
        Asura_Vector_3 xPointOfImpact;

        xDamage.GetDirection(xDirection);
        xDamage.GetNormal(xNormal);
        xDamage.GetPointOfImpact(xPointOfImpact);


        const unsigned int uDamageTypeHash = xDamage.GetDamageType();
        const unsigned int uVictimGuid = GetGuid();
        const float fOldHealth = GetHealth();
        float fNewHealth = fOldHealth;
        float fAdjustedDamage = 0.0f;
        bool bSendMessage = true;
        unsigned int uDestroyedSkinElements = 0;
        unsigned int uGibbedSkinElements = 0;

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());


        if (IsDamageable()
            && !(IsPlayer() && Sniper2_Cheat_System::IsCheatActive(uSNIPER2_CHEAT_PLAYER_DAMAGE_IMMUNITY))
            && !(IsAIActor() && Sniper2_Cheat_System::IsCheatActive(uSNIPER2_CHEAT_AI_DAMAGE_IMMUNITY))
            && !(IsPlayer() && Sniper2_Game_Core::IsBulletCamActive()))
        {

            if (pxActor == NULL || !pxActor->IsIncapacitated())
            {
                m_uLastAttacker = xDamage.GetParentGuid();
                if (m_uLastAttacker == ASURA_GUID_UNREGISTERED)
                {
                    m_uLastAttacker = xDamage.GetAttackerGuid();
                }
            }
            fAdjustedDamage = xDamage.GetInitialDamage();

            unsigned int uAttacker = xDamage.GetAttackerGuid();

            if (xDamage.GetParentGuid() != ASURA_GUID_UNREGISTERED)
            {
                uAttacker = xDamage.GetParentGuid();
            }


            bool bIsInstantDeathVol = false;
            Sniper2_ServerEntity_MultiDamageVolume *pxSource = Sniper2_ServerEntity_MultiDamageVolume::FindEntity(uAttacker);
            if (pxSource != NULL && pxSource->IsInstantDeathVolume())
            {
                bIsInstantDeathVol = true;
            }

            bool bIsFatal = bForceFatal || bIsInstantDeathVol || fAdjustedDamage >= fOldHealth;

            if (!bIsInstantDeathVol && pxActor != NULL && pxActor->IsImmuneToRegularDamage())
            {



                fAdjustedDamage = 0.0f;
                bIsFatal = false;
            }


            if (bIsFatal)
            {
                fAdjustedDamage = fOldHealth;


                if (!Sniper2_Settings::IsMultiPlayer() || !IsPlayer())
                {
                    BeforeDeath(uAttacker);
                }

                if (!bIsInstantDeathVol && pxActor != NULL)
                {
                    if (!pxActor->IsIncapacitated())
                    {

                        if (Sniper2_Settings::IsCoop() && pxActor->IsPlayer())
                        {

                            fAdjustedDamage = fOldHealth - 0.1f;


                            pxActor->SetStance(SNIPER2_INCAPACITATED, NULL, false);
                            pxActor->SetIncapacitatedTimer();
                            pxActor->SetToIncapacitatedCollisionGroup();


                            Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAYER_INCAPACITATED, sizeof(Sniper2_Message_Incapacitated), 0, NULL);
                            if (pxMessage != NULL)
                            {
                                Sniper2_Message_Incapacitated *pxData = static_cast<Sniper2_Message_Incapacitated *>(pxMessage->GetData());
                                pxData->m_bIsIncapacitated = true;

                                pxMessage->SetFromGuid(GetGuid());
                                pxMessage->SetToGuid(2);
                                pxMessage->UseGuaranteedDelivery();
                                Asura_Network::Send(pxMessage, true, true);
                            }
                        }
                        else if (!pxActor->IsPlayer() && !pxActor->IsAISniper() && xDamage.GetGutshot() && !xDamage.GetBulletCamDeath())
                        {
                            const bool bHeadShot = xDamage.GetHeadshot();
                            const bool bProbAIBecomeIncapacitated = Asura_Random::GetFloat(0.0f, 100.0f) <= pxActor->GetAIBecomeIncapacitatedProbability();

                            const bool bAIBecomeIncapacitated = bProbAIBecomeIncapacitated && !bHeadShot && !pxActor->IsMounted() && !xDamage.GetIsSilent() && (GetBrain() == NULL || !GetBrain()->IsOnGamescene());
                            const bool bHasEnoughTimePassed = Sniper2_Game_Core::GetTimeSinceAIIncapacitated() > pxActor->GetMinDelayBeforeNewAIIncapacitated();

                            Asura_Vector_3 xIncapTargetPos(0.0f, 0.0f, 0.0f);

                            if (bAIBecomeIncapacitated && bHasEnoughTimePassed && Sniper2_Actor_MoveTestsHandler::CanAIGoIncapacitated(pxActor, xIncapTargetPos))
                            {


                                const Asura_Blueprint *pxDamageBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_DAMAGETYPE, uDamageTypeHash);

                                if (pxDamageBlueprint != NULL)
                                {
                                    if (pxDamageBlueprint->GetParameterAsBool(uSNIPER2_BP_PARAM_CAN_INCAPACITATE, false))
                                    {

                                        fAdjustedDamage -= 5.0f;


                                        pxActor->SetStance(SNIPER2_INCAPACITATED, &xIncapTargetPos, false);
                                        pxActor->SetIncapacitatedTimer();

                                        Sniper2_Game_Core::ResetAIIncapacitationTimer();
                                    }
                                }
                            }
                        }
                    }
                }
            }


            if (fAdjustedDamage > 0.0f)
            {
                TakeDamage(fAdjustedDamage);
                fNewHealth = GetHealth();
            }

            if (!bIsFatal)
            {
                RegisterDamageAsKnowledge(xDamage.GetAttackerGuid(), fAdjustedDamage, xDamage.GetDamageType());
            }
        }
        else
        {
            fAdjustedDamage = 0.0f;
        }


        if (bSendMessage)
        {


            unsigned int uAttackerGuid = xDamage.GetAttackerGuid();
            unsigned int uParentGuid = xDamage.GetParentGuid();
            if (pxActor != NULL && pxActor->IsIncapacitated())
            {
                uAttackerGuid = m_uLastAttacker;
                uParentGuid = ASURA_GUID_UNREGISTERED;
            }























            Sniper2_EntityDamage_ApplyToEntity xNewDamage(uDamageTypeHash, xDamage.GetWeaponBPHash(), fAdjustedDamage, uAttackerGuid, xDamage.GetTimeStamp(), xPointOfImpact, xDirection, xNormal, uVictimGuid, fNewHealth, fAdjustedDamage, xDamage.GetSurfaceHash(), xDamage.GetCollisionType(), fImpulseStrength, xDamage.GetIsSilent(), xDamage.GetBoneID(), uDestroyedSkinElements, uGibbedSkinElements, uParentGuid, xDamage.GetAttachmentID(), xDamage.GetScoped(), xDamage.GetHeadshot(), xDamage.GetPFXAttachBoneID(), xDamage.GetDamageTicket());


            SendDamageMessageToClient(xNewDamage);

            if (m_pxDynamicObject != NULL && m_pxDynamicObject->IsAsleep())
            {
                m_pxDynamicObject->WakeUp();
            }

            OnApplyDamage(xNewDamage);
        }


        if (m_pxDynamicObject != NULL)
        {



            xDirection.Normalise();

            Asura_Vector_3 xImpulse = xDirection * fImpulseStrength;

            m_pxDynamicObject->ApplyImpulse(xImpulse, xPointOfImpact, false);
        }


        if (!bWasDead && IsDead())
        {
            ScoreKill(xDamage);
        }
    }
}
// match: 0x01540960
void Sniper2_ServerEntity_PhysicalObject::ScoreKill(const Sniper2_EntityDamage_RequestVictim &xDamage)
{

    const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_DLC_INVENTORY, xDamage.GetWeaponBPHash());
    if (pxWeaponBP != NULL)
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_KILLSCORE, sizeof(Sniper2_Message_KillScore), 0, NULL);
        if (pxMessage != NULL)
        {
            Sniper2_Message_KillScore *pxData = static_cast<Sniper2_Message_KillScore *>(pxMessage->GetData());
            pxData->m_uShotTicket = xDamage.GetDamageTicket();
            pxData->m_bIsScoped = xDamage.GetScoped();
            pxData->m_fScore = 0.0f;
            if (GetBlueprint())
            {
                pxData->m_fScore = GetBlueprint()->GetParameterAsFloat(uSNIPER2_BP_PARAM_SCORE, 0.0f);
            }
            pxData->m_fScore *= pxWeaponBP->GetParameterAsFloat(uSNIPER2_BLUEPRINT_PARAM_SCORE_MULTIPLIER, 1.0f);
            pxData->m_fScore *= Sniper2_InventoryWeapon_RangedWeapon::GetScoreMultiplierForDifficulty();
            pxData->m_uKills = 1;
            pxMessage->UseGuaranteedDelivery();
            unsigned int uAttacker = xDamage.GetAttackerGuid();
            if (xDamage.GetParentGuid() != ASURA_GUID_UNREGISTERED)
            {
                uAttacker = xDamage.GetParentGuid();
            }
            pxMessage->SetToGuid(uAttacker);

            Asura_Network::Send(pxMessage, true, true);
        }
    }
}

// match: 0x01540B40
void Sniper2_ServerEntity_PhysicalObject::SendDamageMessageToClient(const Sniper2_EntityDamage_ApplyToEntity &xDamage)
{
    Sniper2_Message_EntityDamage_ApplyToEntity::Send(xDamage, GetGuid(), 2);
}



// match: 0x01540BC0
void Sniper2_ServerEntity_PhysicalObject::OnApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid)
{

    const Asura_Blueprint *pxDamageBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_DAMAGETYPE, xImpulseData.GetDamageTypeBPHash());


    if (pxDamageBlueprint != NULL && pxDamageBlueprint->GetParameterAsBool(uSNIPER2_BP_PARAM_APPLY_IMPULSE_TO_DAMAGED_BODY_PART_ONLY, false))
    {



        Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(GetGuid(), true);
        if (pxClient != NULL)
        {
            Asura_Animation *pxAnim = pxClient->GetAnimation();
            if (pxAnim != NULL)
            {

                Asura_AnimationAttachment_ClientContainerInstance *pxBestAttachment = NULL;
                float fBestOffsetSquared = LargeFloat;
                for (unsigned int u = 0; u < uSNIPER2_MAX_DAMAGED_BODY_PARTS; u++)
                {

                    Asura_AnimationAttachment *pxAttachment = pxAnim->GetAttachmentByID(uSNIPER2_DAMAGED_BODY_PART_CONTAINER_FIRST_ATTACHMENT_ID + u);

                    if (pxAttachment != NULL && pxAttachment->GetClassHash() == Asura_AnimationAttachment_ClientContainerInstance::GetStaticClassHash())
                    {
                        Asura_Vector_3 xPosition;
                        pxAttachment->GetWorldRelativePosition(&xPosition, NULL);
                        float fOffsetSquared = (xPosition - xSourcePos).MagnitudeSquared();
                        if (fOffsetSquared < fBestOffsetSquared)
                        {

                            pxBestAttachment = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(pxAttachment);
                            fBestOffsetSquared = fOffsetSquared;
                        }
                    }
                }

                if (pxBestAttachment != NULL)
                {

                    pxBestAttachment->ApplyLinearImpulseFromMsg(xSourcePos, Asura_Maths::ZeroVector3, xOffsetFromCentreOfMass, xImpulseData, -1);
                }
            }
        }
    }
    else
    {

        Asura_Vector_3 xHitLocation;
        float fRadius;
        if (GetExplosionHitPosition(xHitLocation, fRadius))
        {
            Asura_Vector_3 xDir = xHitLocation - xSourcePos;
            if (xDir.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f))
            {
                xDir.y = -1.0f;
            }
            const float fDist = xDir.Normalise();
            const float fDamage = xImpulseData.CalculateDamagePower(fDist);
            const float fImpulse = xImpulseData.CalculateImpulsePower(fDist);


            Sniper2_EntityDamage_RequestVictim xDamage(xImpulseData.GetDamageTypeBPHash(), 0, fDamage, ASURA_GUID_UNREGISTERED, 0, Asura_Timers::GetServerAbsoluteTime(), GetGuid(), xHitLocation, xDir, -xDir, 0, 0, false, fImpulse, -1, ASURA_GUID_UNREGISTERED, -1, false, -1, false, false, false, false, 0);

            TakeDamageExtended(xDamage, false, true);
        }
    }
}
// match: 0x01541140
bool Sniper2_ServerEntity_PhysicalObject::GetExplosionHitPosition(Asura_Vector_3 &xLocation, float &fBSRadius) const
{
    return GetBoundingSphere(xLocation, fBSRadius);
}
// match: 0x015411A0
void Sniper2_ServerEntity_PhysicalObject::PostSpawnInitialise(const unsigned int uSpawnController, const unsigned int uSpawnPoint)
{
    PARENT_ASURA::PostSpawnInitialise(uSpawnController, uSpawnPoint);






    if (Sniper2_Settings::IsMultiPlayer() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY)
    {
        int iRemainingEnemies = Sniper2_Multiplayer_Game::GetRemainingHostileAI();

        if (iRemainingEnemies <= Sniper2_Actor_Tagging_System::GetKillTallyAutoTagThreshold() && iRemainingEnemies > 0 && !HasBeenTagged() && IsHostileToPlayer(true))
        {
            SetIsTagged(true);
        }
    }
}

// match: 0x015412F0
void Sniper2_ServerEntity_PhysicalObject::TeleportByStaticMessage(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation)
{
    Asura_Matrix_3x3 xOrientationMatrix;
    xOrientation.ToMatrix(xOrientationMatrix);



    TeleportTo(xPosition, xOrientationMatrix, false);



    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_TELEPORT_FROMSTATICMESSAGE, sizeof(Asura_Message_Teleport), 0, NULL);
    if (pxMessage != NULL)
    {
        Asura_Message_Teleport *pxData = static_cast<Asura_Message_Teleport *>(pxMessage->GetData());
        pxData->SetPosition(xPosition);
        pxData->SetOrientation(xOrientation);

        pxMessage->UseGuaranteedDelivery();
        Send(pxMessage, 2);
    }
}


// match: 0x015414C0
void Sniper2_ServerEntity_PhysicalObject::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients)
{
    PARENT_ASURA::TeleportTo(xPosition, xOrientation, bInformClients);

    m_xPosition = xPosition;
    m_xOrientation = xOrientation;
}
// match: 0x01541570
void Sniper2_ServerEntity_PhysicalObject::SetPosition(const Asura_Vector_3 &xPosition)
{
    PARENT_ASURA::SetPosition(xPosition);

    m_xPreviousPosition = m_xPosition;
    m_xPosition = xPosition;
}
// match: 0x01541620
const Asura_Vector_3 &Sniper2_ServerEntity_PhysicalObject::GetPosition() const
{
    if (m_pxDynamicObject == NULL)
    {
        return m_xPosition;
    }
    else
    {
        return m_pxDynamicObject->GetPosition();
    }
}
// match: 0x015416C0
void Sniper2_ServerEntity_PhysicalObject::SetOrientation(const Asura_Matrix_3x3 &xOrientation)
{
    PARENT_ASURA::SetOrientation(xOrientation);

    m_xOrientation = xOrientation;
}
// match: 0x01541750
const Asura_Matrix_3x3 &Sniper2_ServerEntity_PhysicalObject::GetOrientation() const
{
    if (m_pxDynamicObject == NULL)
    {
        return m_xOrientation;
    }
    else
    {
        return m_pxDynamicObject->GetOrientation();
    }
}
// match: 0x015417F0
void Sniper2_ServerEntity_PhysicalObject::SetLinVelocity(const Asura_Vector_3 &xVelocity)
{
    PARENT_ASURA::SetLinVelocity(xVelocity);

    m_xLinVelocity = xVelocity;
}
// match: 0x01541880
const Asura_Vector_3 &Sniper2_ServerEntity_PhysicalObject::GetVelocity() const
{
    if (m_pxDynamicObject == NULL)
    {
        return m_xLinVelocity;
    }
    else
    {
        return m_pxDynamicObject->GetLinVelocity();
    }
}
// match: 0x01541920
const Asura_Vector_3 Sniper2_ServerEntity_PhysicalObject::GetCentreOfMass() const
{
    Asura_Vector_3 xCoM(Asura_Maths::ZeroVector3);

    ASURA_ASSERTF(m_pxDynamicObject, "Physics object should not be NULL for entity with GUID \"%d\"", GetGuid());

    if (m_pxDynamicObject != NULL && m_pxDynamicObject->GetRigidBodyInstance() != NULL)
    {
        xCoM = m_pxDynamicObject->GetRigidBodyInstance()->GetCentreOfMass();
    }

    return xCoM;
}
// match: 0x01541B10
bool Sniper2_ServerEntity_PhysicalObject::GetAABB(Asura_Bounding_Box &xAABB) const
{
    const Asura_Bounding_Box *pxBB = GetBB();
    if (pxBB != NULL)
    {
        const Asura_OBB xOBB(*pxBB, Asura_AVector3(GetPosition()), Asura_AMatrix3x3(GetOrientation()));
        xOBB.CalculateEnclosingAABB(xAABB);

        return true;
    }
    else
    {
        xAABB.Zero();
    }

    return false;
}
// match: 0x01541DA0
void Sniper2_ServerEntity_PhysicalObject::SetIgnoreForSurfaceReorientation(bool bIgnore)
{
    m_bIgnoreForSurfaceReorientation = bIgnore;

    if (m_pxDynamicObject != NULL)
    {
        if (m_bIgnoreForSurfaceReorientation)
        {
            m_pxDynamicObject->SetPolyFlagsToReturnForActorCollision(m_pxDynamicObject->GetPolyFlagsToReturnForActorCollision() | 0x80);
        }
        else
        {
            m_pxDynamicObject->SetPolyFlagsToReturnForActorCollision(m_pxDynamicObject->GetPolyFlagsToReturnForActorCollision() & ~0x80);
        }
    }
}

// match: 0x01541EC0
bool Sniper2_ServerEntity_PhysicalObject::CanUseForSurfaceReorientation(unsigned int uGuid)
{

    const Sniper2_ServerEntity_PhysicalObject *const pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuid);
    if (pxPhysicalObject != NULL)
    {
        return !pxPhysicalObject->IsIgnoredForSurfaceReorientation();
    }


    const Sniper2_ServerEntity_Container *const pxContainerObject = Sniper2_ServerEntity_Container::FindEntity(uGuid);
    if (pxContainerObject != NULL)
    {
        return !pxContainerObject->IsIgnoredForSurfaceReorientation();
    }


    return Sniper2_ClientEntity_PhysicalObject::CanUseForSurfaceReorientation(uGuid);
}
// match: 0x01542020
void Sniper2_ServerEntity_PhysicalObject::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT_ASURA::InitialiseFromBlueprint(xBlueprint);

    Asura_Value xValue;
    if (xBlueprint.GetParameterValueByHashID(uSNIPER2_BP_PARAM_SURFACETYPE, xValue))
    {
        SetSurfaceTypeHash(xValue.GetHashIDValue());
    }

    if (xBlueprint.GetParameterValueByHashID(uSNIPER2_BP_PARAM_COLLISIONEFFECT, xValue))
    {
        SetCFXHash(xValue.GetHashIDValue());
    }

    if (xBlueprint.GetParameterValueByHashID(uSNIPER2_BP_PARAM_ALLEGIANCE, xValue))
    {

        SetAllegianceBPHashID(xValue.GetHashIDValue());
    }
}
// match: 0x01542200
bool Sniper2_ServerEntity_PhysicalObject::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty)
    {
    case SNIPER2_ENT_PROP_ALLEGIANCE:
    {
        Asura_Blueprint_Reference xAllegianceBPRef;

        xAllegianceBPRef.m_uBPTypeHashID = uSNIPER2_BP_TYPE_ALLEGIANCES;
        xAllegianceBPRef.m_uBPHashID = GetAllegianceBPHashID();
        xValue = xAllegianceBPRef;
        return true;
    }
    case SNIPER2_ENT_PROP_IS_PLAYER:
    {
        xValue = false;
        return true;
    }

    default:
        return PARENT_ASURA::GetProperty(uProperty, xValue, xAdditionalData);
    }
}
// match: 0x01542340
bool Sniper2_ServerEntity_PhysicalObject::LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData) const
{
    if (Sniper2_ClientEntity_PhysicalObject::UseIgnoreForAIVisionFlagInLOSTest())
    {
        if (GetPhysicalObjectFlags() & 0x10000)
        {
            return false;
        }
    }

    return PARENT_ASURA::LOSTest(pxInputData, pxOutputData);
}

// match: 0x01542440
void Sniper2_ServerEntity_PhysicalObject::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT_ASURA::EnumerateProperties(xEnumerator);



    xEnumerator.Enumerate(SNIPER2_ENT_PROP_ALLEGIANCE, Asura_Blueprint_Reference(uSNIPER2_BP_TYPE_ALLEGIANCES, GetAllegianceBPHashID()), 3, 1, "Allegiance", "Its Current Allegiance");




    xEnumerator.Enumerate(SNIPER2_ENT_PROP_IS_PLAYER, false, 3, 1, "Is Player", "Whether the physical object is controlled by a player");
}
