#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Inventory/Sniper2_Inventory_Item.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Message;
class Sniper2_AmmoStore;
class Sniper2_ClientEntity_Actor;
class Sniper2_ClientEntity_PhysicalObject;
class Sniper2_Inventory_Group;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_PhysicalObject;

// pdbx: 0x23773, 64 bytes
class Sniper2_Inventory_System {
public:
    Sniper2_Inventory_System(Sniper2_ClientEntity_PhysicalObject &xParentClient);
    Sniper2_Inventory_System(Sniper2_ServerEntity_PhysicalObject &xParentServer);
    Sniper2_Inventory_System(Sniper2_ClientEntity_Actor &xParentClientActor);
    Sniper2_Inventory_System(Sniper2_ServerEntity_Actor &xParentServerActor);
private:
    Sniper2_Inventory_System(const Sniper2_Inventory_System &);
public:
    ~Sniper2_Inventory_System();
    void Activate();
    void Deactivate();
    void Reset();
    bool HandleMessage(const Asura_Message *pxMessage);
    void Update();
    bool AddGroup(const unsigned int uHash, Sniper2_Inventory_Group *pxNewGroup);
    bool DestroyGroup(const unsigned int uHash);
    void DestroyAllGroups();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream);
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    void Shutdown();
    void PostLoadInitialise();
    unsigned int GetOwnerGuid() const;
    // match: 0x016AB3D0
    Sniper2_ClientEntity_PhysicalObject *GetParentClient() const { return m_pxParentClient; }
    Sniper2_ServerEntity_PhysicalObject *GetParentServer() const;
    Sniper2_ClientEntity_Actor *GetParentClientActor() const;
    // match: 0x016B3DB0
    Sniper2_ServerEntity_Actor *GetParentServerActor() const { return m_pxParentServerActor; }
    Sniper2_AmmoStore *GetAmmoStore() const;
    Sniper2_Inventory_Group *GetGroup(const unsigned int uHash) const;
    Sniper2_Inventory_Item *GetItem(const unsigned int uHash) const;
    void SetAsMaster();
    void SetAsSlave();
    // match: 0x01553DE0
    bool IsMaster() const { return m_bIsMaster; }
    // match: 0x016A3FE0
    bool IsSlave() const { return !m_bIsMaster; }
    bool IsClientSide() const;
    // match: 0x016A5940
    bool IsServerSide() const { return m_pxParentServer != NULL; }
    bool IsLocalPlayer() const;
    bool IsPlayer() const;
    bool IsAIActor() const;
    bool InfiniteAmmo() const;
    // match: 0x016D4BA0
    unsigned int GetStreak() const { return m_uKillStreak; }
    // match: 0x016D4BE0
    void IncrementStreak() { m_uKillStreak++; }
    // match: 0x016D4C30
    void ResetStreak() { m_uKillStreak = 0; }
    unsigned int GetCurrentItemID(const unsigned int uGroupHash) const;
    unsigned int GetPendingItemID(const unsigned int uGroupHash) const;
    Sniper2_Inventory_Item *GetCurrentItem(const unsigned int uGroupHash);
    const Sniper2_Inventory_Item *GetCurrentItem(const unsigned int uGroupHash) const;
    unsigned int GetNumSelectableItems(const unsigned int uGroupHash) const;
    Sniper2_Inventory_Item *GetItemByType(const unsigned int uGroupHash, const Sniper2InventoryItemType eWeaponType);
    const Sniper2_Inventory_Item *GetItemByType(const unsigned int uGroupHash, const Sniper2InventoryItemType eWeaponType) const;
    Sniper2_Inventory_Item *GetItemByCriticalAttachID(const unsigned int uAttachID);
protected:
    /* 0x0000 */ unsigned int m_uOwnerGuid;
    /* 0x0004 */ Sniper2_ClientEntity_PhysicalObject *m_pxParentClient;
    /* 0x0008 */ Sniper2_ServerEntity_PhysicalObject *m_pxParentServer;
    /* 0x000C */ Sniper2_ClientEntity_Actor *m_pxParentClientActor;
    /* 0x0010 */ Sniper2_ServerEntity_Actor *m_pxParentServerActor;
    /* 0x0014 */ Sniper2_AmmoStore *m_pxAmmoStore;
    /* 0x0018 */ Asura_TemplateHashTree<Sniper2_Inventory_Group *> m_xGroupTree;
    /* 0x0038 */ unsigned int m_uKillStreak;
private:
    union {
        /* 0x003C */ unsigned int m_uFlags;
        /* 0x003C:0 */ unsigned int m_bIsMaster : 1;
    };
    Sniper2_Inventory_System &operator=(const Sniper2_Inventory_System &);
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};





// match: 0x016A5550
inline unsigned int Sniper2_Inventory_System::GetOwnerGuid() const { return m_uOwnerGuid; }

// match: 0x016A4740
inline Sniper2_ClientEntity_Actor *Sniper2_Inventory_System::GetParentClientActor() const { return m_pxParentClientActor; }

// match: 0x01485940
inline Sniper2_Inventory_Group *Sniper2_Inventory_System::GetGroup(const unsigned int uHash) const
{
    Sniper2_Inventory_Group **ppxGroup = m_xGroupTree.GetDataByHash(uHash, true);
    return (ppxGroup == NULL) ? NULL : *ppxGroup;
}
// match: 0x016AA9E0
inline bool Sniper2_Inventory_System::IsClientSide() const { return m_pxParentClient != NULL; }
// match: 0x016B0A00
inline Sniper2_ServerEntity_PhysicalObject *Sniper2_Inventory_System::GetParentServer() const { return m_pxParentServer; }
// match: 0x0154FEF0
inline Sniper2_AmmoStore *Sniper2_Inventory_System::GetAmmoStore() const { return m_pxAmmoStore; }
// match: 0x015593C0
inline void Sniper2_Inventory_System::SetAsMaster() { m_bIsMaster = true; }
// match: 0x01559410
inline void Sniper2_Inventory_System::SetAsSlave() { m_bIsMaster = false; }
