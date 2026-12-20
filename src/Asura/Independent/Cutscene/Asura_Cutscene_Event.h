#pragma once

#include "Core/Asura_String.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Graph.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Camera/Asura_Camera.h"
#include "Cutscene/Asura_Cutscene_Camera_Shake.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"

class Asura_Chunk_CutsceneEvent;
class Asura_Chunk_Stream;
class Asura_Cutscene;
class Asura_Cutscene_Actor;
class Asura_FSFX_Template;

enum Asura_Cutscene_Event_Type {
    ACET_AnimationChange = 0,
    ACET_TimeScale = 1,
    ACET_FieldOfView = 2,
    ACET_SecondaryAnimation = 3,
    ACET_Trigger = 4,
    ACET_LoopBack = 5,
    ACET_ActivateAttachment = 6,
    ACET_DeactivateAttachment = 7,
    ACET_Obsolete_NextScriptLine = 8,
    ACET_Beam = 9,
    ACET_Fade = 10,
    ACET_ReactivateAttachment = 11,
    ACET_Obsolete_DepthOfField = 12,
    ACET_TemplateWrapper = 13,
    ACET_TextureAnimation = 14,
    ACET_Subtitle = 15,
    ACET_Sound = 16,
    ACET_ChangeCamera = 17,
    ACET_ChangeCameraTarget = 18,
    ACET_AttachmentControl = 19,
    ACET_Hide = 20,
    ACET_Unhide = 21,
    ACET_ChangeCameraShake = 22,
    ACET_SetAlpha = 23,
    ACET_ChangePlayerCameraControl = 24,
    ACET_GUIMenu = 25,
    ACET_ConsoleVar = 26,
    ACET_HDRSettings = 27,
    ACET_FacialAnimation = 28,
    ACET_MixerPreset = 29,
    ACET_DialogueEvent = 30,
    ACET_MaterialResponseOverride = 31,
    ACET_SkinElementVisibility = 32,
    ACET_FSFX = 33,
    ACET_FirstProjectSpecific = 1000,
};

class Asura_Cutscene_Event_AttachmentControl_Attachment {
public:
    enum Asura_Cutscene_AttachmentControlType {
        NONE = 0,
        ACTIVATE = 1,
        DEACTIVATE = 2,
        REACTIVATE = 3,
    };
    /* 0x0000 */ unsigned int m_uID;
    /* 0x0004 */ unsigned int m_uType;
};

// vtable: 0x0193E320
class Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event(int iEventType, Asura_Cutscene *pxCutscene);
    // match: 0x00D3A460
    virtual ~Asura_Cutscene_Event() { } // vtable +0x00
    static Asura_Cutscene_Event *AllocateEvent(int iEventType, Asura_Cutscene *pxCutscene);
    static Asura_Cutscene_Event *Project_AllocateEvent(int iEventType, Asura_Cutscene *pxCutscene);
    // match: 0x00D3A2F0
    virtual void PreDestructionCleanup(Asura_Cutscene *) { } // vtable +0x04
    virtual void Initialise(); // vtable +0x08
    // match: 0x00D3A330
    virtual void Finish() { } // vtable +0x0C
    virtual void Trigger(Asura_Cutscene *); // vtable +0x10
    virtual void UpdateAfterTrigger(Asura_Cutscene *); // vtable +0x14
    // match: 0x00D3A370
    virtual void RenderAfterTrigger(Asura_Cutscene *) { } // vtable +0x18
    // match: 0x00D3A3B0
    virtual void LoadFiles() { } // vtable +0x1C
    void Update(Asura_Cutscene *pxCutscene);
    void Render(Asura_Cutscene *pxCutscene);
    bool HasBeenTriggered() const;
    bool IsTimeToTrigger(float fCurCutsceneTime);
    void HandleCutsceneLoopBack(float fLoopBackTriggerTime, float fTimeToLoopBackTo);
    // match: 0x00D3DC10
    bool AffectsActor(const Asura_Cutscene_Actor *pActor) const { return m_pxTargetActor == pActor; }
    // match: 0x00D3E9F0
    int GetType() const { return m_iType; }
    // match: 0x00D2AD10
    bool ShouldSkipWhenAdvancingTime() { return (m_bIgnoreWhenAdvancingToTime != 0); }
    bool IsEnabled() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk); // vtable +0x20
    /* 0x0004 */ Asura_Cutscene *m_pxCutscene;
    /* 0x0008 */ int m_iType;
    /* 0x000C */ float m_fTriggerTime;
    /* 0x0010 */ Asura_Cutscene_Actor *m_pxTargetActor;
    /* 0x0014 */ Asura_String m_xTargetActorName;
    /* 0x0020 */ int m_iParentEventIndex;
    /* 0x0024 */ int m_iAnimationFlag;
    /* 0x0028 */ Asura_Cutscene_Actor *m_pxAnimationFlagActor;
    /* 0x002C */ Asura_String m_xAnimationFlagActorName;
    /* 0x0038 */ int m_iEnableID;
    union {
        /* 0x003C */ unsigned int m_uEventFlags;
        struct {
            unsigned int m_bIgnoreWhenAdvancingToTime : 1;
            unsigned int m_bDisabled : 1;
        };
    };
    /* 0x0040 */ bool m_bTriggered;
    /* 0x0041 */ bool m_bWasFullyTriggered;
    /* 0x0044 */ float m_fNextTriggerTime;
};

