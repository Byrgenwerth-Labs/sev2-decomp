#pragma once

#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_ConstIterator_List;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_Mempool;
class Asura_Message;
template <typename T1, typename T2> class Asura_Pair;
class Sniper2_Knowledge;
















// pdbx: 0x14E4F, 16 bytes
class Sniper2_SquadTurret
{
public:
    Sniper2_SquadTurret();
    // match: 0x0163DC20
    unsigned int GetGuid() const { return m_uGuid; }
    unsigned int GetAssignedUserGuid() const { return m_uAssignedUserGuid; } // match: 0x0163CEE0
    unsigned int GetPreviouslyAssignedUserGuid() const { return m_uPreviouslyAssignedUserGuid; } // match: 0x0163EDA0
    float GetLastTimeOccupied() const { return m_fLastTimeOccupied; }
    // match: 0x0163D690
    void SetGuid(unsigned int uGuid) { m_uGuid = uGuid; }
    // match: 0x0163CF20
    void SetAssignedUserGuid(unsigned int uGuid) { m_uPreviouslyAssignedUserGuid = m_uAssignedUserGuid; m_uAssignedUserGuid = uGuid; }
    // match: 0x016401E0
    void SetLastTimeOccupied(float fTimeOccupied) { m_fLastTimeOccupied = fTimeOccupied; }
protected:
    /* 0x0000 */ unsigned int m_uGuid;
    /* 0x0004 */ unsigned int m_uAssignedUserGuid;
    /* 0x0008 */ unsigned int m_uPreviouslyAssignedUserGuid;
    /* 0x000C */ float m_fLastTimeOccupied;
};
// vtable: 0x019EF350
class Sniper2_ServerEntity_Squad_Infantry : public Sniper2_ServerEntity_Squad
{
public:
    enum {
        eCURRENT_CHUNK_VERSION = 4,
    };
    typedef Sniper2_ServerEntity_Squad PARENT;
    typedef Asura_Collection_Vector<Sniper2_SquadTurret *> TurretCollection;
    typedef Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_Pair<unsigned int,float> >,Asura_Pair<unsigned int,float>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_Pair<unsigned int,float> > > SearchedNodesConstIter;

    Sniper2_ServerEntity_Squad_Infantry(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_Squad_Infantry();

    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void RemoveMember(const unsigned int uGuid);
    virtual bool CanBeAddedToThisSquad(const unsigned int uEntityGuid);
    virtual void PreDestructionShutdown();

    void UpdateResuscitation();
    void UpdateTurretUse();
    void PropagateVisionKnowledge(Sniper2_Knowledge *pxKnowledge, unsigned int uKnowledgeOwnerGuid);
    void PropagateHearingKnowledge(Sniper2_Knowledge *pxKnowledge, unsigned int uKnowledgeOwnerGuid);
    bool IsNodeInSearchedList(const unsigned int uNodeGuid) const;
    virtual void AddNodeToSearchedList(const unsigned int uNodeGuid);

    static Sniper2_ServerEntity_Squad_Infantry *FindEntity(const unsigned int uGuid, const bool bIgnoreDestroyed);
    static Asura_Hashed_List<Sniper2_ServerEntity_Squad_Infantry> *GetList();
    static Sniper2_ServerEntity_Squad_Infantry *GetDefaultSquad(const unsigned int uAllegianceBPHashID);
    static void InitialiseMempools();
    static void ShutdownMempools();
    static Asura_Entity *Create(unsigned int uGUID);




protected:
    virtual void OnEntityActivate();
    // match: 0x0163C1C0
    virtual Asura_Mempool *GetTargetDataMempool() const { return s_pxTargetDataMempool; }
    // match: 0x0163C200
    virtual Asura_Mempool *GetMemberDataMempool() const { return s_pxMemberDataMempool; }
    // match: 0x0163C240
    virtual Asura_Mempool *GetTurretDataMempool() const { return s_pxTurretDataMempool; } // vtable +0xE0
    virtual Sniper2_SquadTurret *CreateAndReturnSquadTurret(void *pxMemory); // vtable +0xE4
    virtual Sniper2_SquadTurret *AllocateTurretData(); // vtable +0xE8
    virtual void ReturnTurretData(Sniper2_SquadTurret *pxTurretData); // vtable +0xEC
    virtual void UpdateSquadRoles();
    Sniper2_SquadTurret *GetSquadTurret(const unsigned int uGuid);
    // match: 0x0163CF80
    unsigned int GetForcedTurretToUse() const { return m_uForcedTurretToUse; }
    float GetTurretUseWeight() const;
    void UpdateCullOldVisitedNodesFromSeachedList();
    void AddTurret(unsigned int uGuid);
    void ClearAllTurrets();
    void RemoveTurretFromCollection(Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTurret *> > &xIterator);
    void UpdateEvents();
    /* 0x0088 */ unsigned int m_uMemberToRescue;
    /* 0x008C */ unsigned int m_uTurretToUse;
    /* 0x0090 */ unsigned int m_uForcedTurretToUse;
    /* 0x0094 */ float m_fTurretUseWeight;
    /* 0x0098 */ float m_fCullSearchedNodesTime;
    /* 0x009C */ Asura_Collection_Vector<Sniper2_SquadTurret *> m_xTurrets;
    /* 0x00AC */ float m_fTurretuseWeight_Coop;
    /* 0x00B0 */ Asura_Collection_LinkedList<Asura_Pair<unsigned int,float> > m_xSearchedNodes;

private:
    static Asura_Hashed_List<Sniper2_ServerEntity_Squad_Infantry> s_xList;
    static Asura_Mempool *s_pxMemberDataMempool;
    static Asura_Mempool *s_pxTargetDataMempool;
    static Asura_Mempool *s_pxTurretDataMempool;
    static Sniper2_ServerEntity_Squad_Infantry *s_pxDefaultRussianSquad;
    static Sniper2_ServerEntity_Squad_Infantry *s_pxDefaultGermanSquad;
    static Sniper2_ServerEntity_Squad_Infantry *s_pxDefaultAlliedSquad;
    static Sniper2_ServerEntity_Squad_Infantry *s_pxDefaultNeutralSquad;
    /* 0x00D0 */ bool m_bPassiveEventSent;
    /* 0x00D1 */ bool m_bSuspiciousEventSent;
    /* 0x00D2 */ bool m_bInitAlertEventSent;
    /* 0x00D3 */ bool m_bAggressiveEventSent;
};
