#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"

#include "Actor/Sniper2_Turret_AnimationHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Physics/Asura_Physics_Object.h"

// data: 0x01A35F34
static float dbg_fOverLoadTimeout = 3.0f;






















// data: 0x01E64E00
Asura_Hashed_List<Sniper2_ClientEntity_Turret> Sniper2_ClientEntity_Turret::s_xList(3); // dynamic initializer 0x018EB160




// match: 0x015FB770
Sniper2_ClientEntity_Turret::Sniper2_ClientEntity_Turret()
    : Asura_Entity(32792, ASURA_GUID_UNREGISTERED)
    , Asura_ClientEntity_PhysicalObject(32792)
    , PARENT(32792)
    , m_pxTurretAnimationHandler(NULL)
    , m_pxInventorySystem(NULL)
    , m_fHorizLimit(Asura_Maths::Deg90)
    , m_fVertLimit(Asura_Maths::Deg90)
    , m_uOccupier(ASURA_GUID_UNREGISTERED)
    , m_bOccupierLocalPlayer(false)
    , m_uActorSettleLeft(0u)
    , m_uActorSettleRight(0u)
{
    SetBlueprintTypeHashID(0xCC9870F0);
    SetBlueprintHashID(0x4BA8FDD0);
    CreateDefaultAttachmentManager();
    s_xList.AddToList(this, true);
    Asura_Entity_Client::AddToUpdateableClientList(this);
}


// match: 0x015FBB10
Sniper2_ClientEntity_Turret::~Sniper2_ClientEntity_Turret()
{
    if (m_pxInventorySystem != NULL) {
        m_pxInventorySystem->Shutdown();
        delete m_pxInventorySystem;
    }
    if (m_pxTurretAnimationHandler != NULL) {
        delete m_pxTurretAnimationHandler;
    }
    s_xList.RemoveFromList(this);
}



// match: 0x015FBD10
Asura_Entity *Sniper2_ClientEntity_Turret::Create(const Asura_Message *pxMsg)
{
    Sniper2_ClientEntity_Turret *pxTurret = new Sniper2_ClientEntity_Turret;
    pxTurret->HandleMessage(pxMsg);
    return pxTurret;
}

// match: 0x015FBE30
bool Sniper2_ClientEntity_Turret::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 2:
    case 4:
        ForceDismountTurret();
        return PARENT::HandleMessage(pxMessage);
    case 32835:
    case 32836:
    case 32837:
    case 32838:
        if (m_pxInventorySystem != NULL) {
            m_pxInventorySystem->HandleMessage(pxMessage);
        }
        return true;
    default:
        return PARENT::HandleMessage(pxMessage);
    }
}











// match: 0x015FBF30
bool Sniper2_ClientEntity_Turret::IsLocalPlayer() const
{
    return m_bOccupierLocalPlayer;
}
// match: 0x015FBF70
void Sniper2_ClientEntity_Turret::SetOccupierGuid(unsigned int uOccupier)
{
    m_uOccupier = uOccupier;
    const Sniper2_ClientEntity_Actor *pxOccupier = Sniper2_ClientEntity_Actor::FindEntity(m_uOccupier);
    if (pxOccupier != NULL && pxOccupier->GetInventorySystem() && pxOccupier->GetInventorySystem()->IsMaster()) {
        m_pxInventorySystem->SetAsMaster();
    } else {
        m_pxInventorySystem->SetAsSlave();
    }
}






// match: 0x015FC060
void Sniper2_ClientEntity_Turret::GetMountPosition(Asura_Vector_3 &xPos)
{
    xPos = m_xSeatPosition;
}
// match: 0x015FC0C0
void Sniper2_ClientEntity_Turret::GetMountOrientation(Asura_Matrix_3x3 &xOri)
{
    xOri = GetCurrentOrientation();
}
// match: 0x015FC150
void Sniper2_ClientEntity_Turret::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    PARENT::ReadFromClientCreateStream(xStream, fServerTime);
    xStream >> m_fHorizLimit;
    xStream >> m_fVertLimit;
    xStream >> m_xSeatPosition;
    if (m_pxInventorySystem == NULL) {
        InitialiseInventorySystem();
        InitialiseInstancePositionAndOrientation();
        if (m_pxInventorySystem != NULL && m_pxInventorySystem->IsMaster()) {
            Sniper2_Inventory_Group *pxWeaponGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);
            if (pxWeaponGroup != NULL) {
                pxWeaponGroup->SetCurrentItemToDefaultItem(true);
            }
        }
    }
    m_xStandardOri = GetCurrentOrientation();








    ASURA_ASSERT(m_pxInventorySystem, "We REALLY need to have an inventory system to read into as otherwise the chunk data will be wrong");
    if (m_pxInventorySystem != NULL) {
        m_pxInventorySystem->ReadFromClientCreateStream(xStream);
    }
    xStream >> m_xPhysObjHandle;
}


