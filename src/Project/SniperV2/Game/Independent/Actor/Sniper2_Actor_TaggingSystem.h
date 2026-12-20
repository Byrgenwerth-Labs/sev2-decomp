#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Sniper2_Enums.h"

class Asura_Blueprint;
class Asura_GUIMenu_Element_Image;
template <typename T> class Asura_Hashed_List;
class Asura_LOS_OutputData;
class Asura_NetMsg;
class Asura_Vector_3;
class Sniper2_ClientEntity_PhysicalObject;

// pdbx: 0x24AE6, 60 bytes, vtable 0x01A091F0
class Sniper2_Tag {
public:
    enum Sniper2_Tag_State {
        TS_INIT = 0,
        TS_ALIVE = 1,
        TS_DEAD = 2,
        TS_INVALID = 3,
    };
    Sniper2_Tag(unsigned int uActorGuid, float fLifeSpan);
protected:
    Sniper2_Tag();
public:
    virtual ~Sniper2_Tag(); // vtable +0x00
    void Update();
    void RenderLocation();
    virtual void RenderInfo(int) = 0; // vtable +0x04
    virtual bool IsDead() = 0; // vtable +0x08
    void PlayNewTagSoundEvent();
    void PlayDeadTagSoundEvent();
    void RequestState(const Sniper2_Tag::Sniper2_Tag_State &eRequestedState);
    void SetLocationIndicator(unsigned int);
    void SetActor(unsigned int);
    void SetAllegiance(unsigned int uAllegiance);
    void SetLifeSpan(float);
    void SetTaggedByBuddy(bool bTaggedByBuddy);
    const Sniper2_Tag::Sniper2_Tag_State &GetCurrentState() const;
    const float &GetDistanceFromPlayer() const;
    const float &GetLifeTimer() const;
    const unsigned int &GetAllegiance() const;
    const bool &GetTaggedByBuddy() const;
    const unsigned int &GetGuid() const;
    bool IsDestroyed() const;
    bool IsFriendly() const;
    bool GetUseTagBulletCam() const;
    virtual STORED_WIDGETS GetGUIMenuWidgetID() const; // vtable +0x0C
    virtual STORED_WIDGETS GetGUIMenuWidgetBackgroundID() const; // vtable +0x10
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const; // vtable +0x14
    static Sniper2_Tag *FindEntity(unsigned int uTagGuid);
    static Asura_Hashed_List<Sniper2_Tag> &GetList();
protected:
    virtual void EnterStateInitialise(); // vtable +0x18
    virtual void EnterStateAlive(); // vtable +0x1C
    virtual void EnterStateDead(); // vtable +0x20
    virtual void ExitStateInitialise(); // vtable +0x24
    virtual void ExitStateAlive(); // vtable +0x28
    virtual void ExitStateDead(); // vtable +0x2C
    virtual void RenderLocation_StateInitialise(); // vtable +0x30
    virtual void RenderLocation_StateAlive(); // vtable +0x34
    virtual void RenderLocation_StateDead(); // vtable +0x38
    virtual void Update_StateInitialise(); // vtable +0x3C
    virtual void Update_StateAlive(); // vtable +0x40
    virtual void Update_StateDead(); // vtable +0x44
    virtual void RenderLocation_Internal(); // vtable +0x48
    virtual void Update_Internal(); // vtable +0x4C
    void OnStateChange();
    /* 0x0004 */ Sniper2_Tag::Sniper2_Tag_State m_eCurrentState;
    /* 0x0008 */ Sniper2_Tag::Sniper2_Tag_State m_eRequestedState;
    /* 0x000C */ unsigned int m_uTagGuid;
    /* 0x0010 */ float m_fTagLifeSpan;
    /* 0x0014 */ float m_fInitTimer;
    /* 0x0018 */ float m_fDistance;
    /* 0x001C */ bool m_bTaggedByBuddy;
    /* 0x001D */ bool m_bIsInFrustrum;
    /* 0x0020 */ Asura_Vector_3 m_xRenderPosition;
    /* 0x002C */ unsigned int m_uSoundType_NewTag;
    /* 0x0030 */ unsigned int m_uSoundType_DeadTag;
    /* 0x0034 */ unsigned int m_uAllegiance;
    /* 0x0038 */ Asura_GUIMenu_Element_Image *m_pxIndicator;
private:
    static Asura_Hashed_List<Sniper2_Tag> s_xList;
};

