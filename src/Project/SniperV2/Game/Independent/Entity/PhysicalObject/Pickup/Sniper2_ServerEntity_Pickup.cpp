#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ServerEntity_Pickup.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_Pickup_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Object.h"
// data: 0x01A35794
static float dbg_fOverLoadTimeout = 3.0f;
template Asura_ResizingMempool Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode, Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool;














// data: 0x01E64908
Asura_Hashed_List<Sniper2_ServerEntity_Pickup> Sniper2_ServerEntity_Pickup::s_xList(5, false);
// data: 0x01E6491C
Asura_Hashed_List<Sniper2_ServerEntity_Pickup> Sniper2_ServerEntity_Pickup::s_xDroppedList(5, false);


// match: 0x015CB2F0
Sniper2_ServerEntity_Pickup::Sniper2_ServerEntity_Pickup(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , Sniper2_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ServerEntity_PickupObject(usClassification, ASURA_GUID_UNREGISTERED)
    , m_uAmmoBlueprintHash(0)
    , m_uItemBlueprintHash(0)
    , m_uWeaponBlueprintHash(0)
    , m_ePickupType(PICKUP_TYPE_UNSET)
    , m_eWeaponType(SNIPER2_WT_UNSET)
    , m_eItemType(PICKUP_ITEM_TYPE_UNSET)
    , m_uQuantity(0)
    , m_iGoldIndex(-1)
    , m_uPickUpSound(0)
    , m_uPickUpSoundDirect(0)
    , m_uInfoPromptTextPage(0)
    , m_uInfoPromptTextID(0)
    , m_bCosmetic(false)
    , m_bDropped(false)
{
    s_xList.AddToList(this, true);
}
// match: 0x015CB590
Sniper2_ServerEntity_Pickup::~Sniper2_ServerEntity_Pickup()
{
    s_xList.RemoveFromList(this);
    s_xDroppedList.RemoveFromListIfPresent(this);
}
// data: 0x01A35798
static unsigned int dvs_uSniperV2_MaxDroppedPickups = 32;







// match: 0x015CB6F0
Sniper2_ServerEntity_Pickup *Sniper2_ServerEntity_Pickup::Create(const unsigned int uGUID, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xAngularImpulse, const unsigned int uPickupBPHash, const int iQuantity, const bool bCosmetic, const bool bPhysics)
{
    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xDD8C4577, uPickupBPHash);
    if (pxBlueprint != NULL) {



        if (!bCosmetic && s_xDroppedList.GetNumEntries() >= static_cast<int>(dvs_uSniperV2_MaxDroppedPickups)) {

            DestroyLowestPriorityPickup();
        }
        Sniper2_ServerEntity_Pickup *pxPickup = new Sniper2_ServerEntity_Pickup(AsuraEntityClass_PickupObject, uGUID);
        if (pxPickup != NULL) {

            pxPickup->SetBlueprintHashID(uPickupBPHash);

            pxPickup->SetAlwaysUpdateClient(true);

            pxPickup->SetPosition(xPosition);
            pxPickup->SetOrientation(xOrientation);

            pxPickup->InitialiseFromBlueprint(*pxBlueprint);

            if (iQuantity >= 0) {

                pxPickup->SetQuantity(iQuantity);
            }
            else {

                unsigned int uMin = pxBlueprint->GetParameterAsUInt(0xD79E6671, 1);
                unsigned int uMax = pxBlueprint->GetParameterAsUInt(0x4446AF1F, 1);
                pxPickup->SetQuantity(Asura_Random::GetIntU(uMin, uMax));
            }

            pxPickup->m_bCosmetic = bCosmetic;
            pxPickup->m_bDropped = true;

            pxPickup->PostLoadInitialise();


            if (pxPickup->m_pxDynamicObject != NULL) {

                pxPickup->m_pxDynamicObject->SetVelocities(xImpulse, xAngularImpulse);
                if (!bPhysics) {

                    pxPickup->m_pxDynamicObject->SetIgnore(true);
                }
            }

            pxPickup->MakeCreateMessage(ASURA_GUID_UNREGISTERED, true);
            if (!bCosmetic) {

                s_xDroppedList.AddToList(pxPickup, true);
            }
        }
        return pxPickup;
    }
    ASURA_ASSERTF(0, "unable to find pickup BP 0x%08x", uPickupBPHash);
    return NULL;
}
// match: 0x015CBB50
void Sniper2_ServerEntity_Pickup::DestroyLowestPriorityPickup()
{
    Sniper2_ServerEntity_Pickup *pxBest = NULL;
    float fBestScore = 0.0f;
    Asura_Hashed_List_It<Sniper2_ServerEntity_Pickup> xIterator(s_xDroppedList, true);
    while (!xIterator.Done()) {

        Sniper2_ServerEntity_Pickup *pxCurrent = xIterator.GetCurrent();

        if (pxCurrent != NULL && !pxCurrent->IsDestructionRequested()) {

            float fAge = Asura_Timers::GetLocalScaledTime() - pxCurrent->m_fCreateTime;
            float fNearest = 200.0f;
            Asura_Hashed_List_It<Sniper2_ServerEntity_PlayerInfo> xPlayerIterator(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
            while (!xPlayerIterator.Done()) {

                Sniper2_ServerEntity_PlayerInfo *pxCurrentPlayer = xPlayerIterator.GetCurrent();
                if (pxCurrentPlayer != NULL) {

                    Sniper2_ServerEntity_Actor *pxPlayerActor = pxCurrentPlayer->GetPuppet();
                    if (pxPlayerActor != NULL) {

                        float fDistance = (pxCurrent->GetPosition() - pxPlayerActor->GetPosition()).Magnitude();
                        if (fNearest > fDistance) {

                            fNearest = fDistance;
                        }
                    }
                }
                xPlayerIterator.Next();
            }
            float fScore = fAge * fNearest;
            if (fScore > fBestScore) {

                pxBest = pxCurrent;
                fBestScore = fScore;
            }
        }
        xIterator.Next();
    }
    if (pxBest != NULL) {

        pxBest->SetThisAndClientsAsDestroyed();
    }
}
// match: 0x015CBEE0
bool Sniper2_ServerEntity_Pickup::HandleMessage(const Asura_Message *pxMsg)
{
    return PARENT::HandleMessage(pxMsg) || PARENT_ASURA::HandleMessage(pxMsg);
}
// match: 0x015CBFA0
void Sniper2_ServerEntity_Pickup::Update()
{
    PARENT_ASURA::Update();
    PARENT::Update();
    if (m_pxDynamicObject != NULL) {


        if (m_pxDynamicObject->GetType() != ASURA_PHYSICS_OBJECT_STATIC && m_pxDynamicObject->IsAsleep()) {

            if (m_bCosmetic) {

                SetThisAndClientsAsDestroyed();
            }
            else {

                m_pxDynamicObject->SetIgnore(true);
            }
        }
    }
}
// match: 0x015CC0D0
void Sniper2_ServerEntity_Pickup::PostLoadInitialise()
{

    Asura_ServerEntity_PhysicalObject::PostLoadInitialise();

    if (m_pxDynamicObject != NULL) {

        if (m_ePickupType == PICKUP_TYPE_CRATE) {

            m_pxDynamicObject->SetOnlyCollideWithEnvironmentAndStaticObjects(false);
            m_pxDynamicObject->ChangeType(ASURA_PHYSICS_OBJECT_STATIC);
        }
        else {


            m_pxDynamicObject->SetReportEnvironmentCollisionFX(true);

            m_pxDynamicObject->SetFlagsOfPolysToIgnore(m_pxDynamicObject->GetFlagsOfPolysToIgnore() | 0x200);
            m_uPhysicalObjectFlags |= 0x1000;
        }
    }

    m_fCreateTime = Asura_Timers::GetLocalScaledTime();
}
// match: 0x015CC280
void Sniper2_ServerEntity_Pickup::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT_ASURA::WriteToChunkStream(xStream);
    PARENT::WriteToChunkStream(xStream);

    xStream << m_uAmmoBlueprintHash;
    xStream << m_uItemBlueprintHash;
    xStream << m_uWeaponBlueprintHash;

    xStream << m_ePickupType;
    xStream << m_eWeaponType;
    xStream << m_eItemType;

    xStream << m_uQuantity;

    xStream << m_iGoldIndex;

    xStream << m_fCreateTime;

    xStream << m_uPickUpSound;
    xStream << m_uPickUpSoundDirect;
}
// match: 0x015CC3D0
void Sniper2_ServerEntity_Pickup::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, ~0u)) {

        return;
    }

    PARENT_ASURA::ReadFromChunkStream(xStream);
    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_uAmmoBlueprintHash);
    xReadHelper.Read(0, m_uItemBlueprintHash);
    xReadHelper.Read(0, m_uWeaponBlueprintHash);

    int iPickupType;
    xReadHelper.Read(0, iPickupType);
    m_ePickupType = static_cast<SNIPER2_PICKUP_TYPE>(iPickupType);
    int iWeaponType;

    xReadHelper.Read(0, iWeaponType);
    m_eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(iWeaponType);
    int iItemType;

    xReadHelper.Read(0, iItemType);
    m_eItemType = static_cast<SNIPER2_PICKUP_ITEM_TYPE>(iItemType);

    xReadHelper.Read(0, m_uQuantity);

    xReadHelper.Read(3, m_iGoldIndex);

    xReadHelper.Read(2, m_fCreateTime);

    xReadHelper.Read(1, m_uPickUpSound);
    xReadHelper.Read(1, m_uPickUpSoundDirect);
}
// match: 0x015CC610
void Sniper2_ServerEntity_Pickup::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    PARENT_ASURA::WriteToClientCreateStream(xStream);
    PARENT::WriteToClientCreateStream(xStream);

    xStream << m_uAmmoBlueprintHash;
    xStream << m_uItemBlueprintHash;
    xStream << m_uWeaponBlueprintHash;

    xStream << m_ePickupType;
    xStream << m_eWeaponType;
    xStream << m_eItemType;

    xStream << m_uQuantity;

    xStream << m_iGoldIndex;

    xStream << m_uPickUpSound;
    xStream << m_uPickUpSoundDirect;
    xStream << m_uInfoPromptTextPage;
    xStream << m_uInfoPromptTextID;
    xStream << m_bDropped;
    xStream << m_bCosmetic;
}
// match: 0x015CC7C0
void Sniper2_ServerEntity_Pickup::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT_ASURA::InitialiseFromBlueprint(xBlueprint);
    PARENT::InitialiseFromBlueprint(xBlueprint);

    m_uAmmoBlueprintHash = xBlueprint.GetParameterAsHash(0xA2AC3708, 0);
    m_uItemBlueprintHash = xBlueprint.GetParameterAsHash(0x86DFF4E0, 0);
    m_uWeaponBlueprintHash = xBlueprint.GetParameterAsHash(0x9AB887F7, 0);

    m_ePickupType = static_cast<SNIPER2_PICKUP_TYPE>(xBlueprint.GetParameterAsInt(0xC689FBB6, 0));
    m_eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(xBlueprint.GetParameterAsInt(0x51DDE356, 0));
    m_eItemType = static_cast<SNIPER2_PICKUP_ITEM_TYPE>(xBlueprint.GetParameterAsInt(0x463E48CD, 0));

    m_uQuantity = xBlueprint.GetParameterAsUInt(0xB368648B, 0);

    m_uPickUpSound = xBlueprint.GetParameterAsHash(0x0AA2EC13, 0);
    m_uPickUpSoundDirect = xBlueprint.GetParameterAsHash(0x98322A24, 0);

    m_uInfoPromptTextPage = xBlueprint.GetParameterAsHash(0xB53A9ACE, 0);
    m_uInfoPromptTextID = xBlueprint.GetParameterAsHash(0x7965491A, 0);

    if (m_pxDynamicObject != NULL) {

        float fMass = xBlueprint.GetParameterAsFloat(0x3306F4, 30.0f);
        m_pxDynamicObject->SetInvMass(1.0f / fMass);
    }
}
// match: 0x015CC9D0
void Sniper2_ServerEntity_Pickup::MakeClientUpdateMessage()
{
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_Pickup_ClientUpdate), GetClassification(), NULL);
    if (pxMsg == NULL) {

        return;
    }

    Sniper2_Message_Pickup_ClientUpdate *pxMsgData = static_cast<Sniper2_Message_Pickup_ClientUpdate *>(pxMsg->GetData());
    pxMsgData->FillPickup(this);

    Send(pxMsg, 2);
}
