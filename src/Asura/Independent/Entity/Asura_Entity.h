#pragma once

#include "Entity/Asura_Entity_System.h"

class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
template <typename T> class Asura_Classified_List;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity_PeriodicClientUpdateList;
class Asura_Entity_Server;
struct Asura_EventAndMessage;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;

// pdbx: 0x2B43, 24 bytes, vtable 0x01945110
class Asura_Entity {
    friend class Asura_EntityClass_Registry;
public:
    class Status {
    public:
        enum {
            NO_BITS = 0,
            ACTIVE_BIT = 1,
            FROZEN_BIT = 2,
        };
        enum State {
            INACTIVE = 0,
            ACTIVE = 1,
            INACTIVE_AND_FROZEN = 2,
            ACTIVE_BUT_FROZEN = 3,
        };
        Status(Asura_Entity::Status::State eState);
        Status(const bool bActive, const bool bFrozen);
        Status(const Asura_Entity::Status &xOther);
        Status(Asura_Entity::Status xStatus1, Asura_Entity::Status xStatus2);
    private:
        Status();
    public:
        Asura_Entity::Status &operator=(const Asura_Entity::Status &xOther);
        bool operator==(const Asura_Entity::Status &) const;
        bool operator!=(const Asura_Entity::Status &xOther) const;
        void Merge(const Asura_Entity::Status &xOther);
        // match: 0x00E77F60
        void Merge(const Asura_Entity::Status &xStatus1, const Asura_Entity::Status &xStatus2)
        {
            SetActive(xStatus1.IsActive() && xStatus2.IsActive());
            SetFrozen(xStatus1.IsFrozen() || xStatus2.IsFrozen());
        }
        void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
        void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
        void SetState(Asura_Entity::Status::State eState);
        // match: 0x00CAC4F0
        Asura_Entity::Status::State GetState() const { return static_cast<Asura_Entity::Status::State>(m_ucState); }
        void SetActive(const bool bActive);
        bool IsActive() const;
        bool IsInactive() const;
        void SetFrozen(const bool bFrozen);
        bool IsFrozen() const;
        // match: 0x00E6AEF0
        bool IsUnfrozen() const { return !(m_ucState & FROZEN_BIT); }
    private:
        /* 0x0000 */ unsigned char m_ucState;
    };
protected:
    Asura_Entity(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_Entity(); // vtable +0x00
public:
    virtual void SetAsDestroyed(); // vtable +0x04
    bool HasBeenShutdown() const;
    virtual void PreDestructionShutdown(); // vtable +0x08
    bool IsDestroyed() const;
    unsigned int GetGuid() const;
    unsigned short GetClassification() const;
    virtual void PostLoadInitialise(); // vtable +0x0C
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x10
    virtual void Update(); // vtable +0x14
    virtual bool AllowOverwriteOnLoad() const; // vtable +0x18
    unsigned int GetBlueprintHashID() const;
    unsigned int GetBlueprintTypeHashID() const;
    void SetBlueprintHashID(const unsigned int uHashID);
    void SetBlueprintTypeHashID(const unsigned int uHashID);
    void InitFromBlueprint();
    Asura_Blueprint *GetBlueprint() const;
    void SetEntityActive(bool bActive);
    void SetTemplateInstanceActive(bool bActive);
    // match: 0x00CAC460
    bool IsEntityActive() const { return m_xStatus.GetState() == Asura_Entity::Status::ACTIVE && m_xTemplateStatus.GetState() == Asura_Entity::Status::ACTIVE; }
    bool GetEntityActiveIgnoringTemplate() const;
    bool GetTemplateInstanceActive() const;
    void SetEntityFrozen(bool bFrozen);
    void SetTemplateInstanceFrozen(bool bFrozen);
    bool IsEntityFrozen() const;
    bool GetEntityFrozenIgnoringTemplate() const;
    bool GetTemplateInstanceFrozen() const;
    void SetCanBeFrozen(const bool bSet);
    bool CanBeFrozen() const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const; // vtable +0x1C
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const; // vtable +0x20
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData); // vtable +0x24
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const; // vtable +0x28
    virtual void RenderDebugInfo(); // vtable +0x2C
    static void DoRenderDebugInfo();
    virtual bool GetPositionForDialogue(Asura_Vector_3 &xPosition) const; // vtable +0x30
protected:
    void Send(Asura_Message *pxMessage, unsigned int uTo) const;
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint); // vtable +0x34
    // match: 0x00E0F910
    const Asura_Entity::Status &GetStatus() const { return m_xStatus; }
    // match: 0x00E0F950
    const Asura_Entity::Status &GetTemplateStatus() const { return m_xTemplateStatus; }
    void SetStatusFromLoad(Asura_Entity::Status xStatus);
    void SetTemplateInstanceStatusFromLoad(Asura_Entity::Status xStatus);
    void InitialiseClientEntityStatus();
    virtual void OnEntityActivate(); // vtable +0x38
    virtual void OnEntityDeactivate(); // vtable +0x3C
    virtual void OnEntityActivateMessage(); // vtable +0x40
    virtual void OnEntityDeactivateMessage(); // vtable +0x44
    virtual void OnStatusInitialsed(Asura_Entity::Status xNewStatus); // vtable +0x48
    virtual void OnStatusChanged(Asura_Entity::Status xOldStatus, Asura_Entity::Status xNewStatus); // vtable +0x4C
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x50
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x54
    virtual void PostCreateInitialise(); // vtable +0x58
    static void SkipDataInChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x0107F810
    void SetGuid(unsigned int uGuid) { m_uGuid = uGuid; }
    Asura_Entity_PeriodicClientUpdateList *GetPeriodicClientUpdateList() const;
    Asura_Hashed_List<Asura_Entity_Server> *GetConstantClientUpdateList() const;