// pdbx: 0x24AE9, 60 bytes, vtable 0x01A09308
class Sniper2_Tag_Actor : public Sniper2_Tag {
public:
    typedef Sniper2_Tag PARENT;
    Sniper2_Tag_Actor(unsigned int uActorGuid, float fLifeSpan);
protected:
    Sniper2_Tag_Actor();
public:
    virtual ~Sniper2_Tag_Actor();
    virtual bool IsDead();
    virtual void RenderInfo(int iRowID);
    virtual STORED_WIDGETS GetGUIMenuWidgetID() const;
    virtual STORED_WIDGETS GetGUIMenuWidgetBackgroundID() const;
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const;
    static Sniper2_Tag_Actor *FindEntity(unsigned int);
    static Asura_Hashed_List<Sniper2_Tag_Actor> &GetList();
protected:
    virtual void Update_Internal();
private:
    static Asura_Hashed_List<Sniper2_Tag_Actor> s_xList;
};

// pdbx: 0x24AED, 76 bytes, vtable 0x01A093B0
class Sniper2_Tag_Vehicle : public Sniper2_Tag {
public:
    enum Vehicle_Info {
        VI_ALLEGIANCE = 0,
        VI_OCCUPANTS = 1,
        VI_PRI_WEAPON = 2,
        VI_SEC_WEAPON = 3,
        VI_STATE = 4,
        VI_DISTANCE = 5,
    };
    typedef Sniper2_Tag PARENT;
    Sniper2_Tag_Vehicle(unsigned int uActorGuid, float fLifeSpan);
protected:
    Sniper2_Tag_Vehicle();
public:
    virtual ~Sniper2_Tag_Vehicle();
    virtual bool IsDead();
    virtual void RenderInfo(int iRowID);
    virtual STORED_WIDGETS GetGUIMenuWidgetID() const;
    virtual STORED_WIDGETS GetGUIMenuWidgetBackgroundID() const;
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const;
    static Sniper2_Tag_Vehicle *FindEntity(unsigned int);
    static Asura_Hashed_List<Sniper2_Tag_Vehicle> &GetList();
protected:
    /* 0x003C */ Asura_Collection_Vector<enum Sniper2_Tag_Vehicle::Vehicle_Info> m_xInfoDisplayList;
private:
    static Asura_Hashed_List<Sniper2_Tag_Vehicle> s_xList;
};

// pdbx: 0x24B30, 64 bytes, vtable 0x01A09450
class Sniper2_Tag_Environment : public Sniper2_Tag {
public:
    typedef Sniper2_Tag PARENT;
    Sniper2_Tag_Environment(unsigned int uActorGuid, float fLifeSpan, Asura_Vector_3 xPosition, Asura_Vector_3 xOrientation);
protected:
    Sniper2_Tag_Environment();
public:
    virtual ~Sniper2_Tag_Environment();
    virtual bool IsDead();
    virtual void RenderInfo(int iRowID);
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const;
    static Sniper2_Tag_Environment *FindEntity(unsigned int uTagGuid);
    static Asura_Hashed_List<Sniper2_Tag_Environment> &GetList();
protected:
    virtual void EnterStateInitialise();
    virtual void EnterStateDead();
    virtual void ExitStateInitialise();
    virtual void RenderLocation_StateInitialise();
    virtual void Update_StateInitialise();
    virtual void RenderLocation_Internal();
    virtual void Update_Internal();
private:
    static Asura_Hashed_List<Sniper2_Tag_Environment> s_xList;
    /* 0x003C */ unsigned int m_uPFXID;
};

