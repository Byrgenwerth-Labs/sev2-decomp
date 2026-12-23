#pragma once

#include "Animation/Asura_Animation.h"
#include "Cutscene/Asura_Cutscene_Camera_Shake.h"
#include "Debugging/Asura_Assert.h"
#include "Collections/Deprecated/Asura_NameTree.h"

class Asura_Animation_IK_Solver;
class Asura_Bounding_Box;
class Asura_Chunk_Actor;
class Asura_Chunk_Stream;
class Asura_Collision_Object;
class Asura_Cutscene;
class Asura_Cutscene_Attachment;
class Asura_Cutscene_Track;
class Asura_Entity_Server;
class Asura_Euler_3;
class Asura_FacialAnimation_AnimationHandler_Cutscene;
class Asura_Hierarchy_Anim;
class Asura_Matrix_3x3;
class Asura_Physics_Object;
class Asura_String;
class Asura_Vector_3;






// guess: Asura_Cutscene_Actor_Type: read by 15 modules; narrowest common header (15 readers)
enum Asura_Cutscene_Actor_Type {
    ACAT_Camera = 0,
    ACAT_CameraTarget = 1,
    ACAT_Hierarchy = 2,
    ACAT_FirstProjectSpecific = 1000,
    ACAT_FORCE_INT = -1,
};


















// vtable: 0x0193D418
class Asura_Cutscene_Actor {
public:

    Asura_Cutscene_Actor(Asura_Cutscene *pxCutscene, int iType);
    virtual ~Asura_Cutscene_Actor(); // vtable +0x00
    static Asura_Cutscene_Actor *AllocateActor(int iActorType, bool bServer, Asura_Cutscene *pxCutscene);
    static Asura_Cutscene_Actor *Project_AllocateActor(int iActorType, bool bServer, Asura_Cutscene *pxCutscene);


    // match: 0x00D2C090
    virtual void PreDestructionCleanup() {} // vtable +0x04
    void SetExternalTrackControl(bool bSet);
    bool IsExternalTrackControl() const;
    void SetCollisions(bool bSet);




    // match: 0x00D2D2D0
    bool IsCollisionsEnabled() const { return (m_uActorFlags & 2) != 0; }
    // match: 0x00D2C0D0
    virtual bool IsCollisionsSupported() const { return Type == ACAT_Hierarchy; } // vtable +0x08
    void SetTrackTime(float fTime);
    float GetTrackTime() const;


    // match: 0x00D2C120
    virtual void SetAlpha(float fAlpha) {} // vtable +0x0C
    // match: 0x00D2C160
    virtual float GetAlpha() const { return 1.0f; } // vtable +0x10
    virtual void Initialise(); // vtable +0x14
    // match: 0x00D2C1A0
    virtual void InitialiseAttachments() {} // vtable +0x18
    virtual void Finish(); // vtable +0x1C
    virtual void Update(float fFrameTime); // vtable +0x20
    // match: 0x00D2C1E0
    virtual void Render() {} // vtable +0x24
    // match: 0x00D2C220
    virtual void SetTexturePriority() {} // vtable +0x28
    // match: 0x00D2C260
    virtual void RenderShadow() {} // vtable +0x2C
    // match: 0x00D2C2A0
    virtual void LoadFiles() {} // vtable +0x30
    // match: 0x00D2C2E0
    virtual bool IsHierarchyActor() const { return false; } // vtable +0x34
    // match: 0x00D2C320
    virtual bool IsCamera() const { return Type == ACAT_Camera; } // vtable +0x38
    // match: 0x00D2C370
    virtual bool IsCameraTarget() const { return Type == ACAT_CameraTarget; } // vtable +0x3C
    // match: 0x00D2C3C0
    virtual unsigned int GetDefaultTrackFlags() const { return 0; } // vtable +0x40
    // match: 0x00D2C400
    virtual int GetAnimationFlagsForLastFrame() const { return 0; } // vtable +0x44
    float GetLastPointTime() const;
    // match: 0x00D2C440
    virtual void GetSoundPosition(Asura_Vector_3 &xPosition) const { xPosition = Position; } // vtable +0x48
    virtual void UpdateOrientation(); // vtable +0x4C
    virtual bool LoadAnimFile(const Asura_String &xAnimName, Asura_String &xAnimFileName); // vtable +0x50
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Actor *pxChunk); // vtable +0x54

















    // match: 0x00D2C4A0
    virtual void NotifyDestruction(const Asura_Entity_Server *pxEntity) {} // vtable +0x58
    virtual bool GetCoarseBoundingBox(Asura_Bounding_Box &xAABB); // vtable +0x5C
    virtual void HideEntityToReplace(bool bHide); // vtable +0x60




    // match: 0x013D9840
    Asura_Cutscene *GetCutscene() { return Cutscene; }

    // match: 0x00D2C4E0
    virtual Asura_Vector_3 GetPositionForDialogue() const { return Position; } // vtable +0x64
    // match: 0x00D2C540
    virtual Asura_Vector_3 GetPosition() const { return Position; } // vtable +0x68
    // match: 0x00D2C5A0
    virtual Asura_Matrix_3x3 GetOrientation() const { return Orientation; } // vtable +0x6C

    /* 0x0004 */ int Type;
    /* 0x0008 */ Asura_String ActorName;
    /* 0x0014 */ unsigned int m_uActorFlags;
    /* 0x0018 */ unsigned int m_uGuid;
    /* 0x001C */ unsigned int m_uGuidToReplace;
    /* 0x0020 */ int NumberOfTracks;
    /* 0x0024 */ Asura_Cutscene_Track **Tracks;
    /* 0x0028 */ Asura_Cutscene *Cutscene;
    /* 0x002C */ int CurrentTrack;
    /* 0x0030 */ float m_fTrackTimer;
    /* 0x0034 */ bool m_bTryToHideEntityAgain;
    /* 0x0038 */ Asura_Vector_3 Position;
    /* 0x0044 */ Asura_Matrix_3x3 Orientation;
    /* 0x0068 */ bool m_bAttached;
    /* 0x006C */ Asura_Physics_Object *m_pxDynamicObject;

















    // match: 0x00D2C600
    virtual bool SetCollisionObject() { ASURA_ASSERT(false, "Not overridden for this class!"); return false; } // vtable +0x70
};









