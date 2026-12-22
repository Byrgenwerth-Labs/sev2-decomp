#include "Entity/Container/Sniper2_ServerEntity_Container.h"
#include "AI/Asura_AI_Navigation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEntity.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Object.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"

















// data: 0x01E64EA0
Asura_ContainerRegisterServerEntity<Sniper2_ServerEntity_Container> xRegisterSniper2ServerEntity(true);













// match: 0x01601EA0
// Sniper2_ServerEntity_Container::Sniper2_ServerEntity_Container
Sniper2_ServerEntity_Container::Sniper2_ServerEntity_Container(unsigned int uGuid)
    : PARENT(uGuid), m_iBottleIndex(-1), m_bSaveToChunk(true), m_uLastDamageParent(ASURA_GUID_UNREGISTERED), m_uLastDamageTicket(0u), m_uLastDamageType(0u), m_uProjectFlags(0u)
{
    m_bIgnoreForSurfaceReorientation = true;
}
// match: 0x01602070
Sniper2_ServerEntity_Container::~Sniper2_ServerEntity_Container()
{
}



// match: 0x016020D0
// Sniper2_ServerEntity_Container::ReadFromChunkStream
void Sniper2_ServerEntity_Container::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    if (xStream.PeekInt() < 1000)
    {

        PARENT::ReadFromChunkStream(xStream);
        return;
    }



    xStream >> iVersion;
    if ((iVersion < 1000) || (iVersion > 1003))
    {
        ASURA_ASSERTF(0, "Unknown chunk version %d for container entity", iVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);


    if (iVersion == 1000)
    {
        m_bIgnoreForSurfaceReorientation = true;
    }

    if (iVersion >= 1001)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uProjectFlags);
        xStream >> xFlagsBitfield;
    }

    if (iVersion >= 1002)
    {
        xStream >> m_iBottleIndex;
    }
}



// match: 0x016022E0
// Sniper2_ServerEntity_Container::WriteToChunkStream
void Sniper2_ServerEntity_Container::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1003;

    PARENT::WriteToChunkStream(xStream);


    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uProjectFlags);
    xFlagsBitfield.Add(m_bIgnoreForSurfaceReorientation, 1);
    xFlagsBitfield.Add(m_bLastDamageChangedState, 1);
    xFlagsBitfield.Add(m_bUseForNearMiss, 1);
    xFlagsBitfield.Add(m_bUseForMoves, 1);
    xFlagsBitfield.Add(m_bUseForCover, 1);
    xStream << xFlagsBitfield;

    xStream << m_iBottleIndex;
}


// match: 0x01602460
// Sniper2_ServerEntity_Container::HandleMessage
bool Sniper2_ServerEntity_Container::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID())
    {
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY_COMPRESSED:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY:

        Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
        return true;
    }





    return PARENT::HandleMessage(pxMessage);
}


// match: 0x01602520
// Sniper2_ServerEntity_Container::Update
void Sniper2_ServerEntity_Container::Update()
{
    PARENT::Update();
}
// match: 0x01602570
void Sniper2_ServerEntity_Container::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();
}