// pdbx: 0x24B34, 72 bytes
class Sniper2_Actor_Tagging_System {
public:
    enum Sniper2_Tagging_Input_State {
        TIS_ENVIRONMENTAL_TAGS = 0,
        TIS_PHYSICAL_TAGS = 1,
        TIS_INVALID = 2,
    };
    enum TagDataCount {
        TDC_MAX_TAGGING_INFO = 6,
    };
    ~Sniper2_Actor_Tagging_System();
    static Sniper2_Actor_Tagging_System *Create(unsigned int uOwnerGuid);
    static void AddCmdsAndVars();
    void InitialiseFromBlueprint();
    void Reset();
    void Update();
    void UpdatePotentialTag();
    void UpdateCurrentTags();
    void UpdateInfoDisplayConditions();
    void UpdateWidgetData();
    void ProcessPlayerInput();
    static bool Cmd_PopulateTagInfo(int iValue, bool bInterogate, bool bHelp);
    static void DoRenderLocationIndicators();
    void RenderLocationIndicators();
    void RenderDebugInfo();
    static void DoRenderDebug();
    void SetOwner(unsigned int);
    unsigned int GetOwner() const;
    void SetOwnerPuppet(unsigned int uOwner);
    unsigned int GetOwnerPuppet() const;
    static float GetMaxTagDisplayTime();
    static float GetTagInitialLifeSpan();
    static float GetTaggedBulletCamLimit();
    static int GetKillTallyAutoTagThreshold();
    void AddTag(const Sniper2_ClientEntity_PhysicalObject *pxActor, bool bTaggedByBuddy, bool bPlayerTag);
    void AddTag(unsigned int uActor, bool bTaggedByBuddy, bool bPlayerTag);
    void AddLocalEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation);
    void AddRemoteEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation);
    void RemoveTag(unsigned int uActor);
    void RemoveTag(Sniper2_Tag &xTag);
    void RemoveAllTags();
    static void AllowTaggingOfAllHostiles();
private:
    Sniper2_Actor_Tagging_System();
    Sniper2_Actor_Tagging_System(unsigned int uOwnerGuid);
    Sniper2_Actor_Tagging_System(const Sniper2_Actor_Tagging_System &);
    Sniper2_Actor_Tagging_System &operator=(const Sniper2_Actor_Tagging_System &);
    void CreateTagMessage(unsigned int uTagGuid, bool bNewTag) const;
    void CreateEnvironmentTagMessage(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation) const;
    void AddEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation, unsigned int uTagGuid);
    const Asura_LOS_OutputData &PerformLOSTest(const Asura_Vector_3 &xLOSPosition, const Asura_Vector_3 &xLOSDirection, unsigned int uIgnore, const unsigned int uExtraFlagsToIgnore) const;
    bool PerformLOSTestForPhysicalTag(const Asura_Vector_3 &xLOSPosition, const Asura_Vector_3 &xLOSDirection, unsigned int uIgnore, unsigned int *pxHitGuid);
    bool PerformLOSTestForEnvironmentTag(const Asura_Vector_3 &xLOSPosition, const Asura_Vector_3 &xLOSDirection, unsigned int uIgnore, Asura_Vector_3 *pxEnvironmentPosition, Asura_Vector_3 *pxEnvironmentOrientation);
    void SetRandomInfoForDisplay();
    void TagAllHostileEnemies();
    static Sniper2_Actor_Tagging_System *s_pxTaggingSystem;
    static unsigned int s_uOwnerGuid;
    static unsigned int s_uOwnerPuppetGuid;
    static float s_fTagTimer;
    static float s_fMaxTaggingDisplayTime;
    static float s_fDecayTime;
    static float s_fDecayRate;
    static float s_fScaledTaggingTimer;
    static bool s_bIsTagging;
    static bool s_bLookingAtTag;
    static bool s_bDislayingInfoRow1;
    static bool s_bDislayingInfoRow2;
    static bool s_bDislayingInfoRow3;
    static bool s_bDislayingInfoRow4;
    static bool s_bDislayingInfoRow5;
    static bool s_bDislayingInfoRow6;
    static bool s_bTaggedAllowHostileEnemies;
    static unsigned int s_uInfoDisplayCount;
    static int s_iKillTallyAutoTagThreshold;
    static float s_fTaggedBulletCamLimit;
    /* 0x0000 */ Asura_Vector_3 m_xPotentialTagRenderPosition;
    /* 0x000C */ unsigned int m_uPotentialTag;
    /* 0x0010 */ unsigned int m_uCurrentTag;
    /* 0x0014 */ Sniper2_Actor_Tagging_System::Sniper2_Tagging_Input_State m_eCurrentInputState;
    /* 0x0018 */ Asura_Blueprint *m_pxTaggingBlueprint;
    /* 0x001C */ float m_fOriginalHeight;
    /* 0x0020 */ float m_fOriginalWidth;
    /* 0x0024 */ float m_fTageLifeSpan;
    /* 0x0028 */ float m_fTagDeathTimer;
    /* 0x002C */ float m_fClosestDistance;
    /* 0x0030 */ float m_fCurrentDistance;
    /* 0x0034 */ float m_fTaggingSpeed;
    /* 0x0038 */ float m_fIndicatorOffset;
    /* 0x003C */ int m_iDataCounter;
    /* 0x0040 */ unsigned int m_uMaximum_Tags;
    /* 0x0044 */ bool m_bCanBeginTag;
    /* 0x0045 */ bool m_bTagHeld;
    /* 0x0046 */ bool m_bLookAtHeld;
    /* 0x0047 */ bool m_bLOSToHead;
