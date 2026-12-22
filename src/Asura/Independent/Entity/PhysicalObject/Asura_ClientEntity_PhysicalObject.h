#pragma once

#include "Entity/Asura_Entity_Renderable.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Core/Asura_HashedList.h"
class Asura_Animation;
class Asura_AnimationAttachment;
class Asura_Bounding_Box;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Message_PhysicalObject_ClientUpdate;
class Asura_Message_PlayPFXOnEntity;
class Asura_MetaTag_Query;
class Asura_Movement_System;
class Asura_PhysicalObject_AttachmentManager;
class Asura_Quat;
class Asura_Vector_3;
class Axon_GS2_AnimSequenceData_Handler;
class Axon_Gamescene_AnimSequenceData;
// vtable: 0x01950CA0
// vtable: 0x01950D10
// pdbx: 0x246DC, 296 bytes
class Asura_ClientEntity_PhysicalObject : public Asura_Entity_Renderable {
protected:
    Asura_ClientEntity_PhysicalObject(unsigned short usClassification);
    virtual ~Asura_ClientEntity_PhysicalObject();
public:


















    // match: 0x00E10EA0
    // Asura_ClientEntity_PhysicalObject::IsDead
    bool IsDead() const { return m_fHealth <= 0.0f; }
    // match: 0x00E10CC0
    // Asura_ClientEntity_PhysicalObject::GetHealth
    virtual float GetHealth() const { return m_fHealth; } // vtable +0x40
    bool SetSkinAndAnimID(unsigned int uSkinID, unsigned int uAnimID, int iAnimFlags, float fAnimTimer, float fServerTime);
    void SetShapeScale(const float);
    void SetAmbientColour(unsigned int uARGB, bool bForceAmbient);
    void InitialiseInstancePositionAndOrientation();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void MakeDead(); // vtable +0x44
    void PlayDialogue(const unsigned int uDialogueHash, bool bForcePlay);
    bool IsPlayingDialogue(const unsigned int uDialogueHash) const;
    void StopDialogue();
    void PlaySoundEvent(const unsigned int uSoundEventHash);
    bool IsPlayingSoundEvent(const unsigned int uSoundEventHash) const;
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);















    // match: 0x00E10D00
    // Asura_ClientEntity_PhysicalObject::GetAnimation
    virtual Asura_Animation *GetAnimation() const { return m_xSkinInstance.GetAnimation(); } // vtable +0x48
    const Asura_Skin_Instance &GetSkinInstance() const;
    // match: 0x00E14FA0
    Asura_Skin_Instance &GetSkinInstance() { return m_xSkinInstance; }








    // match: 0x00DB43E0
    bool GetMarkerLocationFromHash(unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientMat, bool bUseWorldSpace, int iAttachmentID, const bool bUseCachedData) const
    {
        return m_xSkinInstance.GetMarkerLocationFromHash(uMarkerHash, pxPosition, pxOrientMat, bUseWorldSpace, iAttachmentID, bUseCachedData);
    }
    virtual void HideForCutscene(bool bHide); // vtable +0x4C
    virtual void RenderShadow();
    virtual bool HasShadow();
    virtual bool LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData);
    void RenderInSkybox(const Asura_Vector_3 &xOffset, float fRed, float fGreen, float fBlue, bool bUpdateTimer);
    virtual bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, float fServerTime, const bool bWithPhysics); // vtable +0x58
    virtual bool LinkToParent(const unsigned int uParentGuid, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, const unsigned int uBoneID, float fServerTime, unsigned int uUniqueID); // vtable +0x54
    virtual bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const unsigned int uBoneID, const Asura_Vector_3 &xPosition, float fServerTime); // vtable +0x50
    virtual bool UnlinkFromParent(float fServerTime); // vtable +0x5C

    Asura_AnimationAttachment *GetParentAttachment() { return m_pxParentAttachment; }
    const Asura_AnimationAttachment *GetParentAttachment() const { return m_pxParentAttachment; } // match: 0x01589A00

    bool IsAttachedWithPhysics() const;
    void SetParentLinkServerTime(float);
    virtual void Update();






    // match: 0x00E13EF0
    unsigned int GetParentGuid() const { return m_uParentGuid; }

    // match: 0x00E14FE0
    float GetParentLinkServerTime() const { return m_fParentLinkServerTime; }






    // match: 0x00E10DA0
    // Asura_ClientEntity_PhysicalObject::CanCurrentlyUseMoves
    virtual bool CanCurrentlyUseMoves() const { return m_pxMovementSystem != NULL; } // vtable +0x60
    Asura_Movement_System *GetMovementSystem();
    const Asura_Movement_System *GetMovementSystem() const;
    virtual const Asura_Vector_3 &GetCurrentPosition() const;
    virtual const Asura_Matrix_3x3 &GetCurrentOrientation() const;
    virtual void GetCurrentVelocity(Asura_Vector_3 &xVelocity) const;
    Asura_PhysicalObject_AttachmentManager *CreateDefaultAttachmentManager();


    // match: 0x00E10DF0
    // Asura_ClientEntity_PhysicalObject::CreateAttachmentManager
    virtual Asura_PhysicalObject_AttachmentManager *CreateAttachmentManager() { return CreateDefaultAttachmentManager(); } // vtable +0x64
    Asura_PhysicalObject_AttachmentManager *GetAttachmentManager() { return m_pxAttachmentManager; }
    // match: 0x016C7B50
    const Asura_PhysicalObject_AttachmentManager *GetAttachmentManager() const { return m_pxAttachmentManager; }
    // match: 0x00E4B490
    Axon_GS2_AnimSequenceData_Handler *GetAnimSequenceHandler() { return m_pxGS2SequenceHandler; }
    const Axon_GS2_AnimSequenceData_Handler *GetAnimSequenceHandler() const;
    virtual void OnVisibilityChanged();
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const;


    // match: 0x00E10E40
    // Asura_ClientEntity_PhysicalObject::GetCanPlayDialogue
    virtual bool GetCanPlayDialogue() const { return !IsDead(); }
    virtual void PreDestructionShutdown();







    // match: 0x00E10F10
    // Asura_ClientEntity_PhysicalObject::FetchCurrentMetaTagContext
    virtual void FetchCurrentMetaTagContext(Asura_MetaTag_Query &xQuery) const {} // vtable +0x68
    // match: 0x00E10F50
    // Asura_ClientEntity_PhysicalObject::FetchGamesceneAnimMappingData
    virtual void FetchGamesceneAnimMappingData(void *&pMappingData) { pMappingData = NULL; } // vtable +0x6C
    // match: 0x00E10FA0
    // Asura_ClientEntity_PhysicalObject::ReturnGamesceneAnimMappingData
    virtual void ReturnGamesceneAnimMappingData(void *pMappingData) {} // vtable +0x70
    void PlayPFXOnEntity(const unsigned int uPFXHash, const unsigned int uMarkerHash, const bool bAttach);
    void AttachBoneRelativePFX(const unsigned int uPFXHash, const unsigned int uBoneIndex, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection);