// vtable: 0x0193D7C0
class Asura_Cutscene_Actor_Hierarchy : public Asura_Cutscene_Actor {
public:
    Asura_Cutscene_Actor_Hierarchy(Asura_Cutscene *pxCutscene, Asura_Cutscene_Actor_Type eActorType);
    virtual ~Asura_Cutscene_Actor_Hierarchy();
    virtual void PreDestructionCleanup();
    virtual void Initialise();
    virtual void Finish();
    virtual void Update(float frameTime);
    virtual void LoadFiles();
    virtual bool LoadAnimFile(const Asura_String &animName, Asura_String &animFileName);













    // match: 0x00D2DCD0
    virtual bool IsHierarchyActor() const { return true; }
    // match: 0x00D2DD10
    virtual Asura_Animation *GetAnimation() const { return NULL; } // vtable +0x74
    const char *GetSkinName() const;
    // match: 0x00D2DD50
    virtual void UpdateAnimTimers() {} // vtable +0x78
    virtual void ChangeAnimation(int, float, int, float, float) = 0; // vtable +0x80
    virtual void ChangeAnimation(unsigned int, float, int, float) = 0; // vtable +0x7C
    virtual void PlayAnimationToPos(int, float, float, float, int, float, float) = 0; // vtable +0x84
    virtual unsigned int PlaySecondaryAnimation(int, float, int, float, float, float, bool, float) = 0; // vtable +0x88
    virtual unsigned int PlaySecondaryAnimationToPos(int, float, float, float, int, float, float, float, bool, float) = 0; // vtable +0x8C
    virtual void RemoveSecondaryAnimation(unsigned int) = 0; // vtable +0x90
    virtual void StopSecondaryAnimation(unsigned int) = 0; // vtable +0x94
    virtual void ChangeTextureAnimation(int, float, unsigned int) = 0; // vtable +0x98



    // match: 0x00D2DD90
    virtual void PlayFacialAnimation(unsigned int uAnimID, float fStartTime, bool bLooped) {} // vtable +0x9C
    void ActivateAttachment(unsigned int uID, bool bActivate);
    Asura_Cutscene_Attachment *GetAttachmentByID(unsigned int uID);
    Asura_Cutscene_Attachment *GetAttachmentByIndex(int iIndex);
    int GetNumAttachments() const;



    // match: 0x00D300C0
    void SetIgnoreAnimMovement(bool bSet) { m_bIgnoreAnimMovement = bSet; }
    bool GetIgnoreAnimMovement() const;

    // match: 0x00D30110
    void SetScaleAnimDurationWithSpeed(bool bSet) { m_bScaleAnimDurationWithSpeed = bSet; }


