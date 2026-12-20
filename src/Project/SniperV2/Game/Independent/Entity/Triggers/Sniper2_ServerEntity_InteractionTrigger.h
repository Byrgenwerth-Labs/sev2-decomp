#pragma once

#include "Entity/Triggers/Asura_ServerEntity_VolumeTrigger.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_NetMsg;

// pdbx: 0x141B6, 128 bytes, vtable 0x019DD320
class Sniper2_ServerEntity_InteractionTrigger : public Asura_ServerEntity_VolumeTrigger {
public:
    typedef Asura_ServerEntity_VolumeTrigger PARENT;
    virtual ~Sniper2_ServerEntity_InteractionTrigger();
    static const Asura_Hashed_List<Sniper2_ServerEntity_InteractionTrigger> *GetList();
    static Sniper2_ServerEntity_InteractionTrigger *FindEntity(unsigned int uGuid);
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HasClientEntities() const;
    virtual bool GetHasCreateMessage() const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual unsigned int GetTriggeringEntity() const; // vtable +0xB8
protected:
    Sniper2_ServerEntity_InteractionTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual unsigned int GetOccupierGuid() const;
    virtual int GetNumOccupiers() const;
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
    static const unsigned int uSNIPER2_INTERACTION_TRIGGER_CHUNK_VERSION;
};

// pdbx: 0x141C5, 4 bytes
class Sniper2_Message_Interaction_Trigger_Triggered {
public:
    Sniper2_Message_Interaction_Trigger_Triggered();
    // match: 0x0151FF90
    void SetTriggeringEntity(unsigned int uEntity) { m_uTriggeringEntity = uEntity; }
    unsigned int GetTriggeringEntity() const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
private:
    /* 0x0000 */ unsigned int m_uTriggeringEntity;
};
