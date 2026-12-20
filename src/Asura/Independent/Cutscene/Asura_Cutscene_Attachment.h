#pragma once

#include "Entity/Container/Asura_ContainerState.h"

class Asura_Animation;
class Asura_AnimationAttachment_Animation;
class Asura_AnimationAttachment_ClientContainerInstance;
class Asura_AnimationAttachment_Corona;
class Asura_Chunk_CutsceneAttachment;
class Asura_Chunk_Stream;
class Asura_Cutscene;
class Asura_Cutscene_Actor;
class Asura_Cutscene_Actor_Hierarchy;

// pdbx: 0x16557, 76 bytes, vtable 0x0193DD6C
class Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual ~Asura_Cutscene_Attachment();
    virtual int GetType() const = 0;
    virtual void Initialise();
    virtual void Finish();
    virtual void Update(float fFrameTime) { }
    virtual void Render() { }
    virtual void RenderShadow() { }
    virtual void SetTexturePriority();
    virtual void PreDestructionCleanup() { }
    void Activate(bool bActive);
    bool IsActive() const;
    virtual void InvalidateBonesUpdateFrameStamp() { }
    static Asura_Cutscene_Attachment *AllocateAttachment(Asura_Cutscene_Actor_Hierarchy *pxActor, int iType);
    Asura_Cutscene *GetCutscene();
    bool GetPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOrient);
    void SetMarkerName(Asura_String &xName);
    void SetName(const char *pcName);
    unsigned int GetID() const { return m_uID; }
    bool IsPlayingOnServer();
    Asura_Animation *GetAnimation() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange() { }
    /* 0x0004 */ Asura_Cutscene_Actor_Hierarchy *m_pxActor;
    /* 0x0008 */ Asura_String m_xMarkerName;
    /* 0x0014 */ unsigned int m_uFlags;
    /* 0x0018 */ Asura_String m_xName;
    /* 0x0024 */ unsigned int m_uID;
    /* 0x0028 */ Asura_Quat m_xOffsetOrient;
    /* 0x0038 */ Asura_Vector_3 m_xOffsetPos;
    /* 0x0044 */ bool m_bActive;
    /* 0x0048 */ Asura_Animation *m_pxAnimation;
private:
    static Asura_Cutscene_Attachment *Project_AllocateAttachment(Asura_Cutscene_Actor_Hierarchy *pxParentActor, int iType);
};

// pdbx: 0x16568, 96 bytes, vtable 0x0193DE68
class Asura_Cutscene_Attachment_Hierarchy : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Hierarchy(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual ~Asura_Cutscene_Attachment_Hierarchy();
    virtual int GetType() const;
    virtual void Initialise();
    virtual void Finish();
    virtual void PreDestructionCleanup();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange();
    /* 0x004C */ int m_aiSkinID[3];
    /* 0x0058 */ int m_iAnimID;
    /* 0x005C */ Asura_AnimationAttachment_Animation *m_pxAnimAttachment;
};

// pdbx: 0x1657B, 92 bytes, vtable 0x0193DF94
class Asura_Cutscene_Attachment_Actor : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Actor(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual int GetType() const;
    virtual void Initialise();
    virtual void Update(float fFrameTime);
    virtual void Render();
    virtual void RenderShadow();
    virtual void SetTexturePriority();
    Asura_Cutscene_Actor *GetActor() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange();
    /* 0x004C */ Asura_String m_xAttachedActorName;
    /* 0x0058 */ Asura_Cutscene_Actor *m_pxAttachedActor;
};

// pdbx: 0x16591, 96 bytes, vtable 0x0193E008
class Asura_Cutscene_Attachment_Entity : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Entity(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual int GetType() const;
    virtual void Render();
    virtual void Initialise();
    virtual void Finish();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
    static void ActivateEntity(unsigned int uGUID, unsigned short usClassification, bool bActivate, bool bForce);
    static bool MoveEntity(unsigned int uGUID, unsigned short usClassification, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, bool bForce);
    unsigned int GetAttachedGuid() const;
protected:
    virtual void HandleActiveStatusChange();
    void UpdatePosition();
    /* 0x004C */ Asura_Vector_3 m_xLastEntityPositionSet;
    /* 0x0058 */ unsigned int m_uEntityGUID;
    /* 0x005C */ unsigned short m_usEntityClassification;
    /* 0x005E */ bool m_bHasUpdated;
    /* 0x005F */ bool m_bEntityTypeAsserted;
    typedef Asura_Cutscene_Attachment PARENT;
};

// pdbx: 0x165A3, 108 bytes, vtable 0x0193E098
class Asura_Cutscene_Attachment_Corona : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Corona(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual int GetType() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange();
    /* 0x004C */ float m_fRed;
    /* 0x0050 */ float m_fGreen;
    /* 0x0054 */ float m_fBlue;
    /* 0x0058 */ float m_fSize;
    /* 0x005C */ unsigned int m_uCoronaFlags;
    /* 0x0060 */ int m_iTextureID;
    /* 0x0064 */ int m_iTextureIDForSave;
    /* 0x0068 */ Asura_AnimationAttachment_Corona *m_pxAnimationAttachment;
};

// pdbx: 0x165B5, 88 bytes, vtable 0x0193E0D4
class Asura_Cutscene_Attachment_PFX : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_PFX(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual int GetType() const;
    virtual void Finish();
    virtual void Update(float fFrameTime);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange();
    void UpdatePosition();
    /* 0x004C */ unsigned int m_uEffectTemplateHash;
    /* 0x0050 */ unsigned int m_uEffectID;
    /* 0x0054 */ bool m_bHasUpdatedPosition;
};

// pdbx: 0x165C8, 96 bytes, vtable 0x0193E110
class Asura_Cutscene_Attachment_SoundEvent : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_SoundEvent(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual int GetType() const;
    unsigned int GetSoundEventHash() const;
    virtual void Finish();
    virtual void Update(float fFrameTime);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange();
    void UpdatePosition();
    /* 0x004C */ unsigned int m_uSoundEvent;
    /* 0x0050 */ float m_fTriggerRadius;
    /* 0x0054 */ unsigned int m_uSoundFlags;
    /* 0x0058 */ int m_iSoundHandle;
    /* 0x005C */ bool m_bHasTriggered;
};

// pdbx: 0x165DA, 120 bytes, vtable 0x0193E14C
class Asura_Cutscene_Attachment_Container : public Asura_Cutscene_Attachment {
    typedef Asura_Cutscene_Attachment PARENT;
public:
    Asura_Cutscene_Attachment_Container(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual ~Asura_Cutscene_Attachment_Container();
    virtual int GetType() const;
    virtual void Initialise();
    virtual void Finish();
    unsigned int GetContainerHash() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange();
    /* 0x004C */ unsigned int m_uContainer;
    /* 0x0050 */ Asura_Container_InputState m_xInputState;
    /* 0x0074 */ Asura_AnimationAttachment_ClientContainerInstance *m_pxContainerAttachment;
};