    /* 0x0070 */ Asura_Collision_Object *m_pxCollisionObject;
    virtual bool SetCollisionObject();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Actor *pxChunk);
    virtual bool GetCoarseBoundingBox(Asura_Bounding_Box &xAABB);
    void SetHidden(bool bHidden);
    virtual Asura_Vector_3 GetPositionForDialogue() const;
    /* 0x0074 */ int m_aiSkinID[3];
    /* 0x0080 */ int AnimID;
    /* 0x0084 */ int m_iAnimationFlags;
    /* 0x0088 */ float m_fAnimationDelay;
    /* 0x008C */ unsigned int m_uHierarchyFlags;
    /* 0x0090 */ int m_iNumberOfAttachments;
    /* 0x0094 */ Asura_Cutscene_Attachment **m_ppxAttachments;
    /* 0x0098 */ unsigned int m_uIKTemplateID;
    /* 0x009C */ unsigned int m_uFaceID;
    /* 0x00A0 */ bool m_bIgnoreAnimMovement;
    /* 0x00A1 */ bool m_bScaleAnimDurationWithSpeed;









};









// vtable: 0x0193DA08
class Asura_ClientCutscene_Actor_Hierarchy : public Asura_Cutscene_Actor_Hierarchy {
public:
    Asura_ClientCutscene_Actor_Hierarchy(Asura_Cutscene *pxCutscene, Asura_Cutscene_Actor_Type eActorType);
    virtual void Initialise();
    virtual void InitialiseAttachments();
    virtual void Finish();
    virtual void Render();
    virtual void RenderShadow();
    virtual void SetTexturePriority();
    virtual void SetAlpha(float fAlpha);
    virtual float GetAlpha() const;
















    // match: 0x00D2F940
    virtual Asura_Animation *CreateAnimation(const unsigned int uSkinHashID) const { return new Asura_Animation(uSkinHashID); } // vtable +0xA0
    // match: 0x00D2F9F0
    virtual Asura_Animation *GetAnimation() const { return m_pxAnimation; }

    virtual void UpdateAnimTimers();
    virtual void ChangeAnimation(int iAnimationID, float fTime, int iFlags, float fTweenDuration, float fAnimDelay);
    virtual void ChangeAnimation(unsigned int xAnimHashID, float fTime, int iFlags, float fTweenDuration);
    virtual void PlayAnimationToPos(int iAnimationID, float fTime, float fStartTimer, float fEndTimer, int iFlags, float fTweenDuration, float fAnimDelay);
    virtual unsigned int PlaySecondaryAnimation(int iAnimationID, float fTime, int iFlags, float fWeight, float fTweenIn, float fTweenOut, bool bAutoRemove, float fAnimDelay);
    virtual unsigned int PlaySecondaryAnimationToPos(int iAnimationID, float fTime, float fStartTimer, float fEndTimer, int iFlags, float fWeight, float fTweenIn, float fTweenOut, bool bAutoRemove, float fAnimDelay);
    virtual void RemoveSecondaryAnimation(unsigned int uControllerHash);
    virtual void StopSecondaryAnimation(unsigned int uControllerHash);
    virtual int GetAnimationFlagsForLastFrame() const;
    virtual void ChangeTextureAnimation(int iSequence, float fSpeed, unsigned int uFlags);
    virtual void PlayFacialAnimation(unsigned int uAnimID, float fStartTime, bool bLooped);
    virtual void GetSoundPosition(Asura_Vector_3 &xPosition) const;
    static bool DontRender;
protected:
    /* 0x00A4 */ Asura_Animation *m_pxAnimation;
    /* 0x00A8 */ unsigned int m_uAnimationControllerID;
    /* 0x00AC */ float m_fLastAnimTimer;
    /* 0x00B0 */ bool m_bNoSoundThisFrame;
    /* 0x00B4 */ Asura_Animation_IK_Solver *m_pxIKSolver;
    /* 0x00B8 */ Asura_FacialAnimation_AnimationHandler_Cutscene *m_pxFaceAnimHandler;
};




























// vtable: 0x0193DB98
class Asura_Cutscene_Actor_Camera : public Asura_Cutscene_Actor {
public:
    Asura_Cutscene_Actor_Camera(Asura_Cutscene *pxCutscene, int iType);
    virtual void Initialise();
    virtual void Update(float frameTime);
    virtual unsigned int GetDefaultTrackFlags() const;
    const Asura_Vector_3 &GetStartPosition() const;
    const Asura_Cutscene_Actor *GetTarget() const;
    Asura_Cutscene_Actor *GetTarget();
    virtual void ChangeAnimation(int iIndex, float fStartTime, int iEventAnimationFlags); // vtable +0x74
    const char *GetInitialTargetName() const;
    void SetCameraTarget(const char *pszName);