private:
    /* 0x0004:0 */ unsigned int m_bReadyToBeDestroyed : 1;
    /* 0x0004:1 */ unsigned int m_bStatusInitialised : 1;
    /* 0x0004:2 */ unsigned int m_bHasBeenShutdown : 1;
    /* 0x0004:3 */ unsigned int m_bCanBeFrozen : 1;
    /* 0x0008 */ Asura_Entity::Status m_xStatus;
    /* 0x0009 */ Asura_Entity::Status m_xTemplateStatus;
    /* 0x000A */ unsigned short m_usClassification;
    /* 0x000C */ unsigned int m_uGuid;
    /* 0x0010 */ unsigned int m_uBlueprintHashID;
    /* 0x0014 */ unsigned int m_uBlueprintTypeHashID;
    void AddToDebugRenderList();
    void RemoveFromDebugRenderList();
};

// pdbx: 0x284F, 40 bytes, vtable 0x01945550
class Asura_Entity_Server : public Asura_Entity {
public:
    enum {
        CURRENT_CHUNK_VERSION = 6,
    };
    class SkippedServerData {
    public:
        SkippedServerData();
        ~SkippedServerData();
        // match: 0x00E74AD0
        void SetReadEvents(bool bSet) { m_bReadEvents = bSet; }
        // match: 0x00E74B20
        void TakeOwnershipOfEvents(int &iNumberOfEvents, Asura_EventAndMessage *&pxEvents)
        {
            iNumberOfEvents = m_iNumberOfEvents;
            m_iNumberOfEvents = 0;
            pxEvents = m_pxEvents;
            m_pxEvents = NULL;
        }
        /* 0x0000 */ unsigned int m_uBlueprintHashID;
        /* 0x0004 */ unsigned int m_uBlueprintTypeHashID;
        /* 0x0008 */ Asura_Entity::Status m_xStatus;
        /* 0x0009 */ Asura_Entity::Status m_xTemplateStatus;
        /* 0x000A */ bool m_bCanBeFrozen;
    private:
        /* 0x000C */ int m_iNumberOfEvents;
        /* 0x0010 */ Asura_EventAndMessage *m_pxEvents;
        /* 0x0014 */ bool m_bReadEvents;
    };
    typedef Asura_Entity PARENT;
    virtual ~Asura_Entity_Server();
    virtual bool HasClientEntities() const; // vtable +0x5C
    void SetAlwaysUpdateClient(bool bEnable);
    void SetNeverUpdateClient();
    void SetUpdateClientEveryFrame(bool bEnable);
    bool IsInClientUpdateLists() const;
    int GetClientUpdateMode() const;
    bool GetShouldAddToClientUpdateListWhenActivated() const;
    void RequestClientUpdate();
    void SetNeverUpdates(bool bNeverUpdates);
    bool IsUpdateable() const;
    void SetThisAndClientsAsDestroyed();
    void SendMessagesForEvent(int iEventID);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void PostLoadInitialise();
    virtual bool CanBeSavedToChunk() const; // vtable +0x60
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static void SkipDataInChunkStream(Asura_Chunk_Stream &xStream, Asura_Entity_Server::SkippedServerData *pxSkippedServerData);
    virtual bool IsChunkBufferServerOnly() const; // vtable +0x64
    virtual bool GetCanBeQuicksaved() const; // vtable +0x68
    virtual bool IsDestroyedOnQuickload() const; // vtable +0x6C
    int GetNumEvents() const;
    const Asura_EventAndMessage *GetEvents() const;
    Asura_EventAndMessage *GetEvents();
    virtual bool GetHasCreateMessage() const; // vtable +0x70
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed); // vtable +0x74
    virtual void MakeClientUpdateMessage(); // vtable +0x78
    static Asura_Chunk_Memory_Stream &AcquireCreateStream();
    static Asura_Entity_Server *FindEntity(unsigned int uGuid, bool bIgnoreDestroyedEntities);
    static Asura_Entity_Server *FindObject(unsigned int, bool);
    static const Asura_Classified_List<Asura_Entity_Server> *GetList();
    static const Asura_Classified_List<Asura_Entity_Server> *GetUpdateableList();
    static void DestroyAllEntities();
    static unsigned int GetNumUpdating();
    void AddProxyTriggerGuid(unsigned int uGuid);
    void RemoveProxyTriggerGuid(unsigned int uGuid);
