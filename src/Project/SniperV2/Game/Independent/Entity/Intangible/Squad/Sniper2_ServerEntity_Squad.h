#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Entity/Asura_Entity.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
template <typename T> class Asura_Hashed_List;
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_Mempool;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_Knowledge;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_Squad;
class Sniper2_SquadTarget;

// pdbx: 0x14B0F, 64 bytes, vtable 0x019EEA40
class Sniper2_SquadMember {
public:
    Sniper2_SquadMember();
    virtual ~Sniper2_SquadMember(); // vtable +0x00
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    virtual void Reset(); // vtable +0x0C
    virtual void Update(); // vtable +0x10
    void ResetKnowledgeData();
    int GetTargetKnowledgeSenseType() const;
    float GetTargetAge() const;
    float GetTargetDistance() const;
    unsigned int GetGuid() const;
    unsigned int GetTargetGuid() const;
    const Asura_Vector_3 &GetTargetPosition() const;
    Sniper2_ServerEntity_Actor *GetActor() const;
    const Asura_Vector_3 &GetPosition() const;
    const Asura_Enum_Wrapper &GetCurrentRole() const;
    bool HasRequestedRoleChange() const;
    void SetGuid(const unsigned int uGuid);
    void SetTargetGuid(const unsigned int uGuid);
    void SetTargetPosition(const Asura_Vector_3 &xPos);
    void SetTargetAge(const float);
    void SetDistanceToTarget(const float);
    void SetTargetKnowledgeSenseType(const int);
    void ResetRoleChangeRequest();
    void SetCurrentRole(const Asura_Enum_Wrapper &xCurrentRole);
    void UpdateKnowledgeOfTarget(const Sniper2_SquadTarget *pxTarget) const;
protected:
    /* 0x0004 */ unsigned int m_uGuid;
    /* 0x0008 */ unsigned int m_uTargetGuid;
    /* 0x000C */ float m_fThreatAge;
    /* 0x0010 */ float m_fDistToThreat;
    /* 0x0014 */ Asura_Vector_3 m_xThreatPosition;
    /* 0x0020 */ int m_iTargetKnowledgeSenseType;
    /* 0x0024 */ Sniper2_ServerEntity_Actor *m_pxActor;
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ Asura_Enum_Wrapper m_xCurrentRole;
    union {
        /* 0x003C */ unsigned int m_uTransientFlags;
        struct {
            /* 0x003C:0 */ unsigned int m_bHasRequestedRoleChange : 1;
            /* 0x003C:1 */ unsigned int m_bIsPriorityTarget : 1;
        };
    };
private:
    static const unsigned int s_uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x14B2A, 56 bytes, vtable 0x019EF0E8
class Sniper2_SquadTarget {
public:
    Sniper2_SquadTarget(Sniper2_ServerEntity_Squad &xOwnerSquad);
    virtual ~Sniper2_SquadTarget(); // vtable +0x00
    virtual void Update(); // vtable +0x04
    virtual void Initialise(); // vtable +0x08
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x0C
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x10
    virtual void UpdateTargetsBestKnowledgeData(const Sniper2_Knowledge *pxKnowledge, unsigned int uSourceOfKnowledge); // vtable +0x14
    void SetGuid(const unsigned int uGuid);
    void SetBestKnowledgeTime(const float fStamp);
    void SetBestKnowledgePosition(const Asura_Vector_3 &xPos);
    void SetBestKnowledgeFootPosition(const Asura_Vector_3 &xPos);
    void SetBestKnowledgeSenseType(const int iType);
    void SetSourceOfKnowledge(const unsigned int uGuid);
    void SetBestKnowledgeSoundID(const unsigned int uSoundID);
    // match: 0x014C33D0
    float GetBestKnowledgeTime() const { return m_fBestKnowledgeTime; }
    // match: 0x014C3410
    unsigned int GetGuid() const { return m_uGuid; }
    // match: 0x014C3450
    const Asura_Vector_3 &GetBestKnowledgePosition() const { return m_xBestKnowledgePosition; }
    // match: 0x014C3490
    const Asura_Vector_3 &GetBestKnowledgeFootPosition() const { return m_xBestKnowledgeFootPosition; }
    // match: 0x014C34D0
    int GetBestKnowledgeSenseType() const { return m_iBestKnowledgeSenseType; }
    // match: 0x014C3510
    unsigned int GetSourceOfKnowledge() const { return m_uSourceOfKnowledge; }
    // match: 0x014C3550
    unsigned int GetBestKnowledgeSoundID() const { return m_uSoundID; }
    bool IsToBeDeleted() const;
protected:
    /* 0x0004 */ Sniper2_ServerEntity_Squad &m_xOwnerSquad;
    /* 0x0008 */ unsigned int m_uGuid;
    /* 0x000C */ float m_fBestKnowledgeTime;
    /* 0x0010 */ Asura_Vector_3 m_xBestKnowledgePosition;
    /* 0x001C */ Asura_Vector_3 m_xBestKnowledgeFootPosition;
    /* 0x0028 */ int m_iBestKnowledgeSenseType;
    /* 0x002C */ unsigned int m_uSourceOfKnowledge;
    /* 0x0030 */ unsigned int m_uSoundID;
    /* 0x0034 */ bool m_bDataGathered;
    /* 0x0035 */ bool m_bToBeDeleted;
private:
    static const unsigned int s_uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x24D71, 136 bytes, vtable 0x019EEB30
class Sniper2_ServerEntity_Squad : public Asura_Entity_Server {
public:
    enum {
        eCURRENT_CHUNK_VERSION = 5,
    };
    typedef Asura_Entity_Server PARENT;
    typedef Asura_Collection_Vector<Sniper2_SquadMember *> MemberCollection;
    typedef Asura_Collection_Vector<Sniper2_SquadTarget *> TargetCollection;
    static const unsigned int uSNIPER2_DEBUG_RENDER_SQUADS;
    Sniper2_ServerEntity_Squad(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_Squad() = 0;
    virtual bool CanBeSavedToChunk() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool HasClientEntities() const;
    virtual void Update();
    virtual void PreDestructionShutdown();
    virtual void AddMember(const unsigned int uGuid); // vtable +0x7C
    virtual void RemoveMember(const unsigned int uGuid); // vtable +0x80
    virtual bool CanBeAddedToThisSquad(const unsigned int uEntityGuid); // vtable +0x84
    virtual bool DoesSquadShareKnowledge() const; // vtable +0x88
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    unsigned int GetSquadAllegianceBPHashID() const;
    bool IsMemberOfSquad(const unsigned int uGuid) const;
    bool IsTargetOfSquad(const unsigned int uGuid) const;
    bool IsValidTarget(const Sniper2_Knowledge *pxKnowledge) const;
    bool IsValidTarget(const unsigned int uTargetGuid);
    void AddTargetKnowledge(const Sniper2_Knowledge *pxKnowledge, unsigned int uSourceOfKnowledge);
    void SetTargetToIgnore(const Sniper2_Knowledge *pxKnowledge);
    bool IsMemberDistracted(const unsigned int);
    bool GetSquadTargetBestKnowledgePos(const unsigned int uMemberGuid, Asura_Vector_3 &xPos);
    bool GetSquadTargetBestKnowledgeSenseType(const unsigned int uMemberGuid, int &iSenseType);
    void ResetGrenadeThrowTimer();
    void KickMembersOutOfInitiallyAlertState() const;
    unsigned int GetNumSquadMembers() const;
    unsigned int GetNumSquadTargets() const;
    Sniper2_SquadTarget *GetSquadTarget(const unsigned int uGuid);
    const Sniper2_SquadTarget *GetSquadTarget(const unsigned int uGuid) const;
    Sniper2_SquadMember *GetSquadMember(const unsigned int uGuid);
    const Sniper2_SquadMember *GetSquadMember(const unsigned int uGuid) const;
    const Asura_Vector_3 &GetSquadPosition() const;
    const Asura_Collection_Vector<Sniper2_SquadMember *> &GetMemberCollection() const;
    const Asura_Collection_Vector<Sniper2_SquadTarget *> &GetTargetCollection() const;
    virtual void AddNodeToSearchedList(const unsigned int uNodeGuid); // vtable +0x8C
    bool ShouldMemberDiscardKnowledge() const;
    virtual void RenderDebugInfo();
    static void RenderAllSquads();
    static unsigned int GetSquadInfoRenderGuid();
    static void SetSquadInfoRenderGuid(unsigned int);
    static Asura_Hashed_List<Sniper2_ServerEntity_Squad> *GetList();
    static Sniper2_ServerEntity_Squad *FindEntity(const unsigned int uGuid);
protected:
    virtual Asura_Mempool *GetTargetDataMempool() const; // vtable +0x90
    virtual Asura_Mempool *GetMemberDataMempool() const; // vtable +0x94
    virtual Sniper2_SquadTarget *CreateAndReturnSquadTarget(void *pxMemory); // vtable +0x98
    virtual Sniper2_SquadMember *CreateAndReturnSquadMember(void *pxMemory); // vtable +0x9C
    virtual void ReturnMemberData(Sniper2_SquadMember *pxMemberData); // vtable +0xA0
    virtual void ReturnTargetData(Sniper2_SquadTarget *pxSquadData); // vtable +0xA4
    virtual void ClearAllMembers(); // vtable +0xA8
    virtual void ClearAllTargets(); // vtable +0xAC
    virtual void UpdateSquadPosition(); // vtable +0xB0
    virtual Sniper2_SquadMember *AllocateMemberData(); // vtable +0xB4
    virtual Sniper2_SquadTarget *AllocateTargetData(); // vtable +0xB8
    virtual bool GetSquadTargetBestKnowledgePosFromTarget(unsigned int uMemberGuid, Asura_Vector_3 &xPos); // vtable +0xBC
    virtual bool GetSquadTargetBestKnowledgePosFromMember(unsigned int uMemberGuid, Asura_Vector_3 &xPos); // vtable +0xC0
    virtual bool GetSquadTargetBestKnowledgeSenseTypeFromTarget(unsigned int uMemberGuid, int &iSenseType); // vtable +0xC4
    virtual bool GetSquadTargetBestKnowledgeSenseTypeFromMember(unsigned int uMemberGuid, int &iSenseType); // vtable +0xC8
    virtual void SetSquadAllegianceBPHashID(const unsigned int uSquadAllegianceBPHashID); // vtable +0xCC
    virtual void UpdateSquadRoles(); // vtable +0xD0
    virtual void UpdateTransientData(); // vtable +0xD4
    virtual int GetMaxClosers() const; // vtable +0xD8
    virtual int GetMaxFlankers() const; // vtable +0xDC
    void UpdateSquadTargets();
    void AddTarget(const unsigned int uGuid);
    void RemoveTargetFromCollection(const unsigned int uGuid);
    void RemoveTargetFromCollection(Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > &xIterator);
    void RemoveMemberFromCollection(const unsigned int uGuid);
    void RemoveMemberFromCollection(Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > &xIterator);
    bool IsDefaultSquad() const;
    void SetHasHadMembers(bool bVal);
    bool GetHasHadMembers() const;
    void SetShouldUpdateRoles(bool bVal);
    bool CanThrowGrenade() const;
    bool CanPoint() const;
    void SetCanPoint(bool bCanPoint);
    /* 0x0028 */ Asura_Collection_Vector<Sniper2_SquadMember *> m_xMembers;
    /* 0x0038 */ Asura_Collection_Vector<Sniper2_SquadTarget *> m_xTargets;
    /* 0x0048 */ bool m_bUseCoopParams;
private:
    /* 0x004C */ Asura_Vector_3 m_xSquadPosition;
    /* 0x0058 */ unsigned int m_uSquadAllegianceBPHashID;
    /* 0x005C */ float m_fGrenadeThrowTimer;
    /* 0x0060 */ float m_fTargetReevalutionTimer;
    union {
        /* 0x0064 */ unsigned int m_uFlags;
        struct {
            /* 0x0064:0 */ unsigned int m_bIsDefaultSquad : 1;
            /* 0x0064:1 */ unsigned int m_bEliminatedEventSent : 1;
            /* 0x0064:2 */ unsigned int m_bHasHadMembers : 1;
            /* 0x0064:3 */ unsigned int m_bShouldUpdateRoles : 1;
            /* 0x0064:4 */ unsigned int m_bDontDiscardKnowledge : 1;
            /* 0x0064:5 */ unsigned int m_bDontDiscardKnowledge_Coop : 1;
            /* 0x0064:6 */ unsigned int m_bCanPoint : 1;
        };
    };
    /* 0x0068 */ int m_aiSquadRoleLimits[5];
    /* 0x007C */ unsigned int m_uTransientDataUpdateFrameNumber;
    /* 0x0080 */ int m_iMaxFlankers_Coop;
    /* 0x0084 */ int m_iMaxClosers_Coop;
    static unsigned int s_uSquadInfoRenderingGuid;
public:
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_Squad> s_xList;
};
