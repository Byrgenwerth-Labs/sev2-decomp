#pragma once
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Triggers/Asura_ServerEntity_VolumeTrigger.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_NetMsg;

// vtable: 0x019DD320
class Sniper2_ServerEntity_InteractionTrigger : public Asura_ServerEntity_VolumeTrigger {
public:
    typedef Asura_ServerEntity_VolumeTrigger PARENT;
    virtual ~Sniper2_ServerEntity_InteractionTrigger();
    static const Asura_Hashed_List<Sniper2_ServerEntity_InteractionTrigger> *GetList();


    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
protected:
    Sniper2_ServerEntity_InteractionTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void OnTrigger();
    virtual void OnUnTrigger();
    /* 0x0060 */ bool m_bUseDirection;
    /* 0x0064 */ float m_fDirectionTolerance;
    /* 0x0068 */ Asura_Vector_3 m_xDirection;
    /* 0x0074 */ unsigned int m_uPromptTextPage;
    /* 0x0078 */ unsigned int m_uPromptTextHash;
    /* 0x007C */ unsigned int m_uTriggeringEntity;
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_InteractionTrigger> s_xList;
    static const unsigned int uSNIPER2_INTERACTION_TRIGGER_CHUNK_VERSION = 2;



public:
    // match: 0x016889D0
    static Sniper2_ServerEntity_InteractionTrigger *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
public:
    // match: 0x0150EFD0
    static Asura_Entity *Create(unsigned int uGuid) {
        Sniper2_ServerEntity_InteractionTrigger *pxEntity = new Sniper2_ServerEntity_InteractionTrigger(SNIPER2_ENTITYCLASS_INTERACTION_TRIGGER, uGuid);
        pxEntity->m_bTriggersOnClient = true;

        return pxEntity;
    }



public:
    // match: 0x015255C0
    virtual bool HasClientEntities() const { return true; }
    // match: 0x01525600
    virtual bool GetHasCreateMessage() const { return true; }
    // match: 0x01525640
    virtual unsigned int GetTriggeringEntity() const { return m_uTriggeringEntity; } // vtable +0xB8
protected:
    // match: 0x01525680
    virtual unsigned int GetOccupierGuid() const { return ASURA_GUID_UNREGISTERED; }
    // match: 0x015256C0
    virtual int GetNumOccupiers() const { return 0; }
};

// pdbx: 0x141C5, 4 bytes
class Sniper2_Message_Interaction_Trigger_Triggered {
public:



















    // match: 0x01526010
    Sniper2_Message_Interaction_Trigger_Triggered() : m_uTriggeringEntity(ASURA_GUID_UNREGISTERED) {}
    // match: 0x0151FF90
    void SetTriggeringEntity(unsigned int uEntity) { m_uTriggeringEntity = uEntity; }
    // match: 0x01525C10
    unsigned int GetTriggeringEntity() const { return m_uTriggeringEntity; }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x01525F30
    static unsigned char GetNumFields() { return 1; }
private:
    /* 0x0000 */ unsigned int m_uTriggeringEntity;
};
