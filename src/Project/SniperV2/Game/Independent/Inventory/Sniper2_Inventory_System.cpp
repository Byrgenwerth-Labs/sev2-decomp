#include "Inventory/Sniper2_Inventory_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Inventory/Groups/Sniper2_InventoryGroup_Weapons.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_HashIDs.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"













































// match: 0x016AE4A0
Sniper2_Inventory_System::Sniper2_Inventory_System(Sniper2_ClientEntity_PhysicalObject &xParentClient)
    : m_uOwnerGuid(xParentClient.GetGuid()),
      m_pxParentClient(&xParentClient),
      m_pxParentServer(NULL),
      m_pxParentClientActor(NULL),
      m_pxParentServerActor(NULL),
      m_pxAmmoStore(NULL),
      m_uKillStreak(0),
      m_uFlags(0)
{
    m_pxAmmoStore = new Sniper2_AmmoStore(*this);
}
// match: 0x016AE5E0
Sniper2_Inventory_System::Sniper2_Inventory_System(Sniper2_ServerEntity_PhysicalObject &xParentServer)
    : m_uOwnerGuid(xParentServer.GetGuid()),
      m_pxParentClient(NULL),
      m_pxParentServer(&xParentServer),
      m_pxParentClientActor(NULL),
      m_pxParentServerActor(NULL),
      m_pxAmmoStore(NULL),
      m_uKillStreak(0),
      m_uFlags(0)
{
    m_pxAmmoStore = new Sniper2_AmmoStore(*this);
}
// match: 0x016AE720
Sniper2_Inventory_System::Sniper2_Inventory_System(Sniper2_ClientEntity_Actor &xParentClientActor)
    : m_uOwnerGuid(xParentClientActor.GetGuid()),
      m_pxParentClient(&xParentClientActor),
      m_pxParentServer(NULL),
      m_pxParentClientActor(&xParentClientActor),
      m_pxParentServerActor(NULL),
      m_pxAmmoStore(NULL),
      m_uKillStreak(0),
      m_uFlags(0)
{
    m_pxAmmoStore = new Sniper2_AmmoStore(*this);
}
// match: 0x016AE860
Sniper2_Inventory_System::Sniper2_Inventory_System(Sniper2_ServerEntity_Actor &xParentServerActor)
    : m_uOwnerGuid(xParentServerActor.GetGuid()),
      m_pxParentClient(NULL),
      m_pxParentServer(&xParentServerActor),
      m_pxParentClientActor(NULL),
      m_pxParentServerActor(&xParentServerActor),
      m_pxAmmoStore(NULL),
      m_uKillStreak(0),
      m_uFlags(0)
{
    m_pxAmmoStore = new Sniper2_AmmoStore(*this);
}
// match: 0x016AE9A0
Sniper2_Inventory_System::~Sniper2_Inventory_System()
{
    if (m_pxAmmoStore != NULL) {

        delete m_pxAmmoStore;
        m_pxAmmoStore = NULL;
    }

    Reset();
}







// match: 0x016AEB30
void Sniper2_Inventory_System::Activate()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);


    while (!xIterator.Done()) {

        Sniper2_Inventory_Group **ppxCurrentGroup = xIterator.GetCurrent();
        if (ppxCurrentGroup != NULL) {

            Sniper2_Inventory_Group *pxCurrentGroup = *ppxCurrentGroup;

            if (pxCurrentGroup != NULL) {

                pxCurrentGroup->Activate();
            }
        }
        xIterator.Next();
    }
}










// match: 0x016AEC90
void Sniper2_Inventory_System::Deactivate()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);


    while (!xIterator.Done()) {

        Sniper2_Inventory_Group **ppxCurrentGroup = xIterator.GetCurrent();
        if (ppxCurrentGroup != NULL) {

            Sniper2_Inventory_Group *pxCurrentGroup = *ppxCurrentGroup;

            if (pxCurrentGroup != NULL) {

                pxCurrentGroup->Deactivate();
            }
        }
        xIterator.Next();
    }
}










// match: 0x016AEDA0
void Sniper2_Inventory_System::Reset()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);


    while (!xIterator.Done()) {

        Sniper2_Inventory_Group **ppxCurrentGroup = xIterator.GetCurrent();
        if (ppxCurrentGroup != NULL) {

            Sniper2_Inventory_Group *pxCurrentGroup = *ppxCurrentGroup;

            if (pxCurrentGroup != NULL) {

                delete pxCurrentGroup;
            }
        }
        xIterator.Next();
    }
    m_xGroupTree.Reset();
}











