#pragma once
#include "Blueprint/Asura_Blueprint.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Core/Asura_BitPacker.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Entity/Locations/Sniper2_ClientEntity_ViewPoint.h"
#include "Camera/Sniper2_Tracking_Camera_Path.h"
class Asura_AVector3;
class Asura_Animation;
class Asura_AnimationAttachment_ClientContainerInstance;
class Asura_Container_InputState;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_OBB;
class Asura_PFX_Effect;
class Asura_Plane;
template <typename T> class Asura_Spline;
class Asura_Vector_3;
class Sniper2_BulletCam_Phase;
class Sniper2_ClientEntity_Actor;
class Sniper2_ClientEntity_PhysicalObject;
class Sniper2_SynchronisedBulletCam_Data;
// guess: uSNIPER2_MAX_DAMAGED_BODY_PARTS in this header: it bounds m_auBPDBlueprints here and is used in Sniper2_BulletCam_Phase.cpp
const unsigned int uSNIPER2_MAX_DAMAGED_BODY_PARTS = 10; // data: 0x01A0CDCC
// vtable: 0x01A0BF80
class Sniper2_Bullet_Camera : public Sniper2_Actor_Camera {
public:
    enum SNIPER2_BULLETCAM_DBP {
        SNIPER2_BULLETCAM_DBP_BONE = 0,
        SNIPER2_BULLETCAM_DBP_ORGAN = 1,
        SNIPER2_BULLETCAM_DBP_TOTAL = 2,
    };
    enum {
        MAX_PHASES = 8,
    };
    struct VictimHitEffectData {
        /* 0x0000 */ Asura_Vector_3 m_xPosition;
        /* 0x000C */ Asura_Vector_3 m_xNormal;
        union {
            /* 0x0018 */ unsigned int m_uSurface;
            /* 0x0018 */ int m_iBoneID;
        };
        /* 0x001C */ int m_iAttachmentID;
        /* 0x0020 */ bool m_bIsExit;
    };
    static bool IsPathValid(const Sniper2_BulletPathNode *pxPoints, unsigned int uNumPoints);
    Sniper2_Bullet_Camera(unsigned int uOwnerGuid);
private:
    Sniper2_Bullet_Camera(const Sniper2_Actor_Camera &);
public:
    virtual ~Sniper2_Bullet_Camera();
    void Setup(unsigned int uOwnerGuid);
    void Setup(const Sniper2_Actor_Camera &xExistingCam);
    virtual void Update();
    virtual bool GetCameraNearClipOverride(float *pfNearClip) const;
    void Initialise(const Sniper2_BulletPathNode *pxPoints, const unsigned int uNumPoints, const unsigned int uFirerGuid, const unsigned int uShotTicket, const Asura_Blueprint &xBlueprint, const float fScore, const bool bMPSync, const Sniper2_SynchronisedBulletCam_Data *pxSynchronisationData);
    void Shutdown(bool bCompletedSuccessfully);
    void SetupAndInitialiseByMessage(const Sniper2_Actor_Camera &xExistingCam, const Asura_Message &xMessage);
    void ApplyTimeScale(float fTimeScale);
    void RestoreTimeScale();
    void SetOwnerGuid(unsigned int);

























































    // match: 0x014F6D40
    bool IsActive() const { return m_uCurrentPhase < m_uNumPhases; }
    bool RequestNextSpline();
    bool SetupSpline();
    // match: 0x014F90C0
    bool IsSynchronisedSequence() const { return m_bIsSynchronisedSequence; }
    void UpdateCurrentVictim();
    // match: 0x0177EF00
    unsigned int GetCurrentVictimPathIndex() const { return m_uLastEndPoint; }
    // match: 0x0177E660
    void TriggerCurrentVictimHit() { TriggerVictimHit(m_uLastEndPoint); }
    void TriggerVictimHit(unsigned int uPathIndex);
    // match: 0x0177E6C0
    void TriggerCurrentVictimExit() { TriggerVictimExit(m_uLastEndPoint); }
    void TriggerVictimExit(unsigned int uPathIndex);
    void TriggerExternalDamageEffects(unsigned int uMaxEffectIndex);




    // match: 0x0177E720
    void ActivateCurrentVictimAnimation() { ActivateVictimAnimation(m_uLastEndPoint); }
    void ActivateVictimAnimation(unsigned int uPathIndex);
    bool GetVictimExitWoundPosition(unsigned int uPathIndex, Asura_Vector_3 &xPosition) const;
    void Render();
    void Render_Deferred();
    void InitialiseSounds(const Asura_Blueprint &xBlueprint);
    void ShutdownSounds();






