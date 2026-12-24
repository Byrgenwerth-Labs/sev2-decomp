#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_HashedList.h"
#include "Core/Sniper2_Enums.h"
#include "Core/Sniper2_Game_Core.h"
class Asura_Blueprint;
class Asura_GUIMenu_Element_Image;
template <typename T> class Asura_Hashed_List;
class Asura_LOS_OutputData;
class Asura_NetMsg;
class Asura_Vector_3;
class Sniper2_ClientEntity_PhysicalObject;

// pdbx: 0x24AE6, 60 bytes, vtable 0x01A091F0
// vtable: 0x01A091F0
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
    // match: 0x0173FCD0
    void SetAllegiance(unsigned int uAllegiance) { m_uAllegiance = uAllegiance; }
    void SetLifeSpan(float);
    // match: 0x01743F90
    void SetTaggedByBuddy(bool bTaggedByBuddy) { m_bTaggedByBuddy = bTaggedByBuddy; }
    // match: 0x01743BC0
    const Sniper2_Tag::Sniper2_Tag_State &GetCurrentState() const { return m_eCurrentState; }
    const float &GetDistanceFromPlayer() const;
    const float &GetLifeTimer() const;
    const unsigned int &GetAllegiance() const;




















    // match: 0x016D4720
    const bool &GetTaggedByBuddy() const { return m_bTaggedByBuddy; }
    // match: 0x016D4760
    const unsigned int &GetGuid() const { return m_uTagGuid; }
    // match: 0x016DA9D0
    bool IsDestroyed() const { return false; }



    bool IsFriendly() const;
    bool GetUseTagBulletCam() const;
    // match: 0x0173DB20
    virtual STORED_WIDGETS GetGUIMenuWidgetID() const { return TAG_POSITION_INDICATOR; } // vtable +0x0C
    // match: 0x0173DB60
    virtual STORED_WIDGETS GetGUIMenuWidgetBackgroundID() const { return TAG_POSITION_INDICATOR_BG; } // vtable +0x10
    // match: 0x0173DBA0
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const { return TAG_POSITION_ARROW; } // vtable +0x14
    // match: 0x016D47A0
    static Sniper2_Tag *FindEntity(unsigned int uTagGuid) { return s_xList.FindEntity(uTagGuid, true); }
    // match: 0x016D4800
    static Asura_Hashed_List<Sniper2_Tag> &GetList() { return s_xList; }