// match: 0x016AEF00
bool Sniper2_Inventory_System::AddGroup(const unsigned int uHash, Sniper2_Inventory_Group *pxNewGroup)
{
    Sniper2_Inventory_Group **ppxGroup = m_xGroupTree.AddNode(uHash);


    if (ppxGroup == NULL) {

        ASURA_ASSERT(false, "Cannot add group to inventory-system - its already there.");
        return false;

    } else {

        *ppxGroup = pxNewGroup;
        return true;
    }
}










// match: 0x016AEFE0
bool Sniper2_Inventory_System::DestroyGroup(const unsigned int uHash)
{
    Sniper2_Inventory_Group **ppxGroup = m_xGroupTree.GetDataByHash(uHash, true);
    Sniper2_Inventory_Group *pxGroup = ppxGroup == NULL ? NULL : *ppxGroup;


    if (pxGroup != NULL) {

        delete pxGroup;
        return m_xGroupTree.DeleteNodeByHash(uHash);
    }
    return false;
}










// match: 0x016AF0F0
void Sniper2_Inventory_System::DestroyAllGroups()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);

    while (!xIterator.Done()) {

        Sniper2_Inventory_Group **ppxGroup = xIterator.GetCurrent();
        Sniper2_Inventory_Group *pxGroup = ppxGroup == NULL ? NULL : *ppxGroup;

        delete pxGroup;
        xIterator.Next();
    }
    m_xGroupTree.Reset();
}