protected:
    Asura_Entity_Server(unsigned short usClassification, unsigned int uGuid);
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
    bool ExpectingBaseEventMessage(unsigned short usMsgID);
    bool SentBaseEventMessage() const;
    // match: 0x00E86BF0
    void SetSentBaseEventMessage(bool bSet) { m_bSentBaseEventMessage = bSet; }
private:
    /* 0x0018 */ int m_iNumberOfEvents;
    /* 0x001C */ Asura_EventAndMessage *m_pxEvents;
    /* 0x0020 */ unsigned int m_uProxyTriggerGuid;
    /* 0x0024:0 */ unsigned int m_bShouldAddToUpdateListWhenActivated : 1;
    /* 0x0024:1 */ unsigned int m_bShouldAddToClientUpdateListWhenActivated : 1;
    /* 0x0024:2 */ unsigned int m_bAlwaysUpdateClient : 1;
    /* 0x0024:3 */ unsigned int m_bIsInServerUpdateableList : 1;
    /* 0x0024:4 */ unsigned int m_bSentBaseEventMessage : 1;
    static Asura_Classified_List<Asura_Entity_Server> s_xList;
    static Asura_Classified_List<Asura_Entity_Server> s_xUpdateableList;
    static Asura_Chunk_Memory_Stream s_xClientCreateStream;
    void AddToList();
    void RemoveFromList();
    void AddToUpdateableList();
    void RemoveFromUpdateableList();
public:
};

