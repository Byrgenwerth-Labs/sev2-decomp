#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "Collections/Deprecated/Asura_List.h"
class Asura_Chunk_Stream;
class Asura_GUIMenu_Animator_Sequence;
struct Asura_GUIMenu_UV_Set;
class Asura_RGBA;
class Asura_Vector_2;

// guess: ASURA_GUIMENU_ANIMATOR_DATA_TYPE: read by 108 modules; narrowest common header (108 readers)
// pdbx: 0xEDED, 4 bytes
enum ASURA_GUIMENU_ANIMATOR_DATA_TYPE {
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INVALID = 0,
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE_FLOAT = 1,
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INT = 2,
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE_VECTOR2 = 3,
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE_UVSET = 4,
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE_RGBA = 5,
};

// guess: ASURA_GUIMENU_ANIMATOR_EASE_TYPE: read by 108 modules; narrowest common header (108 readers)
// pdbx: 0xEDF9, 4 bytes
enum ASURA_GUIMENU_ANIMATOR_EASE_TYPE {
    ASURA_GUIMENU_ANIMATOR_EASE_NONE = 0,
    ASURA_GUIMENU_ANIMATOR_EASE_IN_OUT = 1,
    ASURA_GUIMENU_ANIMATOR_EASE_OUT_IN = 2,
    ASURA_GUIMENU_ANIMATOR_EASE_IN = 3,
    ASURA_GUIMENU_ANIMATOR_EASE_OUT = 4,
    ASURA_GUIMENU_ANIMATOR_MAX_EASE_TYPES = 5,
};