// match: 0x016AF260
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Inventory_System::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    if (!IsServerSide() && (IsLocalPlayer() || !GetParentClient()->IsPlayer() && Asura_Network::IsServer())) {

        SetAsMaster();

    } else {

        SetAsSlave();
    }



    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion >= 2) {

        GetAmmoStore()->ReadFromChunkStream(xStream);

        if (uVersion >= 3) {

            xStream >> m_uKillStreak;
        }

        unsigned int uNumGroups = 0;
        xStream >> uNumGroups;

        for (unsigned int u = 0; u < uNumGroups; ++u) {

            unsigned int uGroupHash;
            unsigned int uGroupType;
            bool bChunkingIgnored = false;

            xStream >> bChunkingIgnored;

            if (!bChunkingIgnored) {

                xStream >> uGroupHash;
                xStream >> uGroupType;

                Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
                if (pxGroup != NULL) {

                    pxGroup->DestroyAllItems();
                    pxGroup->ReadFromChunkStream(xStream);

                } else {

                    switch (uGroupType) {

                    case Sniper2_Inventory_Group::WEAPON: {

                        pxGroup = new Sniper2_InventoryGroup_Weapons(*this, uGroupHash);
                        break;
                    }

                    case Sniper2_Inventory_Group::ITEM: {

                        pxGroup = new Sniper2_Inventory_Group(*this, uSNIPER2_INVENTORY_GROUPHASH_ITEM, static_cast<Sniper2_Inventory_Group::GroupType>(uGroupType));
                        break;
                    }
                    default:
                        break;
                    }
                    if (pxGroup != NULL) {

                        pxGroup->ReadFromChunkStream(xStream);

                    } else {

                        ASURA_ASSERT(false, "Sniper2_Inventory_System::ReadFromChunkStream(): Group was not found and unable to be created. Should it have been ignored for chunking?");
                    }
                }
            }
        }
    }
    else if (uVersion == 1) {

        GetAmmoStore()->ReadFromChunkStream(xStream);

    } else if (uVersion == 0) { // RULE-EXCEPTION: R17, the target compiles an empty version 0 block: cmp, jne, jmp



    } else {

        ASURA_ASSERTF(false, "Sniper2_Inventory_System::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}


// match: 0x016AF750
void Sniper2_Inventory_System::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{





    xStream << uCURRENT_CHUNK_VERSION;

    GetAmmoStore()->WriteToChunkStream(xStream);

    xStream << m_uKillStreak;

    xStream << m_xGroupTree.GetNumberOfNodes();

    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Group *> xIt(m_xGroupTree);
    while (!xIt.Done()) {

        Sniper2_Inventory_Group *const *ppxGroup = xIt.GetCurrent();
        Sniper2_Inventory_Group *pxGroup = ppxGroup == NULL ? NULL : *ppxGroup;

        if (pxGroup != NULL) {

            xStream << pxGroup->IsIgnoredByChunkStream();

            if (!pxGroup->IsIgnoredByChunkStream()) {

                xStream << pxGroup->GetHash();
                xStream << pxGroup->GetGroupType();
                pxGroup->WriteToChunkStream(xStream);
            }
        }
        xIt.Next();
    }
}

// match: 0x016AFA00
void Sniper2_Inventory_System::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    GetAmmoStore()->WriteToClientCreateStream(xStream);

    xStream << m_xGroupTree.GetNumberOfNodes();

    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Group *> xIt(m_xGroupTree);
    while (!xIt.Done()) {

        Sniper2_Inventory_Group *const *ppxGroup = xIt.GetCurrent();
        Sniper2_Inventory_Group *pxGroup = ppxGroup == NULL ? NULL : *ppxGroup;

        if (pxGroup != NULL) {

            xStream << pxGroup->IsIgnoredByChunkStream();

            if (!pxGroup->IsIgnoredByChunkStream()) {

                xStream << pxGroup->GetHash();
                xStream << pxGroup->GetGroupType();
                pxGroup->WriteToClientCreateStream(xStream);
            }
        }
        xIt.Next();
    }
}
// match: 0x016AFBA0
void Sniper2_Inventory_System::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{

    if (!IsServerSide() && (IsLocalPlayer() || !GetParentClient()->IsPlayer() && Asura_Network::IsServer())) {

        SetAsMaster();

    } else {

        SetAsSlave();
    }

    GetAmmoStore()->ReadFromClientCreateStream(xStream);

    unsigned int uNumGroups = 0;
    xStream >> uNumGroups;

    for (unsigned int u = 0; u < uNumGroups; ++u) {

        unsigned int uGroupHash;
        unsigned int uGroupType;
        bool bChunkingIgnored = false;

        xStream >> bChunkingIgnored;

        if (!bChunkingIgnored) {

            xStream >> uGroupHash;
            xStream >> uGroupType;

            Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
            if (pxGroup != NULL) {

                pxGroup->DestroyAllItems();
                pxGroup->ReadFromClientCreateStream(xStream);

            } else {

                switch (uGroupType) {

                case Sniper2_Inventory_Group::WEAPON: {

                    pxGroup = new Sniper2_InventoryGroup_Weapons(*this, uGroupHash);
                    break;
                }

                case Sniper2_Inventory_Group::ITEM: {

                    pxGroup = new Sniper2_Inventory_Group(*this, uSNIPER2_INVENTORY_GROUPHASH_ITEM, static_cast<Sniper2_Inventory_Group::GroupType>(uGroupType));
                    break;
                }
                default:
                    break;
                }
                if (pxGroup != NULL) {

                    pxGroup->ReadFromClientCreateStream(xStream);

                } else {

                    ASURA_ASSERT(false, "Sniper2_Inventory_System::ReadFromClientCreateStream(): Group was not found and unable to be created. Should it have been ignored for chunking?");
                }
            }
        }
    }
}
// match: 0x016AFF70
void Sniper2_Inventory_System::PostLoadInitialise()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);
    while (!xIterator.Done()) {

        Sniper2_Inventory_Group **ppxCurrentGroup = xIterator.GetCurrent();
        Sniper2_Inventory_Group *pxCurrentGroup = ppxCurrentGroup == NULL ? NULL : *ppxCurrentGroup;
        if (pxCurrentGroup != NULL) {

            pxCurrentGroup->PostLoadInitialise();
        }
        xIterator.Next();
    }
}
// match: 0x016B0090
void Sniper2_Inventory_System::Shutdown()
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);
    while (!xIterator.Done()) {

        Sniper2_Inventory_Group **ppxCurrentGroup = xIterator.GetCurrent();
        Sniper2_Inventory_Group *pxCurrentGroup = ppxCurrentGroup == NULL ? NULL : *ppxCurrentGroup;
        if (pxCurrentGroup != NULL) {

            pxCurrentGroup->Shutdown();
        }
        xIterator.Next();
    }
}






