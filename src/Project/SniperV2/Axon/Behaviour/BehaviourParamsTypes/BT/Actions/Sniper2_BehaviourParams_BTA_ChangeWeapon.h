#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// pdbx: 0x16EAC, 36 bytes, vtable 0x019D0D48
class Sniper2_BehaviourParams_BTA_ChangeWeapon : public Axon_BehaviourParams_BTA_Base {
public:
    enum SNIPER2_CHANGE_WEAPON_TO_TYPES {
        SNIPER2_CHANGE_WEAPON_TO_RIFLE = 0,
        SNIPER2_CHANGE_WEAPON_TO_PISTOL = 1,
        SNIPER2_CHANGE_WEAPON_TO_OTHER = 2,
        NUM_SNIPER2_CHANGE_WEAPON_TO_TYPES = 3,
    };
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Sniper2_BehaviourParams_BTA_ChangeWeapon(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014ACD20
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014ACD70
    static const char *GetTypeNameStatic() { return "Change Weapon"; }
    /* 0x0020 */ int m_iChangeWeaponToType;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
