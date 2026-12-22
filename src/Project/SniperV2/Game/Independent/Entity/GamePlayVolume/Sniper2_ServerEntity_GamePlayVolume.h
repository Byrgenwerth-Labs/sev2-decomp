#pragma once

#include "Entity/Asura_Entity.h"
#include "Volume/Asura_VolumeGroup.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;















// vtable: 0x019EC058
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






    // match: 0x0160D860
    virtual bool Contains(const Asura_Vector_3 &xPosition) const { return m_pxVolumeGroup->Contains(xPosition); } // vtable +0x7C
    // match: 0x0160EDE0
    unsigned int GetNumberOfVolumes() const { return m_pxVolumeGroup->GetNumberOfVolumes(); }
    Asura_Quat *GetVolumeOrient(unsigned int) const;
    Asura_Volume *GetVolume(unsigned int);
    void AddVolume(Asura_Volume *);
    void RemoveVolume(Asura_Volume *);
    void RemoveVolume(unsigned int);
    void DisplaceVolumes(Asura_Vector_3 &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);



    // match: 0x0160D8C0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void PostLoadInitialise();
    // match: 0x0160D900
    virtual bool HasClientEntities() const { return false; }
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Asura_Entity *Create(const unsigned int uGuid);
    static Sniper2_ServerEntity_GamePlayVolume *GetVolumeThatContainsPosition(const Asura_Vector_3 &xPosition, const unsigned int uCurrentGPVGuid);












    // match: 0x0160F800
    static Sniper2_ServerEntity_GamePlayVolume *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    // match: 0x0160F860
    static const Asura_Hashed_List<Sniper2_ServerEntity_GamePlayVolume> *GetList() { return &s_xList; }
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





    // match: 0x0160F8A0
    unsigned int GetLinkedGamePlayVolumeGuid(int iIndex) const { return m_puLinkedGamePlayVolumes[iIndex]; }
    void SetLinkedGamePlayVolumeGuid(int, unsigned int);
    // match: 0x0160F8F0
    unsigned int GetNumLinkedGamePlayVolumes() const { return m_uNumLinkedGamePlayVolumes; }
    void SetNumLinkedGamePlayVolumes(unsigned int);
    // match: 0x0160F930
    unsigned int GetGamePlayAreaType() const { return m_eGamePlayAreaType; }
    void SetGamePlayAreaType(unsigned int);
    void SetBitFlags(int);
    int GetBitFlags();
    // match: 0x0160E900
    bool IncludeAllTypes() { return (m_iBitFlags & (1 << FLAG_ALL_LISTED_TYPES)) ? true : false; }
    // match: 0x0160E950
    bool IncludeTriggers() { return (m_iBitFlags & (1 << FLAG_TRIGGERS)) ? true : false; }
    // match: 0x0160E9A0
    bool IncludeLights() { return (m_iBitFlags & (1 << FLAG_LIGHTS)) ? true : false; }
    // match: 0x0160E9F0
    bool IncludePhysicsObjects() { return (m_iBitFlags & (1 << FLAG_PHYSICSOBJECTS)) ? true : false; }
    // match: 0x0160EA40
    bool IncludePFX() { return (m_iBitFlags & (1 << FLAGS_PFX)) ? true : false; }
    bool IncludeSounds();
    // match: 0x0160EA90
    bool IncludeContainers() { return (m_iBitFlags & (1 << FLAG_CONTAINERS)) ? true : false; }
    void SetIncludeAllTypes(bool);
    void SetIncludeTriggers(bool);
    void SetIncludeLights(bool);
    void SetIncludePhysicsObjects(bool);
    void SetIncludePFX(bool);
    void SetIncludeSounds(bool);
    void SetIncludeContainers(bool);
    enum {
        MAX_LINKED_GAMEPLAYVOLUMES = 6,
    };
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
    static const char *s_aszAreaTypeNames[MAX_AREA_TYPES];
    /* 0x0058 */ int m_iBitFlags;
    /* 0x005C */ unsigned int m_puLinkedGamePlayVolumes[MAX_LINKED_GAMEPLAYVOLUMES];
    /* 0x0074 */ unsigned int m_uNumLinkedGamePlayVolumes;
    /* 0x0078 */ unsigned int m_uProjectileBlueprintHash;
public:
    typedef Asura_Entity_Server PARENT;
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_GamePlayVolume> s_xList;
};