// match: 0x015FC370
void Sniper2_ClientEntity_Turret::InitialiseInventorySystem()
{
    if (m_pxInventorySystem == NULL) {

        m_pxInventorySystem = new Sniper2_Inventory_System(*this);
        if (m_pxInventorySystem == NULL) {

            ASURA_ASSERT(false, "Unable to create turret inventory system");
            return;
        } else {
            const Sniper2_ClientEntity_Actor *pxOccupier = Sniper2_ClientEntity_Actor::FindEntity(m_uOccupier);
            if (pxOccupier != NULL && pxOccupier->GetInventorySystem() && pxOccupier->GetInventorySystem()->IsMaster()) {
                m_pxInventorySystem->SetAsMaster();
            } else {
                m_pxInventorySystem->SetAsSlave();
            }
        }
    }
}







// match: 0x015FC550
void Sniper2_ClientEntity_Turret::CreateAnimationHandler()
{
    ASURA_ASSERT(m_pxTurretAnimationHandler == NULL, "Already got an animation handler");
    m_pxTurretAnimationHandler = new Sniper2_Turret_AnimationHandler(*this);
}
// match: 0x015FC670
void Sniper2_ClientEntity_Turret::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();
    if (m_pxTurretAnimationHandler == NULL && GetBlueprintHashID() != 0) {
        CreateAnimationHandler();
    }
    PARENT::PostCreateInitialise();
    if (m_pxInventorySystem != NULL) {
        m_pxInventorySystem->PostLoadInitialise();
    }
    Asura_Blueprint *pxBP = GetBlueprint();
    if (pxBP != NULL) {
        m_uActorSettleLeft = pxBP->GetParameterAsHash(0xADCE645C, 0);
        m_uActorSettleRight = pxBP->GetParameterAsHash(0x0C548867, 0);
        m_uActorMount = pxBP->GetParameterAsHash(0x538A3D4F, 0);
        m_uActorDismount = pxBP->GetParameterAsHash(0xBC4C4B55, 0);
    }
}















// match: 0x015FC7E0
void Sniper2_ClientEntity_Turret::Update()
{
    PARENT::Update();
    if (m_pxTurretAnimationHandler != NULL) {
        m_pxTurretAnimationHandler->Update();
    }
    if (m_pxInventorySystem != NULL) {
        m_pxInventorySystem->Update();
    }
}




// match: 0x015FC870
bool Sniper2_ClientEntity_Turret::IsDirectionInFieldOfFire(const Asura_Vector_3 &xDirection) const
{
    Asura_Vector_3 xTestDirection(xDirection);
    if (Asura_Maths::Abs(xTestDirection.y) <= Asura_Maths::Sine(m_fVertLimit / 2.0f)) {
        xTestDirection.y = 0.0f;
        xTestDirection.Normalise();
        Asura_Vector_3 xForward = GetCurrentOrientation().GetColumn2();
        if (xForward * xTestDirection >= Asura_Maths::Cosine(m_fHorizLimit / 2.0f)) {
            return true;
        }
    }
    return false;
}




// match: 0x015FCC00
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_ClientEntity_Turret::GetCurrentWeapon() const
{
    if (m_pxInventorySystem != NULL) {
        Sniper2_Inventory_Group *pxGroup = m_pxInventorySystem->GetGroup(0xD0CDC21C);
        if (pxGroup != NULL) {
            return static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxGroup->GetCurrentInventoryItem());
        }
    }
    return NULL;
}


// match: 0x015FCC90
void Sniper2_ClientEntity_Turret::ForceDismountTurret()
{
    if (GetOccupierGuid() != ASURA_GUID_UNREGISTERED) {
        Sniper2_ClientEntity_Actor *pxOccupier = Sniper2_ClientEntity_Actor::FindEntity(GetOccupierGuid());
        if (pxOccupier != NULL) {
            pxOccupier->ForceDismountTurret();
        }
    }
}