// match: 0x016025C0
// Sniper2_ServerEntity_Container::FillProjectCreateMessageData
void Sniper2_ServerEntity_Container::FillProjectCreateMessageData(void *pData) const
{
    int *piData = static_cast<int *>(pData);
    *piData = m_iBottleIndex;
    char *pcData = static_cast<char *>(pData) + sizeof(int);
    *reinterpret_cast<bool *>(pcData) = (m_bIgnoreForSurfaceReorientation != 0); // RULE-EXCEPTION: R4, a bool store (neg/sbb conversion) through the char *pcData cursor the PDB declares
    pcData += sizeof(bool);
    *reinterpret_cast<bool *>(pcData) = !m_bUseForMoves; // RULE-EXCEPTION: R4, a bool store (neg/sbb conversion) through the char *pcData cursor the PDB declares
    pcData += sizeof(bool);
    *reinterpret_cast<bool *>(pcData) = !m_bUseForCover; // RULE-EXCEPTION: R4, a bool store (neg/sbb conversion) through the char *pcData cursor the PDB declares
}
// match: 0x016026A0
void Sniper2_ServerEntity_Container::SetLastDamage(const Sniper2_EntityDamage_RequestVictim &xDamage)
{
    if (xDamage.GetParentGuid() == ASURA_GUID_UNREGISTERED)
    {
        m_uLastDamageParent = xDamage.GetAttackerGuid();
    }
    else
    {
        m_uLastDamageParent = xDamage.GetParentGuid();
    }
    m_uLastDamageTicket = xDamage.GetDamageTicket();
    m_uLastDamageType = xDamage.GetDamageType();
}
// match: 0x01602760
void Sniper2_ServerEntity_Container::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{

    const unsigned int uUniqueID = xDamage.GetAttachmentID();
    ASURA_ASSERTF((uUniqueID != uASURA_CONTAINER_UNIQUE_ID_INVALID), "Tried to damage container entity (guid %d) but we didn't supply a valid unique ID. This is no longer supported.", GetGuid());

    if (uUniqueID != uASURA_CONTAINER_UNIQUE_ID_INVALID)
    {
        SetLastDamage(xDamage);

        Asura_Vector_3 xKnockBackImpulse(0.0f, 0.0f, 0.0f);
        xDamage.GetDirection(xKnockBackImpulse);
        xKnockBackImpulse.Normalise();
        xKnockBackImpulse *= xDamage.GetImpulseStrength();

        Asura_Vector_3 xKnockBackPosition(0.0f, 0.0f, 0.0f);
        xDamage.GetPointOfImpact(xKnockBackPosition);

        bool bKnockBackIgnoreMass = false;

        Sniper2_Container_ServerFunctor_ApplyDamage xChangeStateFunctor(GetGuid(), xDamage);
        Asura_Container_ApplyDamageInput xInput(xDamage.GetInitialDamage(), xKnockBackPosition);
        Asura_Container_ApplyDamageOutput xOutput;

        ApplyDamage(xOutput, xInput, uUniqueID, true, NULL, NULL, &xChangeStateFunctor);


        if (xOutput.m_bDamageOverrideChanged)
        {
            m_bLastDamageChangedState = true;
            if (m_iBottleIndex >= 0)
            {
                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_TRIGGER_REWARD_EVENT, sizeof(Asura_Message_TriggerRewardEvent), 0, NULL);
                if (pxMessage != NULL)
                {
                    Asura_Message_TriggerRewardEvent *pxData = static_cast<Asura_Message_TriggerRewardEvent *>(pxMessage->GetData());
                    pxData->SetEventHash(0x963521C0);
                    pxData->SetEventData(m_iBottleIndex);
                    pxMessage->UseGuaranteedDelivery();
                    Send(pxMessage, 0u);
                }
            }
        }
        else if (xKnockBackImpulse.MagnitudeSquared() > 0.0f)
        {
            m_bLastDamageChangedState = false;

            ApplyImpulse(uUniqueID, xKnockBackImpulse, xKnockBackPosition, bKnockBackIgnoreMass);
        }


        if (bSendMessageToClient)
        {
            Asura_Vector_3 xDirection;
            Asura_Vector_3 xNormal;
            Asura_Vector_3 xPointOfImpact;

            xDamage.GetDirection(xDirection);
            xDamage.GetNormal(xNormal);
            xDamage.GetPointOfImpact(xPointOfImpact);

            Sniper2_EntityDamage_ApplyToEntity xNewDamage(xDamage.GetDamageType(),
                xDamage.GetWeaponBPHash(),
                xDamage.GetInitialDamage(),
                xDamage.GetAttackerGuid(),
                xDamage.GetTimeStamp(),
                xPointOfImpact,
                xDirection,
                xNormal,
                xDamage.GetEntityToDamage(),
                100.0f,
                xDamage.GetInitialDamage(),
                xDamage.GetSurfaceHash(),
                xDamage.GetCollisionType(),
                xDamage.GetImpulseStrength(),
                xDamage.GetIsSilent(),
                xDamage.GetBoneID(),
                0u,
                0u,
                xDamage.GetParentGuid(),
                xDamage.GetAttachmentID(),
                xDamage.GetScoped(),
                xDamage.GetHeadshot(),
                xDamage.GetPFXAttachBoneID(),
                xDamage.GetDamageTicket());


            Sniper2_Message_EntityDamage_ApplyToEntity::Send(xNewDamage, GetGuid(), 2u);
        }
    }
}