// pdbx: 0xEDB5, 24 bytes
class Asura_GUIMenu_Trigger {
public:
    enum Action_Type {
        PLAY_ANIMATION_FORWARD = 0,
        PLAY_ANIMATION_BACKWARD = 1,
        PAUSE_ANIMATION = 2,
        SET_START_ANIMATION_POS = 3,
        SET_END_ANIMATION_POS = 4,
        INITIALISE_ANIMATION = 5,
        PLAY_SOUND_EVENT = 6,
        PLAY_DYNAMIC_MUSIC_TRIGGER = 7,
        STOP_ALL_SOUND_EVENTS = 8,
        PLAY_DIALOGUE_EVENT = 9,
        MAX_ACTION_TYPES = 10,
    };
    enum Event_Type {
        EVENT_INVALID = 0,
        ENTER_STATE_DISABLED = 1,
        EXIT_STATE_DISABLED = 2,
        ENTER_STATE_DEFAULT = 3,
        EXIT_STATE_DEFAULT = 4,
        ENTER_STATE_CLICKED = 5,
        EXIT_STATE_CLICKED = 6,
        ENTER_STATE_ROLL_ON = 7,
        EXIT_STATE_ROLL_ON = 8,
        ENTER_STATE_ROLL_OFF = 9,
        EXIT_STATE_ROLL_OFF = 10,
        ENTER_STATE_HILIGHT = 11,
        EXIT_STATE_HILIGHT = 12,
        ENTER_STATE_EDITING = 13,
        EXIT_STATE_EDITING = 14,
        ENTER_STATE_MENU_PAGE_ACTIVE = 15,
        EXIT_STATE_MENU_PAGE_ACTIVE = 16,
        ON_TRANS_IN = 17,
        ON_TRANS_OUT = 18,
        ON_TRANS_BACK_IN = 19,
        ON_TRANS_BACK_OUT = 20,
        ENTER_HIDE = 21,
        EXIT_HIDE = 22,
        ON_MENU_PAGE_INIT = 23,
        ON_INIT_WIDGET_SELECTION = 24,
        CONDITION_VAR_1 = 25,
        CONDITION_VAR_2 = 26,
        CONDITION_VAR_3 = 27,
        CONDITION_VAR_4 = 28,
        CONDITION_VAR_LAST = 28,
        RESERVED5 = 29,
        RESERVED6 = 30,
        RESERVED7 = 31,
        RESERVED8 = 32,
        RESERVED9 = 33,
        RESERVED10 = 34,
        RESERVED11 = 35,
        RESERVED12 = 36,
        RESERVED13 = 37,
        RESERVED14 = 38,
        RESERVED15 = 39,
        RESERVED16 = 40,
        RESERVED17 = 41,
        RESERVED18 = 42,
        RESERVED19 = 43,
        RESERVED20 = 44,
        RESERVED21 = 45,
        EXIT_STATE_MENU_PAGE_FADE_IN = 46,
        EXIT_STATE_MENU_PAGE_FADE_OUT = 47,
        ENTER_STATE_MENU_PAGE_FADE_IN = 48,
        ENTER_STATE_MENU_PAGE_FADE_OUT = 49,
        ENTER_ALL_STATES = 50,
        EXIT_ALL_STATES = 51,
        MAX_EVENT_TYPES = 52,
    };
    static int s_iMAX_USER_EVENTS;
    Asura_GUIMenu_Trigger();
    ~Asura_GUIMenu_Trigger();
    static Asura_GUIMenu_Trigger::Event_Type ConvertFlagToEnterState(unsigned int uFlag, unsigned int &puNewFlags);
    static Asura_GUIMenu_Trigger::Event_Type ConvertFlagToExitState(unsigned int uFlag, unsigned int &puNewFlags);
    static const char *GetActionString(Asura_GUIMenu_Trigger::Action_Type eType);
    static const char *GetEventString(Asura_GUIMenu_Trigger::Event_Type eType);
    void Reset();
    void Copy(const Asura_GUIMenu_Trigger *pxSource);
    void SetEvent(Asura_GUIMenu_Trigger::Event_Type eEvent);
    // match: 0x00F75000
    Asura_GUIMenu_Trigger::Event_Type GetEvent() const { return m_eEventType; }
    void SetAction(Asura_GUIMenu_Trigger::Action_Type eAction);
    void RemoveAction(Asura_GUIMenu_Trigger::Action_Type eAction);
    // match: 0x00F75F20
    unsigned int GetActionSet() const { return m_uActionFlags; }
    // match: 0x00F75040
    unsigned int GetActionFlags() const { return m_uActionFlags; }
    // match: 0x00F767E0
    void SetActionFlags(unsigned int uFlags) { m_uActionFlags = uFlags; }
    static Asura_GUIMenu_Trigger::Action_Type GetAction(unsigned int &uActionSet);
    bool IsActionSet(Asura_GUIMenu_Trigger::Action_Type eAction) const;
    // match: 0x00F76830
    void SetPlaySoundEventHash(unsigned int uPlaySoundEvent) { m_uPlaySoundEvent = uPlaySoundEvent; }
    // match: 0x00F74550
    unsigned int GetPlaySoundEventHash() const { return m_uPlaySoundEvent; }
    // match: 0x00F76880
    void SetDynamicMusicTriggerHash(unsigned int uDynamicMusicTrigger) { m_uDynamicMusicTrigger = uDynamicMusicTrigger; }
    // match: 0x00F74590
    unsigned int GetDynamicMusicTriggerHash() const { return m_uDynamicMusicTrigger; }
    // match: 0x00F768D0
    void SetDialogueEventHash(unsigned int uDynamicMusicTrigger) { m_uDynamicMusicTrigger = uDynamicMusicTrigger; }
    // match: 0x00F745D0
    unsigned int GetDialogueEventHash() const { return m_uDynamicMusicTrigger; }
    // match: 0x00F76920
    Asura_GUIMenu_ConditionVarManager *GetConditions() { return m_pxConditions; }
    // match: 0x00F76120
    bool IsConditionMet() const { return !m_pxConditions || m_pxConditions->IsConditionMet(); }
private:
    /* 0x0000 */ Asura_GUIMenu_Trigger::Event_Type m_eEventType;
    /* 0x0004 */ unsigned int m_uActionFlags;
    /* 0x0008 */ unsigned int m_uPlaySoundEvent;
    /* 0x000C */ unsigned int m_uDynamicMusicTrigger;
    /* 0x0010 */ unsigned int m_uDialogueEvent;
    /* 0x0014 */ Asura_GUIMenu_ConditionVarManager *m_pxConditions;
};

