#pragma once
#include "Core/Asura_HashedList.h"
#include "Entity/Triggers/Asura_ServerEntity_MultiDamageVolume.h"
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_VolumeGroup;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_PhysicalObject;

// guess: SNIPER2_MULTIDAMAGEVOLUME_TYPES: by its name; its type record stands among those of a unit that reads this header
enum SNIPER2_MULTIDAMAGEVOLUME_TYPES { SNIPER2_DAMAGEVOLUMETYPE_PLAYER = 0, SNIPER2_DAMAGEVOLUMETYPE_ACTOR = 1, NUM_SNIPER2_DAMAGEVOLUMETYPES = 2, SNIPER2_DAMAGEVOLUMETYPE_INVALID = 2 }; // pdbx: 0x15703, 4 bytes
// vtable: 0x019DD550
class Sniper2_ServerEntity_MultiDamageVolume : public Asura_ServerEntity_MultiDamageVolume {
public:
    enum {
        INVALID_CHUNK_VERSION = 0,
        PRE_SNIPER2_VERSION = 3,
        CURRENT_CHUNK_VERSION = 6,
    };
    Sniper2_ServerEntity_MultiDamageVolume(unsigned int uGuid);
    Sniper2_ServerEntity_MultiDamageVolume(Asura_Bounding_Box &xBox, bool bInitiallyActive);
    virtual ~Sniper2_ServerEntity_MultiDamageVolume();


























    // match: 0x0150F150
    static Asura_Entity *Create(const unsigned int uGUID) { return new Sniper2_ServerEntity_MultiDamageVolume(uGUID); }
    // match: 0x0160EBA0
    static const Asura_Hashed_List<Sniper2_ServerEntity_MultiDamageVolume> *GetList() { return &s_xList; }
    // match: 0x015408B0
    static Sniper2_ServerEntity_MultiDamageVolume *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    virtual void ApplyDamage();
    // match: 0x01526DC0
    Asura_VolumeGroup *GetVolumeGroup() const { return m_pxVolumeGroup; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01540910
    bool IsInstantDeathVolume() const { return m_bInstantDeath; }
    bool ContainsEntity(const Sniper2_ServerEntity_PhysicalObject *pxPhysical) const;
    // match: 0x01526E00
    bool IsInverted() const { return m_bInverted; }
    void ApplyDamageToActor(const Sniper2_ServerEntity_Actor *pxActor);
protected:
    /* 0x0058 */ float m_fDamageFrequency;
    /* 0x005C */ bool m_bInverted;
    /* 0x0060 */ unsigned int m_uDamageType;
public:
    typedef Asura_ServerEntity_MultiDamageVolume PARENT;
private:
    void Initialise();
    static Asura_Hashed_List<Sniper2_ServerEntity_MultiDamageVolume> s_xList;
    /* 0x0064 */ float m_fTimeToNextCheck;
public:
}; // pdbx: 0x1596F, 4 bytes (Sniper2_ActorBVH_Damage_Callback)
class Sniper2_ActorBVH_Damage_Callback { public:
    // match: 0x01526E40
    ~Sniper2_ActorBVH_Damage_Callback() { }
    Sniper2_ActorBVH_Damage_Callback(Sniper2_ServerEntity_MultiDamageVolume *pxTrigger);
    void operator()(const Sniper2_ServerEntity_Actor &xActor);
    // match: 0x015285A0
    bool ShouldStop() { return false; }
protected:
    /* 0x0000 */ Sniper2_ServerEntity_MultiDamageVolume *m_pxOriginatingDamageVol;
};
