#pragma once

#include "Entity/Locations/Asura_ServerEntity_Node.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;
class Asura_VolumeGroup;

// pdbx: 0x1568D, 100 bytes, vtable 0x019EC340
class Sniper2_ServerEntity_SoundMasker : public Asura_ServerEntity_Node {
public:
    enum FlagsSoundTypes {
        FLAG_ALL_SOUND_TYPES = 0,
        FLAG_SOUND_TYPE_FOOTSTEP = 1,
        FLAG_SOUND_TYPE_GUNFIRE = 2,
        FLAG_SOUND_TYPE_RICOCHET = 3,
        FLAG_SOUND_TYPE_EXPLOSION = 4,
        FLAG_SOUND_TYPE_THROWN_OBJECT = 5,
        FLAG_SOUND_TYPE_SNIPER_FIRE = 6,
        FLAG_SOUND_TYPE_SNIPER_RICOCHET = 7,
        FLAG_SOUND_TYPE_ENVIRONMENTAL = 8,
        FLAG_SOUND_TYPE_GRENADE = 9,
        FLAG_END_ENUM = 10,
    };
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_ServerEntity_Node PARENT;
    Sniper2_ServerEntity_SoundMasker(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_SoundMasker();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void PostLoadInitialise();
    virtual void Update();
    virtual bool HasClientEntities() const;
    static Asura_Entity *Create(unsigned int uGuid);
    static Sniper2_ServerEntity_SoundMasker *FindEntity(unsigned int);
    static const Asura_Hashed_List<Sniper2_ServerEntity_SoundMasker> *GetList();
    virtual bool Contains(const Asura_Vector_3 &xPosition) const; // vtable +0x84
    unsigned int GetNumberOfVolumes() const;
    Asura_Quat *GetVolumeOrient(unsigned int) const;
    Asura_Volume *GetVolume(unsigned int);
    void AddVolume(Asura_Volume *);
    void RemoveVolume(Asura_Volume *);
    void RemoveVolume(unsigned int);
    void DisplaceVolumes(Asura_Vector_3 &);
    Asura_VolumeGroup *GetVolumes() const;
    int GetNumVolumes() const;
    unsigned int GetAttachedToGuid() const;
    void SetAttachedToGuid(unsigned int);
    bool GetUsesAdvancedVolumes() const;
    void SetUsesAdvancedVolumes(bool);
    float GetRadius() const;
    void SetRadius(float);
    int GetBitFlags();
    void SetBitFlags(int);
    bool IncludeAllSoundTypes();
    bool IncludeFootStepSounds();
    bool IncludeGunfireSounds();
    bool IncludeRicochetSounds();
    bool IncludeExplosionSounds();
    bool IncludeThrownObjectSounds();
    bool IncludeSniperFireSounds();
    bool IncludeSniperRicochetSounds();
    bool IncludeEnviromentalSounds();
    bool IncludeGrenadeSounds();
    void SetIncludeAllSoundTypes(bool);
    void SetIncludeFootStepSounds(bool);
    void SetIncludeGunfireSounds(bool);
    void SetIncludeRicochetSounds(bool);
    void SetIncludeExplosionSounds(bool);
    void SetIncludeThrownObjectSounds(bool);
    void SetIncludeSniperFireSounds(bool);
    void SetIncludeSniperRicochetSounds(bool);
    void SetIncludeEnviromentalSounds(bool);
    void SetIncludeGrenadeSounds(bool);
    static bool ShouldMaskSoundType(const Asura_Vector_3 &xPosition, unsigned int uSoundType);
    bool DoesMaskSound(unsigned int uSoundType);
private:
    /* 0x004C */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x0050 */ int m_iNumVolumes;
    /* 0x0054 */ bool m_bUseAdvancedVolumes;
    /* 0x0058 */ float m_fRadius;
    /* 0x005C */ unsigned int m_uAttachedToGuid;
    /* 0x0060 */ int m_iBitFlags;
public:
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_SoundMasker> s_xList;
};