// pdbx: 0xEDE4, 64 bytes
class Asura_GUIMenu_Animator {
public:
    Asura_GUIMenu_Animator();
    Asura_GUIMenu_Animator(const Asura_GUIMenu_Animator &xOther);
    Asura_GUIMenu_Animator &operator=(const Asura_GUIMenu_Animator &xOther);
    ~Asura_GUIMenu_Animator();
    void Initialise(bool bInitMenuPage);
    bool ShouldUseAnimator(unsigned int uStateFlags);
    // match: 0x00F71A80
    bool IsPlaying() const { return m_bPlaying; }
    // match: 0x00F713A0
    bool IsStartConditionMet() const { return m_xStartConditions.IsConditionMet(); }
    void UpdateStartCondition();
    void UpdateConditionTriggers();
    bool ShouldStartActive();
    unsigned int GetStateFlags() const;
    unsigned int GetModifyType() const;
    bool IsLooping() const;
    bool IsAtEnd() const;
    float GetDuration() const;
    // match: 0x00F71BE0
    float GetSpeed() const { return m_fSpeed; }
    float GetDelay() const { return m_fDelay; } // match: 0x00FAEB10
    float GetTimer() const;
    Asura_Vector_2 GetVector2Data();
    float GetFloatData();
    int GetIntData();
    bool GetUVSetData(Asura_GUIMenu_UV_Set &xSet0, Asura_GUIMenu_UV_Set &xSet1, float &fCrossFadeAlpha);
    Asura_RGBA GetRGBAData();
    void Start();
    void Restart();
    void Finish();
    unsigned int GetSequenceHash() const;
    // match: 0x00FA8010
    const Asura_GUIMenu_Animator_Sequence *GetSequence() const { return m_pxSequence; }
    void ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent);
    const char *GetSequenceName() const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    bool IsPlayingToEnd() const;
    bool Update(unsigned int &uFrameOut, unsigned int &uNextFrameOut, float &fLerpOut);
    /* 0x0000 */ Asura_GUIMenu_ConditionVarManager m_xStartConditions;
    /* 0x0010 */ Asura_String m_xSequenceName;
    /* 0x001C */ const Asura_GUIMenu_Animator_Sequence *m_pxSequence;
    /* 0x0020 */ float m_fTimer;
    /* 0x0024 */ float m_fSpeed;
    /* 0x0028 */ unsigned int m_uFrameStamp;
    /* 0x002C */ float m_fDelay;
    /* 0x0030 */ float m_fDelayTimer;
    /* 0x0034 */ float m_fCurrentConsoleVar;
    /* 0x0038 */ unsigned int m_uConditionsTriggered;
    union {
        /* 0x003C */ unsigned int m_uRuntimeFlags;
        struct {
            /* 0x003C:0 */ unsigned int m_bShouldStartActive : 1;
            /* 0x003C:1 */ unsigned int m_bLastKnownIsStartConditionMet : 1;
            /* 0x003C:2 */ unsigned int m_bInitialiseToEnd : 1;
            /* 0x003C:3 */ unsigned int m_bPlaying : 1;
            /* 0x003C:4 */ unsigned int m_bReverse : 1;
        };
    };
};
// guess: Asura_GUIMenu_Animator_Folder: out-of-line functions in Asura_GUIMenu_Animator.cpp (1)
// pdbx: 0x1DE87, 1 bytes
class Asura_GUIMenu_Animator_Folder {
public:
    static bool SkipChunkData(Asura_Chunk_Stream &xStream);
};

// guess: Asura_GUIMenu_Animator_Storage: out-of-line functions in Asura_GUIMenu_Animator.cpp (7)
// pdbx: 0x1DCED, 1 bytes
class Asura_GUIMenu_Animator_Storage {
    friend class Asura_GUIMenu_Animator_Sequence;
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static const Asura_GUIMenu_Animator_Sequence *FindSequence(unsigned int uHashID);
private:
    static void DeleteSequence(unsigned int uHash, Asura_GUIMenu_Animator_Sequence **ppxSeq);
    static void AddSequenceToTree(Asura_GUIMenu_Animator_Sequence &xSequence);
    static void RemoveSequenceFromTree(const Asura_GUIMenu_Animator_Sequence &xSequence);
};

