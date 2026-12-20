#pragma once

class Asura_Chunk_CutsceneEvent;
class Asura_Chunk_Stream;
class Asura_Cutscene;
class Asura_Cutscene_Actor;

// vtable: 0x0193E320
class Asura_Cutscene_Event {
public:
    Asura_Cutscene_Event(int iEventType, Asura_Cutscene *pxCutscene);
    virtual ~Asura_Cutscene_Event(); // vtable +0x00
    static Asura_Cutscene_Event *AllocateEvent(int iEventType, Asura_Cutscene *pxCutscene);
    static Asura_Cutscene_Event *Project_AllocateEvent(int iEventType, Asura_Cutscene *pxCutscene);
    virtual void PreDestructionCleanup(Asura_Cutscene *); // vtable +0x04
    virtual void Initialise(); // vtable +0x08
    virtual void Finish(); // vtable +0x0C
    virtual void Trigger(Asura_Cutscene *); // vtable +0x10
    virtual void UpdateAfterTrigger(Asura_Cutscene *); // vtable +0x14
    virtual void RenderAfterTrigger(Asura_Cutscene *); // vtable +0x18
    virtual void LoadFiles(); // vtable +0x1C
    void Update(Asura_Cutscene *pxCutscene);
    void Render(Asura_Cutscene *pxCutscene);
    bool HasBeenTriggered() const;
    bool IsTimeToTrigger(float fCurCutsceneTime);
    void HandleCutsceneLoopBack(float fLoopBackTriggerTime, float fTimeToLoopBackTo);
    bool AffectsActor(const Asura_Cutscene_Actor *pActor) const;
    int GetType() const;
    bool ShouldSkipWhenAdvancingTime();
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