protected:
    virtual void OnEntityActivate();
    virtual void Render();
    virtual void SetTexturePriority();
    void SetParentGuid(unsigned int);
    virtual void HandleAnimSequenceData(const Axon_Gamescene_AnimSequenceData &xData); // vtable +0x74
    virtual Axon_GS2_AnimSequenceData_Handler *CreateAnimSequenceHandler(); // vtable +0x78
    virtual void DestroyAnimSequenceHandler(Axon_GS2_AnimSequenceData_Handler *pxHandler); // vtable +0x7C
    virtual void UpdateGamesceneAnims(); // vtable +0x80
    virtual void UpdateAnimation(); // vtable +0x84
    virtual void UpdateDialogue(); // vtable +0x88
    void ProcessClientUpdate(const Asura_Message_PhysicalObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri, ASURA_MSG_ID eMessageID);
    void UpdateHealth(float fHealth, float fServerTime);


















    // match: 0x00E10FE0
    // Asura_ClientEntity_PhysicalObject::HealthChanged
    virtual void HealthChanged(float fHealth) {} // vtable +0x8C
    void InitialiseHealth(float fHealth);
    virtual void SetEntityCurrentlyMoving(bool bMoving);
    void ForceUpdate();
    float GetHealthTimestamp() const;
    float GetSkinAnimTimestamp() const;
    void SetClientControlsSkinAndAnim(bool bSet) { m_bClientControlsSkinAndAnim = bSet; }





    // match: 0x00E15020
    bool GetClientControlsSkinAndAnim() const { return m_bClientControlsSkinAndAnim ? true : false; }
    // match: 0x00E16760
    bool GetIgnoreForLOS() const { return !m_bIsInLOSList; }

    // match: 0x00E11020
    // Asura_ClientEntity_PhysicalObject::HandlesOwnLOSWhenAttached
    virtual bool HandlesOwnLOSWhenAttached() const { return false; } // vtable +0x90
    virtual bool WasRenderedThisFrame() const;
    void UpdateVisibilityWhileAttached();
    void ProcessPlayPFXOnEntity(const Asura_Message_PlayPFXOnEntity *pxData);
    void SetSkyboxObject(bool bSet);
    void SetIgnoreForLOS(bool bSet);
    void FinishUnlinkingFromParent(float fServerTime);
    int &GetSoundEventHandle();
