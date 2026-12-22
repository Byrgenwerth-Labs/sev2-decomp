#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Core/Asura_HashedList.h"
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

// vtable: 0x019EEA40
// pdbx: 0x14B0F, 64 bytes, vtable 0x019EEA40
class Sniper2_SquadMember {
public:
    Sniper2_SquadMember();
    // match: 0x0162FC40
    virtual ~Sniper2_SquadMember() {} // vtable +0x00
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    virtual void Reset(); // vtable +0x0C
    virtual void Update(); // vtable +0x10
    void ResetKnowledgeData();
    // match: 0x01636B30
    int GetTargetKnowledgeSenseType() const { return m_iTargetKnowledgeSenseType; }
    // match: 0x016367C0
    float GetTargetAge() const { return m_fThreatAge; }
    float GetTargetDistance() const { return m_fDistToThreat; }
    unsigned int GetGuid() const { return m_uGuid; } // match: 0x0157F410
    // match: 0x016305E0
    unsigned int GetTargetGuid() const { return m_uTargetGuid; }
    // match: 0x01636800
    const Asura_Vector_3 &GetTargetPosition() const { return m_xThreatPosition; }
    // match: 0x016346E0
    Sniper2_ServerEntity_Actor *GetActor() const { return m_pxActor; }
    // match: 0x0157F450
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x01634720
    const Asura_Enum_Wrapper &GetCurrentRole() const { return m_xCurrentRole; }
    // match: 0x016325D0
    bool HasRequestedRoleChange() const { return m_bHasRequestedRoleChange; }
    // match: 0x016351C0
    void SetGuid(const unsigned int uGuid) { m_uGuid = uGuid; }
    // match: 0x01634760
    void SetTargetGuid(const unsigned int uGuid) { m_uTargetGuid = uGuid; }
    void SetTargetPosition(const Asura_Vector_3 &xPos) { m_xThreatPosition = xPos; } // match: 0x0163ED40
    void SetTargetAge(const float fAge) { m_fThreatAge = fAge; }
    void SetDistanceToTarget(const float fDist) { m_fDistToThreat = fDist; }
    void SetTargetKnowledgeSenseType(const int iType) { m_iTargetKnowledgeSenseType = iType; }
    // match: 0x016347B0
    void ResetRoleChangeRequest() { m_bHasRequestedRoleChange = 0; }
    // match: 0x01634800
    void SetCurrentRole(const Asura_Enum_Wrapper &xCurrentRole) { m_xCurrentRole = xCurrentRole; }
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
// vtable: 0x019EF0E8
// pdbx: 0x14B2A, 56 bytes, vtable 0x019EF0E8
class Sniper2_SquadTarget {
public:
    // match: 0x01637260
    Sniper2_SquadTarget(Sniper2_ServerEntity_Squad &xOwnerSquad)
        : m_xOwnerSquad(xOwnerSquad)
        , m_uGuid(999u)
        , m_fBestKnowledgeTime(0.0f)
        , m_xBestKnowledgePosition(Asura_Maths::ZeroVector3)
        , m_xBestKnowledgeFootPosition(Asura_Maths::ZeroVector3)
        , m_iBestKnowledgeSenseType(-1)
        , m_uSourceOfKnowledge(999u)
        , m_uSoundID(0u)
        , m_bDataGathered(false)
        , m_bToBeDeleted(false)
    {}
    // match: 0x01637400
    virtual ~Sniper2_SquadTarget() {} // vtable +0x00
    virtual void Update(); // vtable +0x04
    // match: 0x01637350
    virtual void Initialise() {} // vtable +0x08
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x0C
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x10
    virtual void UpdateTargetsBestKnowledgeData(const Sniper2_Knowledge *pxKnowledge, unsigned int uSourceOfKnowledge); // vtable +0x14
    // match: 0x016359D0
    void SetGuid(const unsigned int uGuid) { m_uGuid = uGuid; }
    // match: 0x01630CD0
    void SetBestKnowledgeTime(const float fStamp) { m_fBestKnowledgeTime = fStamp; }
    // match: 0x01630D20
    void SetBestKnowledgePosition(const Asura_Vector_3 &xPos) { m_xBestKnowledgePosition = xPos; }
    // match: 0x01630D80
    void SetBestKnowledgeFootPosition(const Asura_Vector_3 &xPos) { m_xBestKnowledgeFootPosition = xPos; }
    // match: 0x01630DE0
    void SetBestKnowledgeSenseType(const int iType) { m_iBestKnowledgeSenseType = iType; }
    // match: 0x01630E30
    void SetSourceOfKnowledge(const unsigned int uGuid) { m_uSourceOfKnowledge = uGuid; }
    // match: 0x01630E80
    void SetBestKnowledgeSoundID(const unsigned int uSoundID) { m_uSoundID = uSoundID; }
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
    // match: 0x016327F0
    bool IsToBeDeleted() const { return m_bToBeDeleted; }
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

// vtable: 0x019EEB30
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
    // match: 0x01631070
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x016310B0
    virtual bool HasClientEntities() const { return false; }
    virtual void Update();
    virtual void PreDestructionShutdown();
    virtual void AddMember(const unsigned int uGuid); // vtable +0x7C
    virtual void RemoveMember(const unsigned int uGuid); // vtable +0x80
    virtual bool CanBeAddedToThisSquad(const unsigned int uEntityGuid); // vtable +0x84
    // match: 0x016310F0
    virtual bool DoesSquadShareKnowledge() const { return false; } // vtable +0x88
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    // match: 0x01630920
    unsigned int GetSquadAllegianceBPHashID() const { return m_uSquadAllegianceBPHashID; }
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
    // match: 0x01638470
    unsigned int GetNumSquadTargets() const { return m_xTargets.GetSize(); }
    Sniper2_SquadTarget *GetSquadTarget(const unsigned int uGuid);
    const Sniper2_SquadTarget *GetSquadTarget(const unsigned int uGuid) const;
    Sniper2_SquadMember *GetSquadMember(const unsigned int uGuid);
    const Sniper2_SquadMember *GetSquadMember(const unsigned int uGuid) const;
    // match: 0x016363C0
    const Asura_Vector_3 &GetSquadPosition() const { return m_xSquadPosition; }
    // match: 0x0157F490
    const Asura_Collection_Vector<Sniper2_SquadMember *> &GetMemberCollection() const { return m_xMembers; }
    const Asura_Collection_Vector<Sniper2_SquadTarget *> &GetTargetCollection() const { return m_xTargets; }
    // match: 0x01631130
    virtual void AddNodeToSearchedList(const unsigned int /*uNodeGuid*/) {} // vtable +0x8C
    bool ShouldMemberDiscardKnowledge() const;
    virtual void RenderDebugInfo();
    static void RenderAllSquads();
    static unsigned int GetSquadInfoRenderGuid();
    static void SetSquadInfoRenderGuid(unsigned int);
    // match: 0x01638760
    static Asura_Hashed_List<Sniper2_ServerEntity_Squad> *GetList() { return &s_xList; }
    // match: 0x0145B260
    static Sniper2_ServerEntity_Squad *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
protected:
    // match: 0x01631170
    virtual Asura_Mempool *GetTargetDataMempool() const { return NULL; } // vtable +0x90
    // match: 0x016311B0
    virtual Asura_Mempool *GetMemberDataMempool() const { return NULL; } // vtable +0x94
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
    // match: 0x016311F0
    virtual void SetSquadAllegianceBPHashID(const unsigned int uSquadAllegianceBPHashID) { m_uSquadAllegianceBPHashID = uSquadAllegianceBPHashID; } // vtable +0xCC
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
    bool IsDefaultSquad() const { return m_bIsDefaultSquad ? true : false; } // match: 0x0163C440
    // match: 0x01632610
    void SetHasHadMembers(bool bVal) { m_bHasHadMembers = bVal; }
    bool GetHasHadMembers() const { return m_bHasHadMembers; }
    // match: 0x0163F160
    void SetShouldUpdateRoles(bool bVal) { m_bShouldUpdateRoles = bVal; }
    bool CanThrowGrenade() const;
    // match: 0x01636400
    bool CanPoint() const { return m_bCanPoint; }
    // match: 0x01636540
    void SetCanPoint(bool bCanPoint) { m_bCanPoint = bCanPoint; }
    /* 0x0028 */ Asura_Collection_Vector<Sniper2_SquadMember *> m_xMembers;
    /* 0x0038 */ Asura_Collection_Vector<Sniper2_SquadTarget *> m_xTargets;
    /* 0x0048 */ bool m_bUseCoopParams;
private:
    /* 0x004C */ Asura_Vector_3 m_xSquadPosition;
    /* 0x0058 */ unsigned int m_uSquadAllegianceBPHashID;
    /* 0x005C */ float m_fGrenadeThrowTimer;
    /* 0x0060 */ float m_fTargetReevalutionTimer;
protected: // m_bShouldUpdateRoles is set directly by Sniper2_ServerEntity_Squad_Infantry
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
private:
    /* 0x0068 */ int m_aiSquadRoleLimits[5];
    /* 0x007C */ unsigned int m_uTransientDataUpdateFrameNumber;
    /* 0x0080 */ int m_iMaxFlankers_Coop;
    /* 0x0084 */ int m_iMaxClosers_Coop;
    static unsigned int s_uSquadInfoRenderingGuid;
    static Asura_Hashed_List<Sniper2_ServerEntity_Squad> s_xList;
};
// addr: 0x01A368D4
extern const char *s_aszSniper2SquadRoleStrings[5];