// guess: Asura_GUIMenu_Trigger_Collection: out-of-line functions in Asura_GUIMenu_Animator.cpp (13)
// pdbx: 0xEE28, 8 bytes
class Asura_GUIMenu_Trigger_Collection {
public:
    Asura_GUIMenu_Trigger_Collection();
    ~Asura_GUIMenu_Trigger_Collection();
    void Copy(const Asura_GUIMenu_Trigger_Collection *pxSource);
    void Reset();
    bool IsDefault();
    unsigned int GetActionSet(Asura_GUIMenu_Trigger::Event_Type eEvent) const;
    Asura_GUIMenu_Trigger *GetTrigger(Asura_GUIMenu_Trigger::Event_Type eEvent);
    const Asura_GUIMenu_Trigger *GetConstTrigger(Asura_GUIMenu_Trigger::Event_Type eEvent) const;
    unsigned int EvaluateConditionalTriggers() const;
    bool IsActionUsed(Asura_GUIMenu_Trigger::Action_Type eAction) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static bool SkipChunkData(Asura_Chunk_Stream &xStream);
    void AllocateTriggers(unsigned int uCount);
private:
    /* 0x0000 */ Asura_GUIMenu_Trigger *m_axTrigger;
    /* 0x0004 */ unsigned int m_uNumberTriggers;
};