private:
    void UpdateSoundEvent();
protected:

    // match: 0x00E15070
    bool GetSkyboxObject() const { return m_bSkyboxObject ? true : false; }


    // match: 0x00E150C0
    void SetStaticDoneUpdate(bool bSet) { m_bStaticDoneUpdate = bSet; }
    // match: 0x00E15120
    bool GetStaticDoneUpdate() const { return m_bStaticDoneUpdate ? true : false; }
    // match: 0x00E15170
    void SetAnimChanged(bool bSet) { m_bAnimChanged = bSet; }
    // match: 0x00E151D0
    bool GetAnimChanged() const { return m_bAnimChanged ? true : false; }
    /* 0x0058 */ Asura_Movement_System *m_pxMovementSystem;
    /* 0x005C */ Asura_PhysicalObject_AttachmentManager *m_pxAttachmentManager;
    /* 0x0060 */ Axon_GS2_AnimSequenceData_Handler *m_pxGS2SequenceHandler;
private:
    /* 0x0064 */ float m_fHealth;
    /* 0x0068 */ float m_fLastHealthServerTimestamp;
    /* 0x006C */ mutable Asura_Skin_Instance m_xSkinInstance;
    /* 0x00F0 */ float m_fLastSkinIDServerTimestamp;
    union {
        /* 0x00F4 */ unsigned int m_uFlags;
        struct {
            /* 0x00F4:0 */ unsigned int m_bStaticDoneUpdate : 1;
            /* 0x00F4:1 */ unsigned int m_bAnimChanged : 1;
            /* 0x00F4:2 */ unsigned int m_bClientControlsSkinAndAnim : 1;
            /* 0x00F4:3 */ unsigned int m_bAttachedWithPhysics : 1;
            /* 0x00F4:4 */ unsigned int m_bSkyboxObject : 1;
            /* 0x00F4:5 */ unsigned int m_bUpdatableDueToGS2Anim : 1;
        };
    };
    /* 0x00F8 */ unsigned int m_uParentGuid;
    /* 0x00FC */ Asura_AnimationAttachment *m_pxParentAttachment;
    /* 0x0100 */ float m_fParentLinkServerTime;
    /* 0x0104 */ int m_iDialogueHandle;
    /* 0x0108 */ int m_iSoundEventHandle;
public:



















    static Asura_ClientEntity_PhysicalObject *FindEntity(unsigned int uGuid);
    // match: 0x00E18480
    static Asura_ClientEntity_PhysicalObject *FindEntityIncludingDestroyed(unsigned int uGuid) { return s_xList.FindObject(uGuid, false); }
    static const Asura_Hashed_List<Asura_ClientEntity_PhysicalObject> *GetList();
private:
    static Asura_Hashed_List<Asura_ClientEntity_PhysicalObject> s_xList;
public:
    typedef Asura_Entity_Renderable PARENT;
};