// vtable: 0x0193E3C4
class Asura_Cutscene_Event_TemplateWrapper : public Asura_Cutscene_Event {
public:
    // match: 0x00D3B3D0
    Asura_Cutscene_Event_TemplateWrapper(Asura_Cutscene *pxCutscene)
        : Asura_Cutscene_Event(ACET_TemplateWrapper, pxCutscene) { }
};

// vtable: 0x0193E3F0
class Asura_Cutscene_Event_AnimationChange : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_AnimationChange(Asura_Cutscene *pxCutscene);
    virtual void PreDestructionCleanup(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void LoadFiles();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ int m_iAnimationIndex;
    /* 0x004C */ int m_iAnimationFlags;
    /* 0x0050 */ float m_fTweenDuration;
    /* 0x0054 */ float m_fAnimDelay;
    /* 0x0058 */ float m_fStartTimer;
    /* 0x005C */ float m_fEndTimer;
protected:
    int ConvertAnimationChangeFlags(int iFlags);
};

// vtable: 0x0193E43C
class Asura_Cutscene_Event_SecondaryAnimation : public Asura_Cutscene_Event_AnimationChange {
public:
    Asura_Cutscene_Event_SecondaryAnimation(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void Initialise();
    virtual void Finish();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0060 */ float m_fWeight;
    /* 0x0064 */ float m_fDuration;
    /* 0x0068 */ unsigned int m_uAnimControllerHash;
};

// vtable: 0x0193E4D4
class Asura_Cutscene_Event_TimeScale : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_TimeScale(Asura_Cutscene *pxCutscene);
    virtual void Initialise();
    virtual void Finish();
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    // match: 0x014E6000
    static void SetProjectTimeScaleCallback(const Asura_Callback_Base_1Arg<void, const float> &xTimeScaleCallback) {
        s_xProjectTimeScaleCallback.SetCallback(&xTimeScaleCallback);
    }
    /* 0x0048 */ float m_fTimeScale;
    /* 0x004C */ float m_fPreCutsceneTimeScale;
private:
    static Asura_Callback_Wrapper_1Arg<void, const float> s_xProjectTimeScaleCallback;
};

// vtable: 0x0193E500
class Asura_Cutscene_Event_FieldOfView : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_FieldOfView(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ float m_fDuration;
    /* 0x004C */ float m_fFinalFOV;
    /* 0x0050 */ float m_fInitialFOV;
    /* 0x0054 */ bool m_bFinished;
};

// vtable: 0x0193E594
class Asura_Cutscene_Event_Trigger : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_Trigger(Asura_Cutscene *pxCutscene);
    virtual void PreDestructionCleanup(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ Asura_StaticMessageBlock m_xMessageBlock;
};