// match: 0x016B01B0
bool Sniper2_Inventory_System::HandleMessage(const Asura_Message *pxMessage)
{
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);
    bool bMessageHandled = false;


    while (!xIterator.Done()) {

        const unsigned int uCurrentHash = xIterator.GetCurrentHash();
        Sniper2_Inventory_Group **ppxCurrentGroup = xIterator.GetCurrent();
        Sniper2_Inventory_Group *pxCurrentGroup = ppxCurrentGroup == NULL ? NULL : *ppxCurrentGroup;

        if (pxCurrentGroup != NULL) {

            const unsigned int uMessageID = pxMessage->GetMsgID();

            switch (uMessageID) {

            case SNIPER2_MSGID_ITEM_BEGIN_USING:
            case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
            case SNIPER2_MSGID_INVENTORY_ITEM_RELOAD:
            case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM:
            case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM_INSTANT:
            case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM:
            case SNIPER2_MSGID_INVENTORY_REQUEST_ITEM_INSTANT:
            case SNIPER2_MSGID_INVENTORY_COLLECT_ITEM:
            case SNIPER2_MSGID_INVENTORY_REMOVE_ITEM: {

                const Sniper2_Message_InventoryItem *pxData = static_cast<const Sniper2_Message_InventoryItem *>(pxMessage->GetData());
                if (pxData->GetGroupHash() == uCurrentHash) {

                    bMessageHandled |= pxCurrentGroup->HandleMessage(pxMessage);
                }

                break;
            }

            case SNIPER2_MSGID_ATTACH_WEAPON:
            case SNIPER2_MSGID_DETACH_WEAPON:
            case SNIPER2_MSGID_PLAY_GLINT_EFFECT:

                if (pxCurrentGroup->GetHash() == uSNIPER2_INVENTORY_GROUPHASH_WEAPON) {

                    bMessageHandled |= pxCurrentGroup->HandleMessage(pxMessage);
                }
                break;


            default:

                bMessageHandled |= pxCurrentGroup->HandleMessage(pxMessage);
                break;
            }
        }


        xIterator.Next();
    }


    return bMessageHandled;
}










// match: 0x016B0450
void Sniper2_Inventory_System::Update()
{
    ASURA_ASSERT(IsSlave() || GetParentClient(), "can't have master inventory on server entity");
    Asura_TemplateHashTree_Iterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);


    while (!xIterator.Done()) {

        Sniper2_Inventory_Group **ppxCurrentGroup = xIterator.GetCurrent();
        if (ppxCurrentGroup != NULL) {

            Sniper2_Inventory_Group *pxCurrentGroup = *ppxCurrentGroup;

            if (pxCurrentGroup != NULL) {

                pxCurrentGroup->Update();
            }
        }

        xIterator.Next();
    }
}








// match: 0x016B05D0
Sniper2_Inventory_Item *Sniper2_Inventory_System::GetItem(const unsigned int uHash) const
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);


    while (!xIterator.Done()) {

        Sniper2_Inventory_Group *const *ppxCurrentGroup = xIterator.GetCurrent();
        if (ppxCurrentGroup != NULL) {

            Sniper2_Inventory_Group *pxCurrentGroup = *ppxCurrentGroup;

            if (pxCurrentGroup != NULL) {

                Sniper2_Inventory_Item *pxItem = pxCurrentGroup->GetItem(uHash);

                if (pxItem != NULL) {

                    return pxItem;
                }
            }
        }

        xIterator.Next();
    }

    return NULL;
}








// match: 0x016B0710
bool Sniper2_Inventory_System::IsLocalPlayer() const
{
    return Sniper2_Game_Core::IsLocalPlayer(m_uOwnerGuid);
}


