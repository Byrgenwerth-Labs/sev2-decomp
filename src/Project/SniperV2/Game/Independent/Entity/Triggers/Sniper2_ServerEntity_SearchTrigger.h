#pragma once
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Triggers/Sniper2_ServerEntity_InteractionTrigger.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_NetMsg;

// vtable: 0x019DD838
class Sniper2_ServerEntity_SearchTrigger : public Sniper2_ServerEntity_InteractionTrigger {
public:
    typedef Sniper2_ServerEntity_InteractionTrigger PARENT;
    virtual ~Sniper2_ServerEntity_SearchTrigger();
    static const Asura_Hashed_List<Sniper2_ServerEntity_SearchTrigger> *GetList();
    static Sniper2_ServerEntity_SearchTrigger *FindEntity(unsigned int);























    // match: 0x0150F090
    static Asura_Entity *Create(unsigned int uGuid) {
        Sniper2_ServerEntity_SearchTrigger *pxEntity = new Sniper2_ServerEntity_SearchTrigger(SNIPER2_ENTITYCLASS_SEARCH_TRIGGER, uGuid);
        pxEntity->m_bTriggersOnClient = true;

        return pxEntity;
    }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x01528AB0
    virtual unsigned int GetTriggeringEntity() const { return m_uSearchingEntity; }
    bool UsedForSearchingParts() const;
    bool UsedForPlacingParts() const;
protected:
    Sniper2_ServerEntity_SearchTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void OnTrigger();
    virtual void OnUnTrigger();
    virtual void OnStartSearch(unsigned int uSearchingEntity); // vtable +0xBC
    virtual void OnCancelSearch(); // vtable +0xC0
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_SearchTrigger> s_xList;
    static const unsigned int uSNIPER2_SEARCH_TRIGGER_CHUNK_VERSION = 1;
    /* 0x0080 */ float m_fMaxHoldTime;
    /* 0x0084 */ unsigned int m_uSearchingEntity;
    /* 0x0088 */ bool m_bSearching;
    /* 0x0089 */ bool m_bIsSearched;
    /* 0x008A */ bool m_bIsPlaced;
public:
}; class Sniper2_Message_Search_Trigger_Begin_Search { public: // pdbx: 0x16376, 4 bytes
    // match: 0x015294B0
    Sniper2_Message_Search_Trigger_Begin_Search() : m_uSearchingEntity(ASURA_GUID_UNREGISTERED) {}
    // match: 0x01521290
    void SetSearchingEntity(unsigned int uEntity) { m_uSearchingEntity = uEntity; }
    // match: 0x01521170
    unsigned int GetSearchingEntity() const { return m_uSearchingEntity; }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x015293D0
    // Sniper2_Message_Search_Trigger_Begin_Search::GetNumFields
    static unsigned char GetNumFields() { return 1; }
private:
    /* 0x0000 */ unsigned int m_uSearchingEntity;
};