protected:
    virtual void EnterStateInitialise(); // vtable +0x18

    // match: 0x0173DBE0
    virtual void EnterStateAlive() {} // vtable +0x1C
    virtual void EnterStateDead(); // vtable +0x20
    virtual void ExitStateInitialise(); // vtable +0x24
    // match: 0x0173DC20
    virtual void ExitStateAlive() {} // vtable +0x28
    // match: 0x0173DC60
    virtual void ExitStateDead() {} // vtable +0x2C
    virtual void RenderLocation_StateInitialise(); // vtable +0x30
    // match: 0x0173DCA0
    virtual void RenderLocation_StateAlive() { RenderLocation_Internal(); } // vtable +0x34
    // match: 0x0173DD00
    virtual void RenderLocation_StateDead() { RenderLocation_Internal(); } // vtable +0x38
    virtual void Update_StateInitialise(); // vtable +0x3C
    // match: 0x0173DD60
    virtual void Update_StateAlive() { Update_Internal(); } // vtable +0x40
    // match: 0x0173DDC0
    virtual void Update_StateDead() { Update_Internal(); } // vtable +0x44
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
// vtable: 0x01A09308
class Sniper2_Tag_Actor : public Sniper2_Tag {
public:
    typedef Sniper2_Tag PARENT;
    Sniper2_Tag_Actor(unsigned int uActorGuid, float fLifeSpan);
protected:
    Sniper2_Tag_Actor();
public:
    // match: 0x0173FE70
    virtual ~Sniper2_Tag_Actor() { s_xList.RemoveFromList(this); }
    virtual bool IsDead();
    virtual void RenderInfo(int iRowID);
    // match: 0x0173FD20
    virtual STORED_WIDGETS GetGUIMenuWidgetID() const { return TAG_POSITION_INDICATOR_FRIENDLY; }
    // match: 0x0173FD60
    virtual STORED_WIDGETS GetGUIMenuWidgetBackgroundID() const { return TAG_POSITION_INDICATOR_BG; }
    // match: 0x0173FDA0
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const { return IsFriendly() ? TAG_POSITION_ARROW_FRIENDLY : TAG_POSITION_ARROW; }
    static Sniper2_Tag_Actor *FindEntity(unsigned int);
    // match: 0x01719E90
    static Asura_Hashed_List<Sniper2_Tag_Actor> &GetList() { return s_xList; }
protected:
    virtual void Update_Internal();
private:
    static Asura_Hashed_List<Sniper2_Tag_Actor> s_xList;
};
// pdbx: 0x24AED, 76 bytes, vtable 0x01A093B0
// vtable: 0x01A093B0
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
    // match: 0x01740A20
    virtual ~Sniper2_Tag_Vehicle() { s_xList.RemoveFromList(this); m_xInfoDisplayList.Release(); }
    virtual bool IsDead();
    virtual void RenderInfo(int iRowID);
    // match: 0x017408F0
    virtual STORED_WIDGETS GetGUIMenuWidgetID() const { return TAG_POSITION_INDICATOR_VEHICLE; }
    // match: 0x01740930
    virtual STORED_WIDGETS GetGUIMenuWidgetBackgroundID() const { return TAG_POSITION_INDICATOR_VEHICLE_BG; }
    // match: 0x01740970
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const { return TAG_POSITION_ARROW_VEHICLE; }
    static Sniper2_Tag_Vehicle *FindEntity(unsigned int);
    // match: 0x01719ED0
    static Asura_Hashed_List<Sniper2_Tag_Vehicle> &GetList() { return s_xList; }
protected:
    /* 0x003C */ Asura_Collection_Vector<enum Sniper2_Tag_Vehicle::Vehicle_Info> m_xInfoDisplayList;
private:
    static Asura_Hashed_List<Sniper2_Tag_Vehicle> s_xList;
};
// pdbx: 0x24B30, 64 bytes, vtable 0x01A09450
// vtable: 0x01A09450
class Sniper2_Tag_Environment : public Sniper2_Tag {
public:
    typedef Sniper2_Tag PARENT;
    Sniper2_Tag_Environment(unsigned int uActorGuid, float fLifeSpan, Asura_Vector_3 xPosition, Asura_Vector_3 xOrientation);
protected:
    Sniper2_Tag_Environment();
public:
    virtual ~Sniper2_Tag_Environment();
    // match: 0x01741230
    virtual bool IsDead() { return false; }
    // match: 0x01741270
    virtual void RenderInfo(int) {}
    // match: 0x017412B0
    virtual STORED_WIDGETS GetGUIMenuOffScreenArrowID() const { return LOOKAT_ARROW; }
    // match: 0x01744220
    static Sniper2_Tag_Environment *FindEntity(unsigned int uTagGuid) { return s_xList.FindEntity(uTagGuid, true); }
    static Asura_Hashed_List<Sniper2_Tag_Environment> &GetList();
protected:
    // match: 0x017412F0
    virtual void EnterStateInitialise() {}
    // match: 0x01741330
    virtual void EnterStateDead() {}
    // match: 0x01741370
    virtual void ExitStateInitialise() {}
    // match: 0x017413B0
    virtual void RenderLocation_StateInitialise() { RenderLocation_Internal(); }
    // match: 0x01741410
    virtual void Update_StateInitialise() { Update_Internal(); }
    virtual void RenderLocation_Internal();
    virtual void Update_Internal();
private:
    static Asura_Hashed_List<Sniper2_Tag_Environment> s_xList;
    /* 0x003C */ unsigned int m_uPFXID;
};

