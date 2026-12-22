#pragma once

#include "Collections/Deprecated/Asura_List.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Volume/Asura_Volume.h"
#include "Volume/Asura_VolumeGroup.h"
class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;
class Asura_VolumeGroup;
// vtable: 0x019EE898
class Sniper2_ServerEntity_AnchorPoint : public Asura_ServerEntity_Node {
public:
    enum {
        MAX_PATROL_PATH_NAME_SIZE = 32,
    };
    enum OnArrivalAction {
        OAA_REMAIN_ANCHORED = 0,
        OAA_FORGET_ANCHOR = 1,
        OAA_NEW_ANCHOR = 2,
        OAA_ATTACH_TO_GS2NODE = 3,
        OAA_MAX_TYPES = 4,
    };
    enum SpeedTypes {
        ST_NO_OVERRIDE = 0,
        ST_WALK = 1,
        ST_RUN = 2,
        ST_SPRINT = 3,
        MAX_SPEED_TYPES = 4,
    };
    enum HumanoidEnRouteBehaviour {
        HERB_STOP_AND_ENGAGE_THREATS = 0,
        HERB_IGNORE_THREATS = 1,
        HERB_KEEP_MOVING_TO_ANCHOR_BUT_ENGAGE_THREATS = 2,
        MAX_HERB_TYPES = 3,
    };
    enum {
        MIN_SNIPERV2_CHUNK_VERSION = 100,
        CURRENT_CHUNK_VERSION = 100,
    };
    typedef Asura_ServerEntity_Node PARENT;
    Sniper2_ServerEntity_AnchorPoint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_AnchorPoint();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void PostLoadInitialise();
    virtual void Update();
    virtual void OnEntityDeactivate();
    virtual void OnEntityActivate();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    void ActorFinishedWithAnchor(unsigned int uActorGuid);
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
    bool ShouldAutoPatrol();
    bool ShouldDefinedPatrol();































    // match: 0x0162E010
    virtual bool CanBeSavedToChunk() const { return true; }
    // match: 0x0162E050
    virtual bool HasClientEntities() const { return false; }
    static Asura_Entity *Create(unsigned int uGuid);

    static const Asura_Hashed_List<Sniper2_ServerEntity_AnchorPoint> *GetList();
    bool ShouldPatrol();
    void AddActor(unsigned int uActorGuid);
    void ClearActor(unsigned int uActorGuid);





















    // match: 0x014517E0
    static Sniper2_ServerEntity_AnchorPoint *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }











    // match: 0x0162EC80
    Asura_List<unsigned int> &GetAnchoredActorList() { return m_xActorList; }
    static const char **GetOnArrivalTypeNames();
    static const char **GetSpeedTypeNames();
    static const char **GetHumanoidEnRouteBehaviourTypeNames();

    // match: 0x0162EE60
    bool GetUsesVolumes() const { return m_bUseAdvancedVolumes; }
    void SetUsesVolumes(bool);
    float GetRadius() const;
    void SetRadius(float);
    unsigned int GetCurrentWaypointID(unsigned int uPathFinderFlags);


    // match: 0x0162F010
    bool GetLimitActorPathingToAnchor() const { return m_bLimitActorPathingToAnchor; }
    void SetLimitActorPathingToAnchor(bool);
protected:
    /* 0x004C */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x0050 */ int m_iNumVolumes;
    /* 0x0054 */ bool m_bUseAdvancedVolumes;
    /* 0x0055 */ bool m_bLimitActorPathingToAnchor;
    /* 0x0058 */ float m_fRadius;
    /* 0x005C */ Asura_List<unsigned int> m_xActorList;
    static const char *s_aszOAATypeNames[4];
    static const char *s_aszSpeedTypeNames[4];
    static const char *s_aszHERBTypeNames[3];
public:
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_AnchorPoint> s_xList;
};