    // match: 0x00D3D190
    float GetFOV() const { return m_fCurrentFOV; }
    // match: 0x00D3D4C0
    void SetFOV(float fFOV) { m_fCurrentFOV = fFOV; }
    float GetInitialFOV() const;
    void SetInitialFOV(float);
    float GetInitialNearClip() const;
    void SetInitialNearClip(float);
    float GetInitialFarClip() const;
    void SetInitialFarClip(float);
    unsigned int GetCameraFlags() const;
    void SetCameraFlags(unsigned int);



    // match: 0x00D33F20
    float GetCameraInterpolationTime() const { return m_fCameraInterpolationTime; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Actor *pxChunk);
    const Asura_Cutscene_Camera_Shake &GetInitialShake() const;
    Asura_Cutscene_Camera_Shake &GetInitialShake();
    void SetInitialShake(Asura_Cutscene_Camera_Shake &);
    void ChangeShake(const Asura_Cutscene_Camera_Shake &xShake, float fChangeDuration);
    static void SetPlayerControlEuler(const Asura_Euler_3 &);
    static void RotatePlayerControlEuler(const Asura_Euler_3 &);





    // match: 0x00D3FD00
    float GetPlayerControlYawLimit() const { return m_fPlayerControlYawLimit; }
    // match: 0x00D3FD40
    float GetPlayerControlPitchLimit() const { return m_fPlayerControlPitchLimit; }
    // match: 0x00D3FD80
    void SetPlayerControlYawLimit(float fLimit) { m_fPlayerControlYawLimit = fLimit; }
    // match: 0x00D3FDD0
    void SetPlayerControlPitchLimit(float fLimit) { m_fPlayerControlPitchLimit = fLimit; }
protected:
    void UpdateAsuraCamera() const;
    /* 0x0070 */ Asura_String m_xTargetName;
    /* 0x007C */ float m_fInitialFOV;
    /* 0x0080 */ float m_fNearClip;
    /* 0x0084 */ float m_fFarClip;
    /* 0x0088 */ Asura_Cutscene_Actor *Target;
    /* 0x008C */ Asura_Hierarchy_Anim *m_pxAnim;
    /* 0x0090 */ float m_fAnimTimer;
    /* 0x0094 */ float m_fLastAnimUpdateTime;
    /* 0x0098 */ float m_fCameraInterpolationTime;
    /* 0x009C */ int m_iAnimationFlags;
    /* 0x00A0 */ float m_fCurrentFOV;
    /* 0x00A4 */ Asura_Cutscene_Camera_Shake m_xInitialShake;
    /* 0x00C0 */ Asura_Cutscene_Camera_Shake m_xChangedShake;
    /* 0x00DC */ Asura_Cutscene_Camera_Shake m_xLastShake;
    /* 0x00F8 */ float m_fShakeChangeStartTime;
    /* 0x00FC */ float m_fShakeChangeEndTime;
    /* 0x0100 */ unsigned int m_uCameraFlags;
    /* 0x0104 */ float m_fPlayerControlYawLimit;
    /* 0x0108 */ float m_fPlayerControlPitchLimit;
    /* 0x010C */ float m_fInitialPlayerControlYawLimit;
    /* 0x0110 */ float m_fInitialPlayerControlPitchLimit;
    /* 0x0114 */ float m_fAsuraInitialFOV;
    /* 0x0118 */ Asura_Vector_3 m_xAsuraInitialPosition;
    /* 0x0124 */ Asura_Matrix_3x3 m_xAsuraInitialOrientation;
    static Asura_Euler_3 s_xPlayerControlEuler;
};







// vtable: 0x0193D5D0
class Asura_ClientCutscene_Actor_Camera : public Asura_Cutscene_Actor_Camera {
public:






    // match: 0x00D2CBB0
    Asura_ClientCutscene_Actor_Camera(Asura_Cutscene *pxCutscene) : Asura_Cutscene_Actor_Camera(pxCutscene, ACAT_Camera) {}
    virtual void Update(float frameTime);
    void SetTarget(Asura_Cutscene_Actor *);
    static bool Disable;
};





// vtable: 0x0193D660
class Asura_Cutscene_Actor_CameraTarget : public Asura_Cutscene_Actor {
public:




    // match: 0x00D2CDC0
    Asura_Cutscene_Actor_CameraTarget(Asura_Cutscene *pxCutscene, int iType) : Asura_Cutscene_Actor(pxCutscene, iType) {}
};