// pdbx: 0x2BA6, 40 bytes
class Asura_Entity_Client : virtual public Asura_Entity {
public:
    typedef Asura_Entity PARENT;
    virtual ~Asura_Entity_Client();
    virtual void SetAsDestroyed();
    bool IsUpdateable() const;
    virtual void PostCreateInitialise();
    virtual bool GetCanPlayDialogue() const; // vtable +0x00
    static bool HasRecentlyBeenDestroyed(unsigned int uGuid);
    static Asura_Entity_Client *FindEntity(unsigned int uGuid, bool bIgnoreDestroyedEntities);
    static Asura_Entity_Client *FindObject(unsigned int uGuid, bool bIgnoreDestroyedEntities);
    static const Asura_Classified_List<Asura_Entity_Client> *GetList();
    static const Asura_Classified_List<Asura_Entity_Client> *GetUpdateableList();
    static void DestroyAllEntities();
    static void AddToUpdateableClientList(Asura_Entity_Client *pxEntity);
    static void RemoveFromUpdateableClientList(Asura_Entity_Client *pxEntity);
    static unsigned int GetNumUpdating();
protected:
    Asura_Entity_Client(unsigned short usClassification, unsigned int uGuid);
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
private:
    union {
        struct {
            /* 0x0008:0 */ unsigned int m_bShouldAddToUpdateListWhenActivated : 1;
            /* 0x0008:1 */ unsigned int m_bIsInClientUpdateableList : 1;
        };
        /* 0x0008 */ unsigned int m_uClientFlags;
    };
    static Asura_Classified_List<Asura_Entity_Client> s_xList;
    static Asura_Classified_List<Asura_Entity_Client> s_xUpdateableList;
    void AddToList();
    void RemoveFromList();
    void AddToUpdateableList();
    void RemoveFromUpdateableList();
};

// pdbx: 0x107C, 8 bytes
class Asura_GuidAndUserData {
public:
    enum CONTROL_FLAGS {
        FORCE_CLASSIFICATION = 0,
        NUM_CONTROLFLAGS = 1,
    };
    Asura_GuidAndUserData();
    Asura_GuidAndUserData(const unsigned int uGuid);
    Asura_GuidAndUserData(const unsigned int uGuid, const int iUserData);
    Asura_GuidAndUserData(const unsigned int uGuid, const unsigned int uUserData);
    bool operator==(const Asura_GuidAndUserData &xRHS) const;
    bool operator!=(const Asura_GuidAndUserData &xRHS) const;
    void SetForceClassification(bool bVal);
    bool GetForceClassification();
    /* 0x0000 */ unsigned int m_uGuid;
    union {
        /* 0x0004 */ int m_iUserData;
        /* 0x0004 */ unsigned int m_uUserData;
        struct {
            /* 0x0004 */ unsigned short m_usClassification;
            /* 0x0006 */ unsigned short m_usControlFlags;
        };
    };
};

// guess: Asura_Classified_List_Node: read by 6 modules; narrowest common header (571 readers)
// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Classified_List_Node {
public:
    /* 0x0000 */ T *m_pxObject;
    /* 0x0004 */ unsigned short m_usClassification;
    /* 0x0006 */ unsigned short m_usIsDeleted;
    /* 0x0008 */ Asura_Classified_List_Node<T> *m_pxPrev;
    /* 0x000C */ Asura_Classified_List_Node<T> *m_pxNext;
};


























































// match: 0x00D6DFD0
inline void Asura_Entity::Status::Merge(const Asura_Entity::Status &xOther)
{
    if (xOther.IsInactive()) {

        SetActive(false);
    }
    if (xOther.IsFrozen()) {

        SetFrozen(true);
    }
}






// match: 0x00D72880
inline Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Entity::Status &xStatus)
{
    xStatus.WriteToChunkStream(xStream);
    return xStream;
}
// match: 0x00D76120
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Entity::Status &xStatus)
{
    xStatus.ReadFromChunkStream(xStream);
    return xStream;
}

































// match: 0x00D6FEB0
inline bool Asura_Entity_Server::HasClientEntities() const { return true; }























// match: 0x0107B7F0
inline bool Asura_Entity_Server::GetShouldAddToClientUpdateListWhenActivated() const { return m_bShouldAddToClientUpdateListWhenActivated; }









