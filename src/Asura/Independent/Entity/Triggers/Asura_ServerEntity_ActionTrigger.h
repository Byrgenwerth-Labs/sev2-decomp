#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;

// pdbx: 0x2380C, 48 bytes, vtable 0x01956FD8
class Asura_ServerEntity_ActionTrigger : public Asura_ServerEntity_Trigger {
public:
    Asura_ServerEntity_ActionTrigger(unsigned short usClassification, bool bActive);
    Asura_ServerEntity_ActionTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_ActionTrigger();
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(unsigned int uGuid);
    static void TriggerAction(unsigned int uActionHash);
    // match: 0x00E768A0
    static const Asura_Hashed_List<Asura_ServerEntity_ActionTrigger> *GetList() { return &s_xList; }
    static Asura_ServerEntity_ActionTrigger *FindEntity(unsigned int);
protected:
    virtual bool ShouldTrigger();
    virtual void OnTrigger();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
    /* 0x0028 */ unsigned int m_uActionHash;
    /* 0x002C */ bool m_bTriggerOnce;
    /* 0x002D */ bool m_bShouldTrigger;
private:
    static Asura_Hashed_List<Asura_ServerEntity_ActionTrigger> s_xList;
public:
    typedef Asura_ServerEntity_Trigger PARENT;
};
