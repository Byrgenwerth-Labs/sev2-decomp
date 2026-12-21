#pragma once

#include "Collections/Deprecated/Asura_List.h"

class Asura_ResizingMempool;
class Asura_Vector_3;

enum Axon_Sound_Type {
    AXON_SOUND_TYPE_NO_TYPE = 0,
    AXON_SOUND_TYPE_FOOTSTEP = 1,
    AXON_SOUND_TYPE_GUNFIRE = 2,
    AXON_SOUND_TYPE_RICOCHET = 3,
    AXON_SOUND_TYPE_EXPLOSION = 4,
    AXON_NUM_SOUND_TYPES = 5,
    AXON_SOUND_TYPE_FIRST_PROJECT_SPECIFIC = 65536
};

// vtable: 0x019C6D28
class Axon_Sound_Registry {
public:
    struct SoundEntry {
        /* 0x0000 */ unsigned int m_uSourceGuid;
        /* 0x0004 */ unsigned int m_uClassification;
        /* 0x0008 */ Asura_Vector_3 m_xPosition;
        /* 0x0014 */ float m_fRange;
        /* 0x0018 */ unsigned int m_uSoundType;
        /* 0x001C */ float m_fLifeTime;
        /* 0x0020 */ unsigned int m_uProjectData;
    };
    Axon_Sound_Registry();
    virtual ~Axon_Sound_Registry(); // vtable +0x00
    virtual void Initialise(); // vtable +0x04
    virtual void Update(); // vtable +0x08
    virtual void Shutdown(); // vtable +0x0C
    virtual void RegisterSound(const unsigned int uSourceGuid, const unsigned int uClassification, const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType, const unsigned int uProjectData); // vtable +0x10
    virtual void Clear(); // vtable +0x14
    static void SetMempoolPageSize(const int);
    static void SetSoundDuration(const float fDuration);
    // match: 0x0188D9D0
    const Asura_List<Axon_Sound_Registry::SoundEntry> &GetEntryList() const { return m_xEntryList; }
protected:
    /* 0x0004 */ Asura_ResizingMempool *m_pxEntryMempool;
    /* 0x0008 */ Asura_ResizingMempool *m_pxListEntryMempool;
    /* 0x000C */ Asura_List<Axon_Sound_Registry::SoundEntry> m_xEntryList;
    static int s_iMempoolPageSize;
    static float s_fSoundDuration;
};

// match: 0x0143A150
inline Axon_Sound_Registry::~Axon_Sound_Registry() { }

// match: 0x0143AB40
inline void Axon_Sound_Registry::SetSoundDuration(const float fDuration) { Axon_Sound_Registry::s_fSoundDuration = fDuration; }
