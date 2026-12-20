#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;

// pdbx: 0x1C7FC, 48 bytes, vtable 0x01957FE8
class Asura_ServerEntity_DynamicMusicTrigger : public Asura_ServerEntity_Trigger {
public:
    enum {
        DYNAMIC_MUSIC_CURRENT_TRIGGER_ENTITY_VERSION = 3,
    };
    enum DMS_TRIGGER_ENTITY_TYPE {
        DMS_TRIGGER_ENTITY_TYPE_TRIGGER = 0,
        DMS_TRIGGER_ENTITY_TYPE_AUTOMATION = 1,
    };
    bool IsTriggerType();
    bool IsAutomationType();
    Asura_ServerEntity_DynamicMusicTrigger(unsigned short usClassification, bool bActive);
    Asura_ServerEntity_DynamicMusicTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_DynamicMusicTrigger();
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_ServerEntity_DynamicMusicTrigger *FindEntity(unsigned int);
protected:
    virtual void OnTrigger();
    virtual bool ShouldTrigger();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static Asura_ServerEntity_DynamicMusicTrigger *FindEntityByHash(unsigned int uHash);
    // match: 0x00E7F5C0
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ in Asura_ServerEntity_DynamicMusicTrigger.obj
    static const Asura_Hashed_List<Asura_ServerEntity_DynamicMusicTrigger> *GetList() { return &s_xList; }
    /* 0x0028 */ unsigned int m_uHash;
    /* 0x002C */ Asura_ServerEntity_DynamicMusicTrigger::DMS_TRIGGER_ENTITY_TYPE m_eType;
public:
    typedef Asura_ServerEntity_Trigger PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_DynamicMusicTrigger> s_xList;
};