// match: 0x00D730A0
inline bool Asura_Entity_Server::IsUpdateable() const { return m_bIsInServerUpdateableList != 0; }


















// match: 0x00D6FEF0
inline bool Asura_Entity_Server::CanBeSavedToChunk() const { return false; }




















// match: 0x00DBF1A0
inline Asura_Entity_Server::SkippedServerData::SkippedServerData()
    : m_uBlueprintHashID(0u), m_uBlueprintTypeHashID(0u), m_xStatus(false, false), m_xTemplateStatus(false, false), m_bCanBeFrozen(true), m_iNumberOfEvents(0), m_pxEvents(NULL), m_bReadEvents(false)
{
}




























// match: 0x00D6FF30
inline bool Asura_Entity_Server::IsChunkBufferServerOnly() const { return false; }
// match: 0x00D6FF70
inline bool Asura_Entity_Server::GetCanBeQuicksaved() const { return true; }



// match: 0x00D6FFB0
inline bool Asura_Entity_Server::IsDestroyedOnQuickload() const { return true; }





// match: 0x00E37820
inline int Asura_Entity_Server::GetNumEvents() const { return m_iNumberOfEvents; }
// match: 0x00E37860
inline Asura_EventAndMessage *Asura_Entity_Server::GetEvents() { return m_pxEvents; }






















// match: 0x00D45420
inline const Asura_Classified_List<Asura_Entity_Server> *Asura_Entity_Server::GetList() { return &Asura_Entity_Server::s_xList; }

















































// match: 0x00D81FB0
inline bool Asura_Entity_Server::SentBaseEventMessage() const { return m_bSentBaseEventMessage; }








































































// match: 0x00D73C60
inline bool Asura_Entity_Client::IsUpdateable() const { return (m_uClientFlags >> 1 & 1) != 0; }



// match: 0x00D73700
inline bool Asura_Entity_Client::GetCanPlayDialogue() const { return true; }








// match: 0x00D6F080
inline const Asura_Classified_List<Asura_Entity_Client> *Asura_Entity_Client::GetList() { return &Asura_Entity_Client::s_xList; }











// match: 0x00DADF30
inline void Asura_Entity_Client::AddToUpdateableClientList(Asura_Entity_Client *pxEntity)
{
    pxEntity->AddToUpdateableList();
}
// match: 0x00DAD3A0
inline void Asura_Entity_Client::RemoveFromUpdateableClientList(Asura_Entity_Client *pxEntity) { pxEntity->RemoveFromUpdateableList(); }




















































// match: 0x00C7FEE0
inline Asura_GuidAndUserData::Asura_GuidAndUserData()
    : m_uGuid(999u), m_iUserData(0)
{ }

// match: 0x00C82AC0
inline Asura_GuidAndUserData::Asura_GuidAndUserData(const unsigned int uGuid, const int iUserData)
    : m_uGuid(uGuid), m_iUserData(iUserData)
{
}
// match: 0x0144CFF0
inline Asura_GuidAndUserData::Asura_GuidAndUserData(const unsigned int uGuid, const unsigned int uUserData)
    : m_uGuid(uGuid), m_iUserData(uUserData)
{
}
// match: 0x00C873E0
inline bool Asura_GuidAndUserData::operator==(const Asura_GuidAndUserData &xRHS) const
{
    return (m_uGuid == xRHS.m_uGuid && m_iUserData == xRHS.m_iUserData);
}
// match: 0x018377D0
inline bool Asura_GuidAndUserData::operator!=(const Asura_GuidAndUserData &xRHS) const { return !(*this == xRHS); }



// match: 0x0144A000
inline void Asura_GuidAndUserData::SetForceClassification(bool bVal)
{
    if (bVal) {
        m_usControlFlags = static_cast<unsigned short>(m_usControlFlags | 1);
        return;
    }
    m_usControlFlags = static_cast<unsigned short>(m_usControlFlags & 0xFFFFFFFE);
}
