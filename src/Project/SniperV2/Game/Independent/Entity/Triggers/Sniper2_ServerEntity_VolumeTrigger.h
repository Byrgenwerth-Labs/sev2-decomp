#pragma once

#include "Entity/Triggers/Asura_ServerEntity_VolumeTrigger.h"

#define iSNIPER2_VOLUME_TRIGGER_CHUNK_VERSION 1

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_PhysicalObject;


// guess: SNIPER2_VOLUMETRIGGER_TYPES: read by 10 modules; narrowest common header (10 readers)
enum SNIPER2_VOLUMETRIGGER_TYPES {
    SNIPER2_VTT_SPECIFICGUID = 0,
    SNIPER2_VTT_PLAYER_ANY = 1,
    SNIPER2_VTT_ACTOR = 2,
    SNIPER2_VTT_SPECIFIC_VEHICLE = 3,
    SNIPER2_VTT_PLAYER_ALL = 4,
    SNIPER2_VTT_PLAYER_1 = 5,
    SNIPER2_VTT_PLAYER_2 = 6,
    SNIPER2_VTT_PLAYER_SPOTTER = 7,
    SNIPER2_VTT_PLAYER_SNIPER = 8,
    SNIPER2_VTT_AI_ACTOR_ANY = 9,
    SNIPER2_VTT_TRIP_MINE_PART = 10,
    NUM_SNIPER2_VOLUMETRIGGER_TYPES = 11,
};

// vtable: 0x019DDC10
class Sniper2_ServerEntity_VolumeTrigger : public Asura_ServerEntity_VolumeTrigger {
public:
    Sniper2_ServerEntity_VolumeTrigger(unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_VolumeTrigger();
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void PostLoadInitialise();






    // match: 0x0160ECA0
    static const Asura_Hashed_List<Sniper2_ServerEntity_VolumeTrigger> *GetList() { return &s_xList; }

    static Sniper2_ServerEntity_VolumeTrigger *FindEntity(unsigned int);















    // match: 0x0150EF30
    static Asura_Entity *Create(unsigned int uGuid) { return new Sniper2_ServerEntity_VolumeTrigger(uGuid); }
    unsigned int GetTriggeringEntity();
    void SetTriggerType(SNIPER2_VOLUMETRIGGER_TYPES);
    void SetRotateWithParent(bool);
    bool ContainsEntity(const Sniper2_ServerEntity_PhysicalObject *pxPhysical) const;
protected:
    virtual unsigned int GetOccupierGuid() const;
    virtual int GetNumOccupiers() const;
    /* 0x0060 */ unsigned int m_uTriggerTypeFlags;
    /* 0x0064 */ unsigned int m_uSpecificVehicleGuid;
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_VolumeTrigger> s_xList;
public:
    typedef Asura_ServerEntity_VolumeTrigger PARENT;
};


class Sniper2_ActorBVH_Test_Callback {
public:
    Sniper2_ActorBVH_Test_Callback(const Sniper2_ServerEntity_VolumeTrigger *pxTrigger);
    // match: 0x0152BAB0
    ~Sniper2_ActorBVH_Test_Callback() { }
























    void operator()(const Sniper2_ServerEntity_Actor &xActor);
    // match: 0x0152DA50
    bool ShouldStop() { return m_uResultGuid != ASURA_GUID_UNREGISTERED; }
    // match: 0x0152BAF0
    unsigned int GetResultGuid() { return m_uResultGuid; }
protected:
    /* 0x0000 */ const Sniper2_ServerEntity_VolumeTrigger *m_pxOriginatingTrigger;
    /* 0x0004 */ unsigned int m_uResultGuid;
};