// vtable: 0x0193E5C0
class Asura_Cutscene_Event_LoopBack : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_LoopBack(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ float m_fNumSecondsToLoopBack;
    /* 0x004C */ int m_iEventToLoopBackTo;
};

// vtable: 0x0193E684
class Asura_Cutscene_Event_Attachment : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_Attachment(int iEventType, Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ unsigned int m_uAttachmentID;
};

// vtable: 0x0193E6DC
class Asura_Cutscene_Event_AttachmentControl : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_AttachmentControl(Asura_Cutscene *pxCutscene);
    virtual ~Asura_Cutscene_Event_AttachmentControl();
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ unsigned int m_uNumAttachments;
    /* 0x004C */ Asura_Cutscene_Event_AttachmentControl_Attachment *m_pxAttachments;
};

// vtable: 0x0193E780
class Asura_Cutscene_Event_Fade : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_Fade(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void Finish();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ float m_fRed;
    /* 0x004C */ float m_fGreen;
    /* 0x0050 */ float m_fBlue;
    /* 0x0054 */ float m_fDuration;
    /* 0x0058 */ unsigned int m_uFlags;
};

// vtable: 0x0193E4A8
class Asura_Cutscene_Event_TextureAnimation : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_TextureAnimation(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ int m_iSequence;
    /* 0x004C */ float m_fSpeed;
    /* 0x0050 */ unsigned int m_uTextureAnimFlags;
};

// vtable: 0x0193E7AC
class Asura_Cutscene_Event_Subtitle : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_Subtitle(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ unsigned int m_uTextHash;
    /* 0x004C */ float m_fDuration;
};

// vtable: 0x0193E7D8
class Asura_Cutscene_Event_Sound : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_Sound(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ Asura_String m_xSoundName;
};

// vtable: 0x0193E804
class Asura_Cutscene_Event_ChangeCamera : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_ChangeCamera(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
};

// vtable: 0x0193E830
class Asura_Cutscene_Event_ChangeCameraTarget : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_ChangeCameraTarget(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ Asura_String m_xCameraTargetName;
};

// vtable: 0x0193E85C
class Asura_Cutscene_Event_Hide : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_Hide(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
};

// vtable: 0x0193E8D4
class Asura_Cutscene_Event_Unhide : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_Unhide(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
};

// vtable: 0x0193E94C
class Asura_Cutscene_Event_ChangeCameraShake : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_ChangeCameraShake(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ Asura_Cutscene_Camera_Shake m_xShake;
    /* 0x0064 */ float m_fDuration;
    enum {
        CHUNK_VERSION = 0,
    };
};