public:
};

// pdbx: 0x11756, 36 bytes
class Sniper2_Message_Tag_Complete {
public:
    Sniper2_Message_Tag_Complete();
private:
    Sniper2_Message_Tag_Complete(const Sniper2_Message_Tag_Complete &);
public:
    ~Sniper2_Message_Tag_Complete();
    void SetOwnerGuid(unsigned int uGuid);
    unsigned int GetOwnerGuid() const;
    void SetTagGuid(unsigned int uGuid);
    unsigned int GetTagGuid() const;
    bool IsNewTag() const;
    void SetIsNewTag(bool bNewTag);
    bool WasTaggedByPlayer() const;
    void SetTaggedByPlayer(bool bTaggedByPlayer);
    bool IsEnvironmentTag() const;
    void SetAsEnvironmentTag(bool bEnvironmentTag);
    const Asura_Vector_3 &GetEnvironmentPosition() const;
    void SetEnvironmentPosition(Asura_Vector_3 xPosition);
    const Asura_Vector_3 &GetEnvironmentDirection() const;
    void SetEnvironmentDirection(Asura_Vector_3 xDirection);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
private:
    Sniper2_Message_Tag_Complete &operator=(const Sniper2_Message_Tag_Complete &);
    /* 0x0000 */ unsigned int m_uTagGuid;
    /* 0x0004 */ unsigned int s_uOwnerGuid;
    /* 0x0008 */ Asura_Vector_3 m_xEnvironmentLookAtPosition;
    /* 0x0014 */ Asura_Vector_3 m_xEnvironmentLookAtDirection;
    union {
        struct {
            /* 0x0020:0 */ unsigned int m_bIsNewTag : 1;
            /* 0x0020:1 */ unsigned int m_bTaggedByPlayer : 1;
            /* 0x0020:2 */ unsigned int m_bIsEnvironmentTag : 1;
        };
        /* 0x0020 */ unsigned int m_uFlags;
    };
};

// guess: Sniper2_Message_Resuscitation_Start: read by 2 modules; narrowest common header (13 readers)
// pdbx: 0x11F9A, 4 bytes
struct Sniper2_Message_Resuscitation_Start {
    /* 0x0000 */ unsigned int m_uResuscitationTarget;
};