    // match: 0x0167E680
    unsigned int GetShotTicket() const { return m_uShotTicket; }
    Sniper2_ClientEntity_Actor *GetFirer() const;

    // match: 0x01776470
    const Asura_Vector_3 &GetBulletPos() const { return m_xCurrentBulletPos; }
    // match: 0x01781050
    const Asura_Vector_3 &GetBulletDirection() const { return m_xDirection; }
    // match: 0x0177C1B0
    const Asura_Matrix_3x3 &GetBulletOriMatrix() const { return m_xBulletOriMatrix; }
    // match: 0x0177FE40
    const Asura_Vector_3 &GetCurrentSplineStartPos() const { return m_xStartPos; }
    // match: 0x0177EF40
    const Asura_Vector_3 &GetCurrentSplineEndPos() const { return m_xEndPos; }
    // match: 0x01781090
    float GetTotalDist() const { return m_fTotalDist; }
    void InitialiseXRay(unsigned int uTarget);
    void ShutdownXRay();
    void PlayBulletTravelEvent(unsigned int uEventHash);
    void PlayCrescendoEvent(unsigned int uEventHash);
    void SetupPFXProjectRenderPlanes(const Asura_Vector_3 &xVictimPosition);
    // match: 0x0176FF30
    unsigned int GetNumDamagedBodyParts() const { return m_uNumDamagedBodyParts; }
    const Asura_Vector_3 &GetDamagedBodyPartCentre(unsigned int uIndex) const;
    // match: 0x0177F230
    unsigned int GetNumCurrentVictimEffects() const { return m_uNumCurrentVictimEffects; }
    const Asura_Vector_3 &GetVictimEffectPosition(unsigned int uIndex) const;
    bool FillDamagedBodyPartOBB(Asura_OBB &xOBB, const Asura_Blueprint &xBP, const Sniper2_ClientEntity_PhysicalObject &xVictim) const;

    // match: 0x01787280
    void ClearBodyPartsToDamage() { m_uNumDamagedBodyParts = 0; }
    void AddBodyPartToDamage(unsigned int uBlueprintID, const Asura_Vector_3 &xPosition);
    void TriggerInternalDamageEffect(unsigned int uPartIndex);
    // match: 0x01779360
    const Asura_Vector_3 &GetVictimPreferredCamDirection() const { return m_xCurrentVictimPreferredDirection; }
    const Asura_Vector_3 &GetDamagedBodyPartPreferredCamDirection(unsigned int uIndex) const;
    void GetOverallPreferredCamDirection(Asura_Vector_3 &xDirection) const;
    // match: 0x0177C080
    bool GetImpactCamIsRightOfLine() const { return m_bImpactCamIsRightOfLine; }
    // match: 0x017816E0
    bool IsBulletVisible() const { return m_pxBulletSkin != NULL; }
    // match: 0x01775300
    unsigned int GetCurrentVictimGuid() { return m_uCurrentVictimGuid; }
    bool IsHandlingMuzzleFlash(unsigned int uFirerGuid) const;
    static bool UpdateCustomPFX(const Asura_PFX_Effect *pxSourceEffect);
    static void GetRotationCameraPosAndOri(float fCirclingTargetElapsedTime, const Asura_Vector_3 &xHitPosition, const Asura_Vector_3 &xStartCirclingPosition, Asura_Vector_3 &xCameraPosition, Asura_Vector_3 &xCameraLookAtVector);
    static void AddConsoleCmdsAndVars();






    // match: 0x014F71C0
    static float GetBulletCamTimeScale() { return s_fBulletCamTimeScale; }
private:
    float GetTimeElapsed() const;
    float GetTimeRemaining() const;
    float GetTimeIncrement() const;
    void UpdatePhase(float &fRemainingTimeslice);
    void HandlePhaseChange();
    void UpdateCompletedPaths();
    void ActivateActorHitEffects(Sniper2_ClientEntity_Actor &xVictim, const unsigned int uPathNode);
    void SetCurrentVictimGuid(const unsigned int uGuid);
    const Asura_Blueprint *SetupBodyPartDamage(const Sniper2_SynchronisedBulletCam_Data *pxSynchronisationData);
    void FindBodyPartsToDamage(const Asura_AVector3 &xRayOrigin, const Asura_AVector3 &xRayDirection);
    void AttachBodyPartContainer(unsigned int uPartIndex, const Asura_Blueprint *pxBP, Asura_Animation *pxAnim, const Asura_Container_InputState &xInputState);
    void FillPaths(const Sniper2_BulletPathNode *pxPoints, const unsigned int uNumPoints);
    bool ShouldIncludePoint(const Sniper2_BulletPathNode &xPoint) const;
    void PlayMainImpactSound();
    void PlayOtherImpactSound(const unsigned int uSoundParamHash);













