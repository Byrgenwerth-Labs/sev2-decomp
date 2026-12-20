#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;
class Asura_VolumeGroup;

// pdbx: 0x1578B, 124 bytes, vtable 0x019EC058
class Sniper2_ServerEntity_GamePlayVolume : public Asura_Entity_Server {
public:
    enum GamePlayAreaType {
        NONE_ASSIGNED = 0,
        TIGHT_CORRIDOR = 1,
        LARGE_CORRIDOR = 2,
        SMALL_ROOM = 3,
        LARGE_ROOM = 4,
        OPEN_SPACE = 5,
        IGNORE_GPV = 6,
        MAX_AREA_TYPES = 7,
    };
    enum Flags {
        FLAG_ALL_LISTED_TYPES = 0,
        FLAG_TRIGGERS = 1,
        FLAG_LIGHTS = 2,
        FLAG_PHYSICSOBJECTS = 3,
        FLAGS_PFX = 4,
        FLAG_SOUNDS = 5,
        FLAG_CONTAINERS = 6,
        FLAG_END_ENUM = 7,
    };
    enum {
        MAX_LINKED_GAMEPLAYVOLUMES = 6,
    };
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    virtual bool Contains(const Asura_Vector_3 &xPosition) const; // vtable +0x7C
    unsigned int GetNumberOfVolumes() const;
    Asura_Quat *GetVolumeOrient(unsigned int) const;
    Asura_Volume *GetVolume(unsigned int);
    void AddVolume(Asura_Volume *);
    void RemoveVolume(Asura_Volume *);
    void RemoveVolume(unsigned int);
    void DisplaceVolumes(Asura_Vector_3 &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool CanBeSavedToChunk() const;
    virtual void PostLoadInitialise();
    virtual bool HasClientEntities() const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Asura_Entity *Create(const unsigned int uGuid);
    static Sniper2_ServerEntity_GamePlayVolume *GetVolumeThatContainsPosition(const Asura_Vector_3 &xPosition, const unsigned int uCurrentGPVGuid);
    static Sniper2_ServerEntity_GamePlayVolume *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Sniper2_ServerEntity_GamePlayVolume> *GetList();
    static const char **GetAreaTypeNames();
    void SetPosition(const Asura_Vector_3 &);
    const Asura_Vector_3 &GetPosition() const;
    Asura_VolumeGroup *GetVolumes() const;
    int GetNumVolumes() const;
    unsigned int GetNumCoverPointGuids() const;
    unsigned int GetNumGuardPointGuids() const;
    unsigned int GetNumGS2Guids() const;
    unsigned int GetCoverPointGuid(unsigned int) const;
    unsigned int GetGuardPointGuid(unsigned int) const;
    unsigned int GetGS2Guid(unsigned int) const;
    unsigned int GetLinkedGamePlayVolumeGuid(int iIndex) const;
    void SetLinkedGamePlayVolumeGuid(int, unsigned int);
    unsigned int GetNumLinkedGamePlayVolumes() const;
    void SetNumLinkedGamePlayVolumes(unsigned int);
    unsigned int GetGamePlayAreaType() const;
    void SetGamePlayAreaType(unsigned int);
    void SetBitFlags(int);
    int GetBitFlags();
    bool IncludeAllTypes();
    bool IncludeTriggers();
    bool IncludeLights();
    bool IncludePhysicsObjects();
    bool IncludePFX();
    bool IncludeSounds();
    bool IncludeContainers();
    void SetIncludeAllTypes(bool);
    void SetIncludeTriggers(bool);
    void SetIncludeLights(bool);
    void SetIncludePhysicsObjects(bool);
    void SetIncludePFX(bool);
    void SetIncludeSounds(bool);
    void SetIncludeContainers(bool);
protected:
    Sniper2_ServerEntity_GamePlayVolume(const unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_GamePlayVolume();
    void BuildCoverPointGuidArray();
    void BuildGuardPointGuidArray();
    void BuildGS2GuidArray();
    void ActivateSelectedEntities(bool bActivate);
    /* 0x0028 */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x002C */ int m_iNumVolumes;
    /* 0x0030 */ unsigned int *m_pxCoverPointGuids;
    /* 0x0034 */ unsigned int m_uNumCoverPointGuids;
    /* 0x0038 */ unsigned int *m_pxGuardPointGuids;
    /* 0x003C */ unsigned int m_uNumGuardPointGuids;
    /* 0x0040 */ unsigned int *m_pxGS2Guids;
    /* 0x0044 */ unsigned int m_uNumGS2Guids;
    /* 0x0048 */ Asura_Vector_3 m_xPosition;
    /* 0x0054 */ unsigned int m_eGamePlayAreaType;
    static const char *s_aszAreaTypeNames[7];
    /* 0x0058 */ int m_iBitFlags;
    /* 0x005C */ unsigned int m_puLinkedGamePlayVolumes[6];
    /* 0x0074 */ unsigned int m_uNumLinkedGamePlayVolumes;
    /* 0x0078 */ unsigned int m_uProjectileBlueprintHash;
public:
    typedef Asura_Entity_Server PARENT;
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_GamePlayVolume> s_xList;
};
