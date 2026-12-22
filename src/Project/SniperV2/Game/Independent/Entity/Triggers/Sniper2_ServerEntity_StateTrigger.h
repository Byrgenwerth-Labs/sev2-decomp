#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;

// vtable: 0x019DDA40
class Sniper2_ServerEntity_StateTrigger : public Asura_ServerEntity_Trigger {
protected:
    union {
        /* 0x0028 */ unsigned int m_uStateFlags;
        struct {
            /* 0x0028:0 */ unsigned int m_bOnlySP : 1;
            /* 0x0028:1 */ unsigned int m_bOnlyCoop : 1;
            /* 0x0028:2 */ unsigned int m_bOnlyCompCoop : 1;
            /* 0x0028:3 */ unsigned int m_bOnlyAsymCoop : 1;
            /* 0x0028:4 */ unsigned int m_bWhenTutorialsAreEnabled : 1;
            /* 0x0028:5 */ unsigned int m_bOnlyEasyWeapon : 1;
            /* 0x0028:6 */ unsigned int m_bOnlyMediumWeapon : 1;
            /* 0x0028:7 */ unsigned int m_bOnlyHardWeapon : 1;
            /* 0x0028:8 */ unsigned int m_bOnlyEasyAI : 1;
            /* 0x0028:9 */ unsigned int m_bOnlyMediumAI : 1;
            /* 0x0028:10 */ unsigned int m_bOnlyHardAI : 1;
            /* 0x0028:11 */ unsigned int m_bOnlyEasyTactical : 1;
            /* 0x0028:12 */ unsigned int m_bOnlyMediumTactical : 1;
            /* 0x0028:13 */ unsigned int m_bOnlyHardTactical : 1;
            /* 0x0028:14 */ unsigned int m_bOnlyBulletDrop : 1;
        };
    };
public:
    Sniper2_ServerEntity_StateTrigger(unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_StateTrigger();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static const Asura_Hashed_List<Sniper2_ServerEntity_StateTrigger> *GetList();
    static Asura_Entity *Create(unsigned int uGuid) { return new Sniper2_ServerEntity_StateTrigger(uGuid); } // match: 0x0150F1F0
    static Sniper2_ServerEntity_StateTrigger *FindEntity(unsigned int);
protected:
    virtual bool ShouldTrigger();
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_StateTrigger> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
public:
    typedef Asura_ServerEntity_Trigger PARENT;
};