    // match: 0x0176FF70
    void PlayEntryWoundSound() { PlayOtherImpactSound(0x25457849); }
    // match: 0x017701B0
    void PlayExitWoundSound() { PlayOtherImpactSound(0x43447267); }
    // match: 0x01778ED0
    void PlayBodyPartDestructionSound() { PlayOtherImpactSound(0xA76DD6B0); }
    void StopTravelSounds();
    void ProcessFirstActorHit();
public:
    typedef Sniper2_Actor_Camera PARENT;
private:
    /* 0x041C */ unsigned int m_uFirerGuid;
    /* 0x0420 */ unsigned int m_uCurrentBlueprintHash;
    /* 0x0424 */ unsigned int m_uStartupPhaseBlueprintHash;
    /* 0x0428 */ unsigned int m_uTravelPhaseBlueprintHash;
    /* 0x042C */ unsigned int m_uHitPhaseBlueprintHash;
    /* 0x0430 */ Asura_Vector_3 m_xStartPos;
    /* 0x043C */ Asura_Vector_3 m_xEndPos;
    /* 0x0448 */ Asura_Vector_3 m_xDirection;
    /* 0x0454 */ Asura_Vector_3 m_xCurrentBulletPos;
    /* 0x0460 */ Asura_Matrix_3x3 m_xBulletOriMatrix;
    /* 0x0484 */ Asura_Vector_3 m_xCurrentVictimPreferredDirection;
    /* 0x0490 */ bool m_bImpactCamIsRightOfLine;
    /* 0x0494 */ float m_fTotalDist;
    /* 0x0498 */ float m_fSpinAngle;
    /* 0x049C */ float m_fTumbleAngle;
    /* 0x04A0 */ Sniper2_BulletCam_Phase *m_apxPhases[8];
    /* 0x04C0 */ unsigned int m_uNumPhases;
    /* 0x04C4 */ unsigned int m_uCurrentPhase;
    /* 0x04C8 */ unsigned int m_uFSFXTemplateHashID;
    /* 0x04CC */ float m_fFSFXIntensity;
    /* 0x04D0 */ float m_fFSFXFadeOutTime;
    /* 0x04D4 */ float m_fFSFXFadeTime;
    /* 0x04D8 */ unsigned int m_uBulletSkinHash;
    /* 0x04DC */ unsigned int m_uBulletSkinActorImpactHash;
    /* 0x04E0 */ unsigned int m_uBulletSkinPFXAttachmentHash;
    /* 0x04E4 */ unsigned int m_uBulletSkinActorImpactPFXAttachmentHash;
    /* 0x04E8 */ Asura_Animation *m_pxBulletSkin;
    /* 0x04EC */ unsigned int m_uTrailPFXID;
    /* 0x04F0 */ unsigned int m_uMuzzleFlashOverridePFXEffect;
    /* 0x04F4 */ Sniper2_BulletPathNode m_axPaths[20];
    /* 0x07C4 */ unsigned int m_uNumPaths;
    /* 0x07C8 */ unsigned int m_uCurrentSpline;
    /* 0x07CC */ unsigned int m_uRicochetCount;
    /* 0x07D0 */ unsigned int m_uLastEndPoint;
    /* 0x07D4 */ unsigned int m_uShotTicket;
    /* 0x07D8 */ unsigned int m_uLastCompletedPath;
    /* 0x07DC */ bool m_bFirstImpactPassed;
    /* 0x07DD */ bool m_bFirstActorHitPassed;
    /* 0x07E0 */ Asura_Spline<Asura_Vector_3> *m_pxBulletPathSpline;
    /* 0x07E4 */ int m_iInFlightSoundHandle;
    /* 0x07E8 */ int m_iCrescendoSoundHandle;
    /* 0x07EC */ int m_iImpactSoundHandle;
    /* 0x07F0 */ int m_iOutroSoundHandle;
    /* 0x07F4 */ float m_fOutroSoundTriggerTime;
    /* 0x07F8 */ unsigned int m_uOutroSoundEvent;
    /* 0x07FC */ bool m_bPresetQueued;
    /* 0x0800 */ unsigned int m_auBPDBlueprints[10];
    /* 0x0828 */ Asura_Vector_3 m_axBPDPositions[10];
    /* 0x08A0 */ Asura_Vector_3 m_axBPDPreferredDirections[10];
    /* 0x0918 */ Asura_AnimationAttachment_ClientContainerInstance *m_apxBPDContainerAttachments[10];
    /* 0x0940 */ unsigned int m_uNumDamagedBodyParts;
    /* 0x0944 */ bool m_bMajorBodyPartHit;
    /* 0x0945 */ bool m_bHasAttachImmediatePart;
    /* 0x0946 */ bool m_bBodyPartRewardsPermitted;
    /* 0x0948 */ unsigned int m_uXRayTarget;
    /* 0x094C */ unsigned int m_uCurrentVictimGuid;
public:
private:
    /* 0x0950 */ Sniper2_Bullet_Camera::VictimHitEffectData m_axCurrentVictimEffects[8];
    /* 0x0A70 */ unsigned int m_uCurrentVictimImpactCollisionType;
    /* 0x0A74 */ unsigned int m_uCurrentVictimExitCollisionType;
    /* 0x0A78 */ unsigned int m_uNumCurrentVictimEffects;
    /* 0x0A7C */ unsigned int m_uNextExpectedVictimEffect;
    /* 0x0A80 */ bool m_bIsSynchronisedSequence;
    static Asura_Plane s_xVictimPlane;
    static Asura_Plane s_xCameraPlane;
    static float s_fBulletCamTimeScale;
};

