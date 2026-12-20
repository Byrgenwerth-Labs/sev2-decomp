#pragma once

class Asura_Entity_Server;

// guess: Asura_Entity_PeriodicClientUpdateList_UpdateMode: read by 575 modules; narrowest common header (575 readers)
// pdbx: 0x1013, 4 bytes
enum Asura_Entity_PeriodicClientUpdateList_UpdateMode {
    ClientUpdateList_UpdateMode_Always = 0,
    ClientUpdateList_UpdateMode_Burst = 1,
    ClientUpdateList_UpdateMode_Heartbeat = 2,
};

// pdbx: 0x2822, 16 bytes
class Asura_Entity_PeriodicClientUpdateList_Node {
    friend class Asura_Entity_PeriodicClientUpdateList;
    // match: 0x00D795A0
    Asura_Entity_PeriodicClientUpdateList_Node(Asura_Entity_Server *pxEntity)
    {
        m_pxEntity = pxEntity;
        m_uNextUpdateTime = 0u;
        m_eMode = ClientUpdateList_UpdateMode_Always;
        m_pxNext = NULL;
    }
    unsigned int GetGuid() const;
    /* 0x0000 */ Asura_Entity_Server *m_pxEntity;
    /* 0x0004 */ unsigned int m_uNextUpdateTime;
    /* 0x0008 */ Asura_Entity_PeriodicClientUpdateList_UpdateMode m_eMode;
    /* 0x000C */ Asura_Entity_PeriodicClientUpdateList_Node *m_pxNext;
};

// pdbx: 0x2861, 144 bytes
class Asura_Entity_PeriodicClientUpdateList {
public:
    Asura_Entity_PeriodicClientUpdateList();
    void Reset();
    Asura_Entity_Server *FindEntity(unsigned int uGuid, bool bIgnoreDestroyedEntities) const;
    void SetAlwaysUpdate(Asura_Entity_Server *pxEntity, bool bEnable);
    void UpdateNeeded(Asura_Entity_Server *pxEntity);
    Asura_Entity_PeriodicClientUpdateList_Node *AddToList(Asura_Entity_Server *pxEntity);
    bool RemoveFromList(const Asura_Entity_Server *pxEntity);
    // match: 0x00D79610
    unsigned int GetHashIndex(unsigned int uGUID) const { return uGUID & 31; }
    // match: 0x00D70B40
    bool IsInList(unsigned int uGUID) const { return FindEntry(uGUID) != NULL; }
    int GetUpdateMode(unsigned int uGuid) const;
    void DoSomeClientUpdates();
    void FinishClientUpdates();
private:
    void CalculateNumUpdatesPerFrame();
    void DoClientUpdates();
    Asura_Entity_PeriodicClientUpdateList_Node *FindEntry(unsigned int uGuid) const;
    /* 0x0000 */ Asura_Entity_PeriodicClientUpdateList_Node *m_apxHashTable[32];
    /* 0x0080 */ unsigned int m_uLastHashIndex;
    /* 0x0084 */ Asura_Entity_PeriodicClientUpdateList_Node *m_pxNextEntry;
    /* 0x0088 */ unsigned int m_uNumUpdatesPerFrame;
    /* 0x008C */ unsigned int m_uNumNodes;
};
