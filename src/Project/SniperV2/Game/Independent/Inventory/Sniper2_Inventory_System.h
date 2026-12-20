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
    Sniper2_ClientEntity_PhysicalObject *GetParentClient() const;
    Sniper2_ServerEntity_PhysicalObject *GetParentServer() const;
    Sniper2_ClientEntity_Actor *GetParentClientActor() const;
    Sniper2_ServerEntity_Actor *GetParentServerActor() const;
    Sniper2_AmmoStore *GetAmmoStore() const;
    Sniper2_Inventory_Group *GetGroup(const unsigned int uHash) const;
    Sniper2_Inventory_Item *GetItem(const unsigned int uHash) const;
    void SetAsMaster();
    void SetAsSlave();
    bool IsMaster() const;
    bool IsSlave() const;
    bool IsClientSide() const;
    bool IsServerSide() const;
    bool IsLocalPlayer() const;
    bool IsPlayer() const;
    bool IsAIActor() const;
    bool InfiniteAmmo() const;
    unsigned int GetStreak() const;
    void IncrementStreak();
    void ResetStreak();
    unsigned int GetCurrentItemID(const unsigned int uGroupHash) const;
    unsigned int GetPendingItemID(const unsigned int uGroupHash) const;
    Sniper2_Inventory_Item *GetCurrentItem(const unsigned int uGroupHash);
    const Sniper2_Inventory_Item *GetCurrentItem(const unsigned int uGroupHash) const;
    unsigned int GetNumSelectableItems(const unsigned int uGroupHash) const;
    Sniper2_Inventory_Item *GetItemByType(const unsigned int uGroupHash, Sniper2InventoryItemType eWeaponType);
    const Sniper2_Inventory_Item *GetItemByType(const unsigned int uGroupHash, Sniper2InventoryItemType eWeaponType) const;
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
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