// guess: Sniper2_Blueprint_ParameterEnumerator_PhaseSelector: out-of-line functions in Sniper2_Bullet_Camera.cpp (6)
// vtable: 0x01A0C2C4
class Sniper2_Blueprint_ParameterEnumerator_PhaseSelector : public Asura_Blueprint_ParameterEnumerator_ByHash {
public:
    enum {
        MAX_VALID_PHASES = 30,
    };
    struct PhaseData {
        /* 0x0000 */ unsigned int m_uIndex;
        /* 0x0004 */ unsigned int m_uBlueprintHash;
        /* 0x0008 */ float m_fWeight;
    };
    Sniper2_Blueprint_ParameterEnumerator_PhaseSelector(unsigned int uSequenceBlueprintHash, float fScore, bool bAllowXRayPhases);
    virtual void BeginEnumeration();
    virtual bool Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue);
    virtual void EndEnumeration(const bool bSuccess);
    unsigned int SelectPhase() const;
    unsigned int GetSelectedPhaseIndex();
    void SetSequenceBlueprintHash(unsigned int);
private:
    /* 0x0004 */ unsigned int m_uBlueprintHash;
    /* 0x0008 */ float m_fScore;
    /* 0x000C */ bool m_bAllowXRayPhases;
    /* 0x0010 */ float m_fTotalWeight;
public:
private:
    /* 0x0014 */ Sniper2_Blueprint_ParameterEnumerator_PhaseSelector::PhaseData m_axPhaseData[30];
    /* 0x017C */ unsigned int m_uNumValidPhases;
    /* 0x0180 */ const Asura_Blueprint *m_pxBlueprint;
    /* 0x0184 */ mutable unsigned int m_uSelectedPhase;
};

// guess: Sniper2_Msg_SynchronisedBulletCam: out-of-line functions in Sniper2_Bullet_Camera.cpp (7)
// pdbx: 0x23782, 32 bytes
class Sniper2_Msg_SynchronisedBulletCam {
public:
    static void Send(const Sniper2_SynchronisedBulletCam_Data &xData, const unsigned int uFromGuid);
    static void Receive(Sniper2_SynchronisedBulletCam_Data &xData, const void *pData);
private:
    Sniper2_Msg_SynchronisedBulletCam(const void *pData);
    bool Pack(const Sniper2_SynchronisedBulletCam_Data &xData);
    void Unpack(Sniper2_SynchronisedBulletCam_Data &xData);
    unsigned int GetPackedDataSize() const;
    const void *GetPackedData() const;
    /* 0x0000 */ Asura_BitPacker m_xBitPacker;
    /* 0x0014 */ Asura_BitUnpacker m_xBitUnpacker;
};