// pdbx: 0xEE15, 88 bytes
class Asura_GUIMenu_Animator_Sequence {
public:
    Asura_GUIMenu_Animator_Sequence(const char *szName);
private:
    Asura_GUIMenu_Animator_Sequence(const Asura_GUIMenu_Animator_Sequence &);
public:
    ~Asura_GUIMenu_Animator_Sequence();
    // match: 0x00F71ED0
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE GetDataType() const { return m_eDataType; }
    // match: 0x00F71C20
    float GetDuration() const { return m_fDuration; }
    float GetFrameTime(unsigned int u) const;
    void *GetFrameData(unsigned int u) const;
    // match: 0x00F73990
    unsigned int GetNumberOfFrames() const { return m_uNumberOfFrames; }
    // match: 0x00F71670
    unsigned int GetStateFlags() const { return m_uStateFlags; }
    // match: 0x00F71780
    unsigned int GetModifyType() const { return m_uModifyType; }
    // match: 0x00F718D0
    bool GetLoop() const { return m_bLoop; }
    // match: 0x00F72810
    bool GetInterpolate() const { return m_bInterpolate; }
    // match: 0x00F71910
    bool GetLoopBackAndForth() const { return m_bLoopBackAndForth; }
    // match: 0x00F72C40
    bool GetPlayToEnd() const { return m_bPlayToEnd; }
    // match: 0x00F72860
    bool GetCrossFade() const { return m_bCrossFade; }
    // match: 0x00F739D0
    bool GetUseGlobalTime() const { return m_bUseGlobalTime; }
    void SetUseGlobalTime(bool);
    // match: 0x00F73A10
    void UpdateConsoleVar() { m_xConsoleVar.UpdateConsoleVarPtr(); }
    // match: 0x00F72DA0
    const Asura_GUIMenu_ConsoleVar &GetConsoleVar() const { return m_xConsoleVar; }
    // match: 0x00F73A70
    bool GetSmoothConsoleVar() const { return m_bSmoothConsoleVar; }
    void SetSmoothConsoleVar(bool);
    // match: 0x00F73AB0
    float GetSmoothFrameTime() const { return m_fSmoothFrameTime; }
    void SetSmoothFrameTime(float);
    // match: 0x00F73AF0
    ASURA_GUIMENU_ANIMATOR_EASE_TYPE GetEaseType() const { return m_eEaseType; }
    void SetEaseType(ASURA_GUIMENU_ANIMATOR_EASE_TYPE);
    // match: 0x00F74030
    unsigned int GetHashID() const { return m_uHashID; }
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static bool SkipChunkData(Asura_Chunk_Stream &xStream);
    static void Update();
    // match: 0x00F73B30
    static float GetGlobalTimer() { return s_fGlobalAnimationTimer; }
    void AddTrigger(Asura_GUIMenu_Trigger xTrigger);
    // match: 0x00F770C0
    Asura_GUIMenu_Trigger_Collection *GetEditiableTriggerCollection() { return &m_xTriggers; }
    // match: 0x00F714F0
    const Asura_GUIMenu_Trigger_Collection *GetTriggerCollection() const { return &m_xTriggers; }
    // match: 0x00F71200
    static bool UseOldAnimStateFlags() { return s_bUseOldAnimStateFlags; }
    static void SetUseOldAnimStateFlags(bool);
private:
    Asura_GUIMenu_Animator_Sequence &operator=(const Asura_GUIMenu_Animator_Sequence &);
    static unsigned int GetFrameDataSize(ASURA_GUIMENU_ANIMATOR_DATA_TYPE eDataType);
    static void *AllocateFrameData(unsigned int uNumFrames, ASURA_GUIMENU_ANIMATOR_DATA_TYPE eDataType);
    static void CopyFrameData(void *pDestArray, unsigned int uDestFrame, const void *pSrcArray, unsigned int uSrcFrame, ASURA_GUIMENU_ANIMATOR_DATA_TYPE eDataType);
    /* 0x0000 */ unsigned int m_uStateFlags;
    /* 0x0004 */ unsigned int m_uModifyType;
    /* 0x0008 */ ASURA_GUIMENU_ANIMATOR_DATA_TYPE m_eDataType;
    /* 0x000C */ unsigned int m_uNumberOfFrames;
    /* 0x0010 */ float *m_pfFrameTimes;
    /* 0x0014 */ void *m_pFrameData;
    /* 0x0018 */ float m_fDuration;
    /* 0x001C */ Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    /* 0x003C */ bool m_bUseGlobalTime;
    /* 0x003D */ bool m_bSmoothConsoleVar;
    /* 0x0040 */ float m_fSmoothFrameTime;
    /* 0x0044 */ ASURA_GUIMENU_ANIMATOR_EASE_TYPE m_eEaseType;
    union {
        /* 0x0048 */ unsigned int m_uFlags;
        struct {
            /* 0x0048:0 */ unsigned int m_bLoop : 1;
            /* 0x0048:1 */ unsigned int m_bInterpolate : 1;
            /* 0x0048:2 */ unsigned int m_bLoopBackAndForth : 1;
            /* 0x0048:3 */ unsigned int m_bPlayToEnd : 1;
            /* 0x0048:4 */ unsigned int m_bCrossFade : 1;
        };
    };
    /* 0x004C */ unsigned int m_uHashID;
    static float s_fGlobalAnimationTimer;
    /* 0x0050 */ Asura_GUIMenu_Trigger_Collection m_xTriggers;
    static bool s_bUseOldAnimStateFlags;
};

// guess: Asura_GUIMenu_Trigger_System: out-of-line functions in Asura_GUIMenu_Animator.cpp (2)
// pdbx: 0xEDC0, 1 bytes
class Asura_GUIMenu_Trigger_System {
public:
    static void EnableTriggers(bool);
    static void ConvertOldSystem(Asura_GUIMenu_Animator_Sequence *pxSeq);
private:
    static void ConvertOldSystem(Asura_GUIMenu_Animator_Sequence *pxSeq, unsigned int uFlagToTest);
    static bool s_bTriggersEnabled;
};

// match: 0x00FBA850
inline bool Asura_GUIMenu_Animator::ShouldStartActive() { return m_bShouldStartActive; }
// match: 0x00FBA890
inline float Asura_GUIMenu_Animator::GetTimer() const { return m_fTimer; }
// match: 0x00FBA8D0
inline const char *Asura_GUIMenu_Animator::GetSequenceName() const { return m_xSequenceName.GetString(); }
