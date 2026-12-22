#pragma once

#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Entity/Container/Asura_ContainerState.h"

class Asura_Animation;
class Asura_AnimationAttachment_Animation;
class Asura_AnimationAttachment_ClientContainerInstance;
class Asura_AnimationAttachment_Corona;
class Asura_Chunk_CutsceneAttachment;
class Asura_Chunk_Stream;


enum Asura_Cutscene_Attachment_Type {
    AsuraCutsceneAttachment_Hierarchy = 0,
    AsuraCutsceneAttachment_UNUSED_WAS_Shape = 1,
    AsuraCutsceneAttachment_Actor = 2,
    AsuraCutsceneAttachment_Entity = 3,
    AsuraCutsceneAttachment_Corona = 4,
    AsuraCutsceneAttachment_PFX = 5,
    AsuraCutsceneAttachment_SoundEvent = 6,
    AsuraCutsceneAttachment_Container = 7,
    AsuraCutsceneAttachment_FirstProjectSpecific = 1000,
};




















// vtable: 0x0193DD6C
class Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual ~Asura_Cutscene_Attachment(); // vtable +0x00
    virtual int GetType() const = 0; // vtable +0x04
    virtual void Initialise(); // vtable +0x08
    virtual void Finish(); // vtable +0x0C


    // match: 0x00D34C60
    virtual void Update(float fFrameTime) { } // vtable +0x10
    // match: 0x00D34CA0
    virtual void Render() { } // vtable +0x14
    // match: 0x00D34CE0
    virtual void RenderShadow() { } // vtable +0x18
    virtual void SetTexturePriority(); // vtable +0x1C
    // match: 0x00D34D20
    virtual void PreDestructionCleanup() { } // vtable +0x20
    // match: 0x00D34D60
    virtual void InvalidateBonesUpdateFrameStamp() { } // vtable +0x24
    void Activate(bool bActive);
    bool IsActive() const;
    static Asura_Cutscene_Attachment *AllocateAttachment(Asura_Cutscene_Actor_Hierarchy *pxActor, int iType);



















    // match: 0x00D35490
    Asura_Cutscene *GetCutscene() { return m_pxActor->Cutscene; }
    bool GetPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xMat);
    void SetMarkerName(Asura_String &xMarkerName);
    void SetName(const char *pcName);


    // match: 0x00D2F260
    unsigned int GetID() const { return m_uID; }
    bool IsPlayingOnServer();
    Asura_Animation *GetAnimation() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk); // vtable +0x28
protected:













    // match: 0x00D34DA0
    virtual void HandleActiveStatusChange() { } // vtable +0x2C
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











// vtable: 0x0193DE68
class Asura_Cutscene_Attachment_Hierarchy : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Hierarchy(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual ~Asura_Cutscene_Attachment_Hierarchy();



    // match: 0x00D355F0
    virtual int GetType() const { return AsuraCutsceneAttachment_Hierarchy; }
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


















// vtable: 0x0193DF94
class Asura_Cutscene_Attachment_Actor : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Actor(Asura_Cutscene_Actor_Hierarchy *pxActor);



    // match: 0x00D36130
    virtual int GetType() const { return AsuraCutsceneAttachment_Actor; }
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


















// vtable: 0x0193E008
class Asura_Cutscene_Attachment_Entity : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Entity(Asura_Cutscene_Actor_Hierarchy *pxActor);



    // match: 0x00D36840
    virtual int GetType() const { return AsuraCutsceneAttachment_Entity; }
    virtual void Render();
    virtual void Initialise();
    virtual void Finish();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
    static void ActivateEntity(unsigned int uGUID, unsigned short usClassification, bool bActivate, bool bIgnoreModuleLinking);
    static bool MoveEntity(unsigned int uGUID, unsigned short usClassification, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri, bool bFirstUpdate);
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






























// vtable: 0x0193E098
class Asura_Cutscene_Attachment_Corona : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_Corona(Asura_Cutscene_Actor_Hierarchy *pxActor);



    // match: 0x00D373D0
    virtual int GetType() const { return AsuraCutsceneAttachment_Corona; }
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















// vtable: 0x0193E0D4
class Asura_Cutscene_Attachment_PFX : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_PFX(Asura_Cutscene_Actor_Hierarchy *pxActor);



    // match: 0x00D37B10
    virtual int GetType() const { return AsuraCutsceneAttachment_PFX; }
    virtual void Finish();
    virtual void Update(float fTime);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk);
protected:
    virtual void HandleActiveStatusChange();
    void UpdatePosition();
    /* 0x004C */ unsigned int m_uEffectTemplateHash;
    /* 0x0050 */ unsigned int m_uEffectID;
    /* 0x0054 */ bool m_bHasUpdatedPosition;
};


















// vtable: 0x0193E110
class Asura_Cutscene_Attachment_SoundEvent : public Asura_Cutscene_Attachment {
public:
    Asura_Cutscene_Attachment_SoundEvent(Asura_Cutscene_Actor_Hierarchy *pxActor);



    // match: 0x00D37FD0
    virtual int GetType() const { return AsuraCutsceneAttachment_SoundEvent; }
    unsigned int GetSoundEventHash() const;
    virtual void Finish();
    virtual void Update(float fTime);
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

















// vtable: 0x0193E14C
class Asura_Cutscene_Attachment_Container : public Asura_Cutscene_Attachment {
    typedef Asura_Cutscene_Attachment PARENT;
public:
    Asura_Cutscene_Attachment_Container(Asura_Cutscene_Actor_Hierarchy *pxActor);
    virtual ~Asura_Cutscene_Attachment_Container();



    // match: 0x00D38710
    virtual int GetType() const { return AsuraCutsceneAttachment_Container; }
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