// match: 0x01602FF0
// Sniper2_ServerEntity_Container::ApplyImpulse
void Sniper2_ServerEntity_Container::ApplyImpulse(unsigned int uUniqueID, const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass)
{
    Sniper2_ClientEntity_Container *pxClient = Sniper2_ClientEntity_Container::FindEntity(GetGuid());

    if (pxClient != NULL)
    {
        pxClient->ApplyLinearImpulse(xImpulse, xPosition, uUniqueID, bIgnoreMass, true);
    }
}
// match: 0x01603080
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Container_ServerFunctor_ApplyDamage::Process(Asura_ServerContainerInstance *pxEntry)
{
    if (Asura_Network::IsServer() && pxEntry->GetClassification() == AsuraContainerClass_Mesh)
    {
        const unsigned int uUniqueID = pxEntry->GetUniqueID();
        Sniper2_ClientEntity_Container *pxClient = Sniper2_ClientEntity_Container::FindEntity(m_uGuid);

        Asura_ClientContainerInstance_Mesh *pxContainerMesh = NULL;
        Asura_Physics_Object *pxPhysics = NULL;

        if (pxClient != NULL)
        {
            pxContainerMesh = pxClient->FindFromUniqueID_Mesh(uUniqueID);
        }

        if (pxContainerMesh != NULL)
        {
            pxPhysics = pxContainerMesh->GetPhysicsObject();
        }

        if (pxContainerMesh != NULL && pxPhysics != NULL && pxPhysics->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC)
        {
            float fScaleMin = 0.5f;
            float fScaleMax = 1.5f;
            float fSpread = 0.0f;
            float fPositionBias = 0.25f;

            Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x9643CB29, m_xDamageInfo.GetDamageType());

            if (pxBlueprint != NULL)
            {
                fScaleMin = pxBlueprint->GetParameterAsFloat(0x6694D081, fScaleMin);
                fScaleMax = pxBlueprint->GetParameterAsFloat(0x6694CF93, fScaleMax);
                fSpread = Asura_Maths::DegToRad(pxBlueprint->GetParameterAsFloat(0x420C6D80, fSpread));
                fPositionBias = Asura_Maths::ClampToRange<float>(pxBlueprint->GetParameterAsFloat(0x7F0C5435, fPositionBias), 0.0f, 1.0f);
            }


            fScaleMin = Asura_Maths::Max<float>(0.0f, fScaleMin);
            fScaleMax = Asura_Maths::Max<float>(0.0f, fScaleMax);
            fScaleMin = Asura_Maths::Min<float>(fScaleMin, fScaleMax);

            fSpread = Asura_Maths::ClampToRange<float>(fSpread, 0.0f, Pi * 2.0f);

            Asura_Vector_3 xImpulse(0.0f, 0.0f, 0.0f);
            m_xDamageInfo.GetDirection(xImpulse);
            xImpulse.Normalise();
            xImpulse *= m_xDamageInfo.GetImpulseStrength();


            xImpulse *= Asura_Random::GetFloat(fScaleMin, fScaleMax);


            if (fSpread > 0.0f)
            {

                xImpulse = xImpulse.ChooseRandomDirectionInCone(fSpread * 0.5f, 0.0f) * xImpulse.Magnitude();
            }





            Asura_Vector_3 xCenterOfMass(pxPhysics->GetCentreOfMass());
            Asura_Vector_3 xKnockBackPosition(0.0f, 0.0f, 0.0f);
            m_xDamageInfo.GetPointOfImpact(xKnockBackPosition);
            xKnockBackPosition -= xCenterOfMass;

            Asura_Vector_3 xImpulsePositionOffset(xKnockBackPosition);

            const float fImpulsePositionOffsetMag = xImpulsePositionOffset.Magnitude();

            const Asura_Collision_Object *const pxCollisionObject = pxPhysics->GetCollisionObject();

            if (pxCollisionObject != NULL && fImpulsePositionOffsetMag != 0.0f)
            {
                fPositionBias = Asura_Maths::Min<float>(fPositionBias, pxCollisionObject->GetBoundingRadius() / fImpulsePositionOffsetMag);
            }

            Asura_Vector_3 xImpulsePosition = xCenterOfMass + xImpulsePositionOffset * fPositionBias;

            pxContainerMesh->ApplyImpulse(xImpulse, xImpulsePosition, false);
        }
    }
}


// match: 0x01603880
// Sniper2_ServerEntity_Container::BlockLinkForInstanceProjectFlags
void Sniper2_ServerEntity_Container::BlockLinkForInstanceProjectFlags(const Asura_AI_NavConnection_Index &xNavConnection, const unsigned int uUniqueID, const Asura_Container &xContainer, bool bBlock)
{
    Asura_AI_Navigation_System::MarkConnectionAsBlocked(xNavConnection, bBlock);
}