// vtable: 0x0193E9D0
class Asura_Cutscene_Event_SetAlpha : public Asura_Cutscene_Event {
    typedef Asura_Cutscene_Event PARENT;
public:
    Asura_Cutscene_Event_SetAlpha(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ Asura_Graph<float> m_xAlpha;
    /* 0x005C */ float m_fDuration;
    enum {
        CHUNK_VERSION = 0,
    };
};

// vtable: 0x0193E9FC
class Asura_Cutscene_Event_ChangePlayerCameraControl : public Asura_Cutscene_Event {
    typedef Asura_Cutscene_Event PARENT;
public:
    Asura_Cutscene_Event_ChangePlayerCameraControl(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ float m_fPitchLimit;
    /* 0x004C */ float m_fYawLimit;
    /* 0x0050 */ float m_fDuration;
    /* 0x0054 */ float m_fInitialPitchLimit;
    /* 0x0058 */ float m_fInitialYawLimit;
    enum {
        CHUNK_VERSION = 0,
    };
};

// vtable: 0x0193EA8C
class Asura_Cutscene_Event_GUIMenu : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_GUIMenu(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void RenderAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void Finish();
    void InitPage();
    void DeInitPage();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    void SetMenuHash(unsigned int uHash);
    void SetDuration(float fDuration);
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
private:
    /* 0x0048 */ unsigned int m_uGUIMenuHash;
    /* 0x004C */ float m_fDuration;
    /* 0x0050 */ float m_fLastUpdateTime;
    /* 0x0054 */ bool m_bInitialised;
    typedef Asura_Cutscene_Event PARENT;
};

// vtable: 0x0193EB18
class Asura_Cutscene_Event_ConsoleVar : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_ConsoleVar(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void Finish();
    virtual void Initialise();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    void SetValue(const Asura_String &xValue);
    void SetConsoleVar(const Asura_GUIMenu_ConsoleVar &xConsoleVar);
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    enum EValueType {
        CONSOLE_VAR_INVALID = -1,
        CONSOLE_VAR_BOOL = 0,
        CONSOLE_VAR_INT = 1,
        CONSOLE_VAR_FLOAT = 2,
    };
private:
    /* 0x0048 */ Asura_String m_xValue;
    /* 0x0054 */ Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    /* 0x0074 */ Asura_Value m_xOriginalValue;
    /* 0x007C */ EValueType m_eValueType;
    typedef Asura_Cutscene_Event PARENT;
};

// vtable: 0x0193EC58
class Asura_Cutscene_Event_HDRSettings : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_HDRSettings(Asura_Cutscene *pxCutscene);
    virtual void Finish();
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    void SetHDRSettings(Asura_CameraData::HDRSettings &xSettings);
    void SetDuration(float fDuration);
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
private:
    /* 0x0048 */ float m_fDuration;
    /* 0x004C */ Asura_CameraData::HDRSettings m_xHDRSettings;
    static Asura_CameraData::HDRSettings s_xOriginalHDRSettings;
    static bool s_bHDRSet;
    typedef Asura_Cutscene_Event PARENT;
};

// vtable: 0x0193ECD0
class Asura_Cutscene_Event_FacialAnimation : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_FacialAnimation(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ unsigned int m_uAnimID;
    /* 0x004C */ unsigned int m_uAnimationFlags;
};

// vtable: 0x0193ECFC
class Asura_Cutscene_Event_MixerPreset : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_MixerPreset(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    /* 0x0048 */ unsigned int m_uMixerPreset;
};

// vtable: 0x0193ED28
class Asura_Cutscene_Event_DialogueEvent : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_DialogueEvent(Asura_Cutscene *pxCutscene);
    virtual ~Asura_Cutscene_Event_DialogueEvent();
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void Finish();
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    unsigned int GetDialogueEvent() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
private:
    /* 0x0048 */ unsigned int m_uDialogueEvent;
    /* 0x004C */ unsigned int m_uSpeaker;
    /* 0x0050 */ int m_iPlaybackHandle;
    /* 0x0054 */ bool m_bAllowPlayPastFinish;
};

// vtable: 0x0193ED88
class Asura_Cutscene_Event_MaterialResponseOverride : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_MaterialResponseOverride(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
private:
    /* 0x0048 */ unsigned int m_uOverrideHash;
};

// vtable: 0x0193EDB4
class Asura_Cutscene_Event_SkinElementVisibility : public Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event_SkinElementVisibility(Asura_Cutscene *pxCutscene);
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
private:
    /* 0x0048 */ Asura_Collection_Vector<unsigned int> m_xElementsToShow;
    /* 0x0058 */ Asura_Collection_Vector<unsigned int> m_xElementsToHide;
};

// vtable: 0x0193EDE0
class Asura_Cutscene_Event_FSFX : public Asura_Cutscene_Event {
    typedef Asura_Cutscene_Event PARENT;
public:
    Asura_Cutscene_Event_FSFX(Asura_Cutscene *pxCutscene);
    virtual ~Asura_Cutscene_Event_FSFX();
    virtual void Trigger(Asura_Cutscene *pxCutscene);
    virtual void UpdateAfterTrigger(Asura_Cutscene *pxCutscene);
    virtual void Finish();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk);
private:
    void UnSetFSFX();
    /* 0x0048 */ Asura_FSFX_Template *m_pxTemplate;
    /* 0x004C */ float m_fDuration;
    /* 0x0050 */ float m_fIntensity;
    /* 0x0054 */ bool m_bHasSetFSFX;
};