// match: 0x016B0770
bool Sniper2_Inventory_System::IsPlayer() const
{
    if (IsClientSide()) {

        if (GetParentClient()->GetClassification() == SNIPER2_ENTITYCLASS_TURRET) {

            const Sniper2_ClientEntity_Turret *pxClientTurret = Sniper2_ClientEntity_Turret::FindEntity(GetParentClient()->GetGuid());
            if (pxClientTurret != NULL) {

                const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxClientTurret->GetOccupierGuid());
                if (pxActor != NULL) {

                    return pxActor->IsPlayer();
                }
            }

        } else {

            return GetParentClient()->IsPlayer();
        }

    } else if (IsServerSide()) {

        if (GetParentServer()->GetClassification() == SNIPER2_ENTITYCLASS_TURRET) {

            const Sniper2_ServerEntity_Turret *pxServerTurret = Sniper2_ServerEntity_Turret::FindEntity(GetParentServer()->GetGuid());
            if (pxServerTurret != NULL) {

                const Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxServerTurret->GetOccupierGuid());
                if (pxActor != NULL) {

                    return pxActor->IsPlayer();
                }
            }

        } else {

            return GetParentServer()->IsPlayer();
        }
    }

    return false;
}
// match: 0x016B0A40
bool Sniper2_Inventory_System::IsAIActor() const
{
    if (IsClientSide()) {

        if (GetParentClient()->GetClassification() == SNIPER2_ENTITYCLASS_TURRET) {

            const Sniper2_ClientEntity_Turret *pxClientTurret = Sniper2_ClientEntity_Turret::FindEntity(GetParentClient()->GetGuid());
            if (pxClientTurret != NULL) {

                const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxClientTurret->GetOccupierGuid());
                if (pxActor != NULL) {

                    return pxActor->IsAIActor();
                }
            }

        } else {

            return GetParentClient()->IsAIActor();
        }

    } else if (IsServerSide()) {

        if (GetParentServer()->GetClassification() == SNIPER2_ENTITYCLASS_TURRET) {

            const Sniper2_ServerEntity_Turret *pxServerTurret = Sniper2_ServerEntity_Turret::FindEntity(GetParentServer()->GetGuid());
            if (pxServerTurret != NULL) {

                const Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxServerTurret->GetOccupierGuid());
                if (pxActor != NULL) {

                    return pxActor->IsAIActor();
                }
            }

        } else {

            return GetParentServer()->IsAIActor();
        }
    }

    return false;
}

// match: 0x016B0CD0
bool Sniper2_Inventory_System::InfiniteAmmo() const
{
    return IsPlayer() && Sniper2_Cheat_System::IsCheatActive(0x748AC734u);
}



// match: 0x016B0D70
unsigned int Sniper2_Inventory_System::GetCurrentItemID(const unsigned int uGroupHash) const
{
    const Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
    return (pxGroup != NULL) ? pxGroup->GetCurrentItem() : 0;
}
// match: 0x016B0E00
unsigned int Sniper2_Inventory_System::GetPendingItemID(const unsigned int uGroupHash) const
{
    const Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
    return (pxGroup != NULL) ? pxGroup->GetPendingItem() : 0;
}
// match: 0x016B0ED0
Sniper2_Inventory_Item *Sniper2_Inventory_System::GetCurrentItem(const unsigned int uGroupHash)
{
    Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
    return (pxGroup != NULL) ? pxGroup->GetCurrentInventoryItem() : NULL;
}
// match: 0x016B0F60
const Sniper2_Inventory_Item *Sniper2_Inventory_System::GetCurrentItem(const unsigned int uGroupHash) const
{
    const Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
    return (pxGroup != NULL) ? pxGroup->GetCurrentInventoryItem() : NULL;
}
// match: 0x016B1050
unsigned int Sniper2_Inventory_System::GetNumSelectableItems(const unsigned int uGroupHash) const
{
    const Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
    return (pxGroup != NULL) ? pxGroup->GetNumSelectableItems() : 0;
}
// match: 0x016B10E0
Sniper2_Inventory_Item *Sniper2_Inventory_System::GetItemByType(const unsigned int uGroupHash, Sniper2InventoryItemType eWeaponType)
{
    Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
    return (pxGroup != NULL) ? pxGroup->GetItemByType(eWeaponType) : NULL;
}
// match: 0x016B1170
const Sniper2_Inventory_Item *Sniper2_Inventory_System::GetItemByType(const unsigned int uGroupHash, Sniper2InventoryItemType eWeaponType) const
{
    const Sniper2_Inventory_Group *pxGroup = GetGroup(uGroupHash);
    return (pxGroup != NULL) ? pxGroup->GetItemByType(eWeaponType) : NULL;
}
// match: 0x016B1200
Sniper2_Inventory_Item *Sniper2_Inventory_System::GetItemByCriticalAttachID(const unsigned int uAttachID)
{
    Asura_TemplateHashTree_ConstIterator<Sniper2_Inventory_Group *> xIterator(m_xGroupTree);


    while (!xIterator.Done()) {

        Sniper2_Inventory_Group *const *ppxCurrentGroup = xIterator.GetCurrent();
        if (ppxCurrentGroup != NULL) {

            Sniper2_Inventory_Group *pxCurrentGroup = *ppxCurrentGroup;

            if (pxCurrentGroup != NULL) {

                Sniper2_Inventory_Item *pxItem = pxCurrentGroup->GetItemByCriticalAttachmentID(uAttachID);

                if (pxItem != NULL) {

                    return pxItem;
                }
            }
        }

        xIterator.Next();
    }

    return NULL;
}