// pdbx: 0x24B34, 72 bytes
class Sniper2_Actor_Tagging_System {
    friend class Sniper2_Tag;
    friend class Sniper2_Tag_Actor;
    friend class Sniper2_Tag_Vehicle;
    friend class Sniper2_Tag_Environment;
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







    // match: 0x01684DC0
    void SetOwnerPuppet(unsigned int uOwner) { s_uOwnerPuppetGuid = uOwner; }
    // match: 0x01684E10
    unsigned int GetOwnerPuppet() const { return s_uOwnerPuppetGuid; }
    static float GetMaxTagDisplayTime();
    // match: 0x0173F520
    static float GetTagInitialLifeSpan() { return s_pxTaggingSystem ? s_pxTaggingSystem->m_fTageLifeSpan : 0.0f; }
    // match: 0x0173F590
    static float GetTaggedBulletCamLimit() { return s_fTaggedBulletCamLimit; }
    // match: 0x015412B0
    static int GetKillTallyAutoTagThreshold() { return s_iKillTallyAutoTagThreshold; }

    void AddTag(const Sniper2_ClientEntity_PhysicalObject *pxActor, bool bTaggedByBuddy, bool bPlayerTag);
    void AddTag(unsigned int uActor, bool bTaggedByBuddy, bool bPlayerTag);
    void AddLocalEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation);
    void AddRemoteEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation);
    void RemoveTag(unsigned int uActor);
    void RemoveTag(Sniper2_Tag &xTag);
    void RemoveAllTags();
    // match: 0x017003D0
    static void AllowTaggingOfAllHostiles() { s_bTaggedAllowHostileEnemies = true; }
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
    // match: 0x017455A0
    Sniper2_Message_Tag_Complete()
        : m_uTagGuid(999u)
        , s_uOwnerGuid(999u)
        , m_xEnvironmentLookAtPosition(0.0f, 0.0f, 0.0f)
        , m_uFlags(0u)
    {}
private:
    Sniper2_Message_Tag_Complete(const Sniper2_Message_Tag_Complete &);
public:
    // match: 0x01745640
    ~Sniper2_Message_Tag_Complete() {}











    // match: 0x0153E230
    void SetOwnerGuid(unsigned int uGuid) { s_uOwnerGuid = uGuid; }
    // match: 0x01683580
    unsigned int GetOwnerGuid() const { return s_uOwnerGuid; }
    // match: 0x0153E280
    void SetTagGuid(unsigned int uGuid) { m_uTagGuid = uGuid; }
    // match: 0x016835C0
    unsigned int GetTagGuid() const { return m_uTagGuid; }
    // match: 0x01530FE0
    bool IsNewTag() const { return m_bIsNewTag; }
    // match: 0x0153E2D0
    void SetIsNewTag(bool bNewTag) { m_bIsNewTag = bNewTag; }
    // match: 0x01683600
    bool WasTaggedByPlayer() const { return m_bTaggedByPlayer; }
    // match: 0x0153E330
    void SetTaggedByPlayer(bool bTaggedByPlayer) { m_bTaggedByPlayer = bTaggedByPlayer; }
    // match: 0x01683650
    bool IsEnvironmentTag() const { return m_bIsEnvironmentTag; }
    // match: 0x0153E390
    void SetAsEnvironmentTag(bool bEnvironmentTag) { m_bIsEnvironmentTag = bEnvironmentTag; }
    // match: 0x016836A0
    const Asura_Vector_3 &GetEnvironmentPosition() const { return m_xEnvironmentLookAtPosition; }
    // match: 0x01743460
    void SetEnvironmentPosition(Asura_Vector_3 xPosition) { m_xEnvironmentLookAtPosition = xPosition; }
    // match: 0x016836E0
    const Asura_Vector_3 &GetEnvironmentDirection() const { return m_xEnvironmentLookAtDirection; }
    // match: 0x017434C0
    void SetEnvironmentDirection(Asura_Vector_3 xDirection) { m_xEnvironmentLookAtDirection = xDirection; }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x01745450
    static unsigned char GetNumFields() { return 3; }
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
