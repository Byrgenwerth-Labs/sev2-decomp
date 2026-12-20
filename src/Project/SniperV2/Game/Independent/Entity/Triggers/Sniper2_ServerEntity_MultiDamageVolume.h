#pragma once

#include "Entity/Triggers/Asura_ServerEntity_MultiDamageVolume.h"

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_VolumeGroup;
class Sniper2_ServerEntity_Actor;
class Sniper2_ServerEntity_PhysicalObject;

// pdbx: 0x24D83, 104 bytes, vtable 0x019DD550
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
    static Asura_Entity *Create(const unsigned int uGUID);
    static const Asura_Hashed_List<Sniper2_ServerEntity_MultiDamageVolume> *GetList();
    static Sniper2_ServerEntity_MultiDamageVolume *FindEntity(unsigned int uGuid);
    virtual void ApplyDamage();
    Asura_VolumeGroup *GetVolumeGroup() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsInstantDeathVolume() const;
    bool ContainsEntity(const Sniper2_ServerEntity_PhysicalObject *pxPhysical) const;
    bool IsInverted() const;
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
};

// pdbx: 0x1596F, 4 bytes
class Sniper2_ActorBVH_Damage_Callback {
public:
    Sniper2_ActorBVH_Damage_Callback(Sniper2_ServerEntity_MultiDamageVolume *pxTrigger);
    ~Sniper2_ActorBVH_Damage_Callback();
    void operator()(const Sniper2_ServerEntity_Actor &xActor);
    bool ShouldStop();
protected:
    /* 0x0000 */ Sniper2_ServerEntity_MultiDamageVolume *m_pxOriginatingDamageVol;
};
