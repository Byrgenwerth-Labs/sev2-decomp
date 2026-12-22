#include "Sniper2_ServerEntity_PhysicsObject.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

#include "Core/Sniper2_Settings.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_PhysicsObject_Messages.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
static const unsigned int g_uCurrentChunkVersion = 6;


































// data: 0x01E645E4
Asura_Hashed_List<Sniper2_ServerEntity_PhysicsObject> Sniper2_ServerEntity_PhysicsObject::s_xList(5, false);

// match: 0x01594DF0
Sniper2_ServerEntity_PhysicsObject::Sniper2_ServerEntity_PhysicsObject(unsigned short usClassification, unsigned int uGUID, bool bAllocateDynamicsBlock)
    : Asura_Entity_Server(usClassification, uGUID)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , PARENT_ASURA(usClassification, bAllocateDynamicsBlock)
    , PARENT(usClassification, ASURA_GUID_UNREGISTERED)
    , m_uExistenceTiedTo(ASURA_GUID_UNREGISTERED)
    , m_bTrueStatic(false)
    , m_bDestroyOnDeath(true)
    , m_bIgnoreForMoves(false)
    , m_bIgnoreForCover(false)
    , m_bIgnoreForProne(true)
    , m_bUseForNearMiss(false)
{
    if (m_pxDynamicObject != NULL)
    {
        m_pxDynamicObject->SetFlagsOfPolysToIgnore(m_pxDynamicObject->GetFlagsOfPolysToIgnore() | 0x200);
    }

    s_xList.AddToList(this, true);
}


// match: 0x01595060
Sniper2_ServerEntity_PhysicsObject::~Sniper2_ServerEntity_PhysicsObject()
{
    s_xList.RemoveFromList(this);
}
// match: 0x01595180
bool Sniper2_ServerEntity_PhysicsObject::HandleMessage(const Asura_Message *pxMsg)
{
    return PARENT_ASURA::HandleMessage(pxMsg) || PARENT::HandleMessage(pxMsg);
}
// match: 0x01595240
bool Sniper2_ServerEntity_PhysicsObject::ShouldDisableClientUpdate() const
{
    return false;
}








// match: 0x01595280
void Sniper2_ServerEntity_PhysicsObject::Update()
{
    if (m_uExistenceTiedTo != ASURA_GUID_UNREGISTERED && Sniper2_ServerEntity_Actor::FindEntity(m_uExistenceTiedTo) == NULL)
    {
        SetThisAndClientsAsDestroyed();
    }

    if (Sniper2_Settings::IsMultiPlayer() && !m_bTrueStatic && ShouldDisableClientUpdate())
    {
        SetUpdateClientEveryFrame(false);
        SetNeverUpdateClient();
        m_bTrueStatic = true;
    }

    PARENT_ASURA::Update();
    PARENT::Update();
}








// match: 0x015953C0
void Sniper2_ServerEntity_PhysicsObject::PostLoadInitialise()
{
    Asura_ServerEntity_PhysicalObject::PostLoadInitialise();

    if (m_pxDynamicObject != NULL)
    {
        m_pxDynamicObject->SetReportEnvironmentCollisionFX(true);
        m_pxDynamicObject->SetFlagsOfPolysToIgnore(m_pxDynamicObject->GetFlagsOfPolysToIgnore() | 0x200);
    }
}


// match: 0x015954B0
void Sniper2_ServerEntity_PhysicsObject::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << g_uCurrentChunkVersion;
    PARENT_ASURA::WriteToChunkStream(xStream);
    PARENT::WriteToChunkStream(xStream);
    xStream << m_bIgnoreForMoves;
    xStream << m_bIgnoreForCover;
    xStream << m_bDestroyOnDeath;
    xStream << m_bUseForNearMiss;
    xStream << m_bIgnoreForProne;
}


// match: 0x015955A0
void Sniper2_ServerEntity_PhysicsObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    ASURA_ASSERT(uVersion <= g_uCurrentChunkVersion, "Unsupported chunk version");

    PARENT_ASURA::ReadFromChunkStream(xStream);
    PARENT::ReadFromChunkStream(xStream);

    if (uVersion >= 5)
    {
        xStream >> m_bIgnoreForMoves;
        xStream >> m_bIgnoreForCover;
        xStream >> m_bDestroyOnDeath;
        xStream >> m_bUseForNearMiss;
        if (uVersion > 5)
        {
            xStream >> m_bIgnoreForProne;
        }
    }
    if (uVersion == 4)
    {
        unsigned int uIgnore;
        xStream >> uIgnore;
        m_bIgnoreForMoves = (uIgnore != 0);
        xStream >> uIgnore;
        m_bIgnoreForCover = (uIgnore != 0);
        xStream >> m_bDestroyOnDeath;
        xStream >> m_bUseForNearMiss;
    }
    else if (uVersion == 3)
    {
        unsigned int uIgnore;
        xStream >> uIgnore;
        m_bIgnoreForMoves = (uIgnore != 0);
        xStream >> m_bDestroyOnDeath;
        xStream >> m_bUseForNearMiss;
    }
    else if (uVersion == 2)
    {
        unsigned int uIgnore;
        xStream >> uIgnore;
        m_bIgnoreForMoves = (uIgnore != 0);
        xStream >> m_bDestroyOnDeath;
    }
    else if (uVersion == 1)
    {
        unsigned int uIgnore;
        xStream >> uIgnore;
        m_bIgnoreForMoves = (uIgnore != 0);
        m_bDestroyOnDeath = true;
    }

    bool bIsStatic = false;
    if (m_pxDynamicObject != NULL)
    {
        bIsStatic = (m_pxDynamicObject->GetType() == ASURA_PHYSICS_OBJECT_STATIC);
    }

    if (bIsStatic != IsStatic())
    {





        ASURA_ASSERTF(false, "Physics object with GUID %u static state corrupt. Repairing, but needs fixing in tools", GetGuid());
        SetupPhysicsObject(IsStatic() ? ASURA_PHYSICS_OBJECT_STATIC : ASURA_PHYSICS_OBJECT_DYNAMIC, true);
    }
}


// match: 0x01595A40
void Sniper2_ServerEntity_PhysicsObject::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    PARENT::WriteToClientCreateStream(xStream);
    const unsigned char ucCollisionProxy = static_cast<unsigned char>(GetCollisionProxy());
    xStream << ucCollisionProxy;
    xStream << m_bIgnoreForMoves;
    xStream << m_bIgnoreForCover;
    xStream << m_bIgnoreForProne;
}
// match: 0x01595B10
void Sniper2_ServerEntity_PhysicsObject::MakeClientUpdateMessage()
{
    if (IsStatic())
    {
        bool bSendUpdateMessage = (GetHealth() == 0.0f) || Asura_Network::IsExternalNetworkActive() || !GetClientUpdated();
        if (!bSendUpdateMessage)
        {
            return;
        }
    }

    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_PhysicsObject_ClientUpdate), GetClassification(), NULL);
    if (pxMsg == NULL)
    {
        return;
    }

    SetClientUpdated(true);

    Sniper2_Message_PhysicsObject_ClientUpdate *pxMsgData = static_cast<Sniper2_Message_PhysicsObject_ClientUpdate *>(pxMsg->GetData());
    pxMsgData->FillPhysicsObject(this);

    Send(pxMsg, 2);
}




























// match: 0x01595DA0
void Sniper2_ServerEntity_PhysicsObject::MakeDead()
{
    if (m_bDestroyOnDeath)
    {
        SetThisAndClientsAsDestroyed();
    }

    PARENT::MakeDead();
}
