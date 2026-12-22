#pragma once

#include "Core/Asura_ClassFactory.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"


class Asura_Blueprint;
class Asura_Matrix_3x3;
class Asura_Vector_3;
class Sniper2_Bullet_Camera;
class Sniper2_ClientEntity_PhysicalObject;

// vtable: 0x01A0CDF0
class Sniper2_BulletCam_Phase {
public:
    typedef Asura_AbstractClassFactory<Sniper2_BulletCam_Phase> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00











    // match: 0x0177BA70
    virtual Sniper2_BulletCam_Phase *Duplicate() const { Sniper2_BulletCam_Phase *pxNewClass; if (Sniper2_BulletCam_Phase::GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04
    // match: 0x01773C60
    static Asura_AbstractClassFactory<Sniper2_BulletCam_Phase> &GetClassFactory() { static Asura_AbstractClassFactory<Sniper2_BulletCam_Phase> xClassFactory; return xClassFactory; }
    // match: 0x0177BE20
    virtual ~Sniper2_BulletCam_Phase() { } // vtable +0x08
    virtual void InitialiseFromBlueprints(const Asura_Blueprint *, const Asura_Blueprint *, const Asura_Blueprint *) = 0; // vtable +0x0C




    // match: 0x0177BB30
    virtual void InitialiseFromSequence(const Sniper2_BulletCam_Phase *pxPredecessor, const Sniper2_BulletCam_Phase *pxSuccessor)
    {
    }
    virtual void BeginPhase(); // vtable +0x14
    virtual void EndPhase(); // vtable +0x18
    virtual bool Update(float &fRemainingTimeslice); // vtable +0x1C


    // match: 0x0177BB70
    virtual void Render() { } // vtable +0x20
    // match: 0x0177BBB0
    virtual void OnSplineChange() { } // vtable +0x24
    virtual void UpdatePositions(Asura_Vector_3 &, Asura_Vector_3 &, Asura_Matrix_3x3 &) = 0; // vtable +0x28
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync); // vtable +0x2C








    // match: 0x0177BBF0
    virtual void ApplyMirroring() { } // vtable +0x30
    virtual bool GetStartsRightOfLine() const; // vtable +0x34
    virtual bool GetEndsRightOfLine() const; // vtable +0x38


    // match: 0x0177BC30
    virtual bool GetHandlesBodyPartDamage() const { return false; } // vtable +0x3C
    virtual void GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const; // vtable +0x40
    virtual void GetInnerXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const; // vtable +0x44
    // match: 0x0177BC70
    virtual bool GetXRayOriginLocked() const { return false; } // vtable +0x48
    // match: 0x0177BCB0
    virtual float GetGameTimeScale() const { return m_fGameTimeScale; } // vtable +0x4C
    // match: 0x0177BCF0
    virtual float GetBulletSpinRate() const { return m_fBulletSpinRate; } // vtable +0x50
    virtual float GetFieldOfView() const; // vtable +0x54
    // match: 0x0177BD30
    virtual float GetInitialBulletOffset() const { return 0.0f; } // vtable +0x58
    // match: 0x0177BD70
    virtual float GetFinalBulletOffset() const { return 0.0f; } // vtable +0x5C
    // match: 0x01776EB0
    float GetDuration() const { return m_fDuration; }
    // match: 0x01776EF0
    float GetTimeElapsed() const { return m_fElapsedTime; }
    // match: 0x01777040
    float GetTimeRemaining() const { return m_fDuration - m_fElapsedTime; }
    static bool CreatePhaseFromBlueprint(const Asura_Blueprint *pxBlueprint, Sniper2_BulletCam_Phase *&pxNewPhase);
protected:
    Sniper2_BulletCam_Phase();
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint); // vtable +0x60
    bool ValidateCameraPath(const Asura_Vector_3 &xInitialCamPos, const Asura_Vector_3 &xFinalCamPos, const Asura_Vector_3 &xLookAtTarget, const Sniper2_ClientEntity_PhysicalObject &xIgnoreEntity, Asura_Vector_3 &xAdjustedInitialPos, Asura_Vector_3 &xAdjustedFinalPos) const;
    /* 0x0004 */ Sniper2_Bullet_Camera &m_xOwner;
    /* 0x0008 */ float m_fDuration;
    /* 0x000C */ float m_fElapsedTime;
    /* 0x0010 */ float m_fGameTimeScale;
    /* 0x0014 */ float m_fBulletSpinRate;
    /* 0x0018 */ float m_fInitialFOV;
    /* 0x001C */ float m_fFinalFOV;
    /* 0x0020 */ float m_fInitialCameraOffset;
    /* 0x0024 */ float m_fFinalCameraOffset;
    /* 0x0028 */ float m_fMinCameraMovementProportion;
};

// vtable: 0x01A0CF50
class Sniper2_BulletCam_StartPhase : public Sniper2_BulletCam_Phase {
public:




















    // match: 0x0177DAA0
    virtual void InitialiseFromBlueprints(const Asura_Blueprint *pxStartBlueprint, const Asura_Blueprint *pxTravelBlueprint, const Asura_Blueprint *pxHitBlueprint)
    {
        InitialiseFromMainBlueprint(pxStartBlueprint);
    }
    virtual void InitialiseFromSequence(const Sniper2_BulletCam_Phase *pxPredecessor, const Sniper2_BulletCam_Phase *pxSuccessor);
    virtual void EndPhase();
    virtual bool Update(float &fRemainingTimeslice);



    // match: 0x0177DB10
    virtual float GetInitialBulletOffset() const { return m_fBulletInitialShotOffset; }
    // match: 0x0177DB50
    virtual float GetFinalBulletOffset() const { return m_fBulletFinalShotOffset; }
protected:
    Sniper2_BulletCam_StartPhase();
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    /* 0x002C */ float m_fFirerAnimTimeScale;
    /* 0x0030 */ float m_fBulletInitialShotOffset;
    /* 0x0034 */ float m_fBulletFinalShotOffset;
public:
    typedef Sniper2_BulletCam_Phase PARENT;
};

// vtable: 0x01A0CFC8
class Sniper2_BulletCam_TravelPhase : public Sniper2_BulletCam_Phase {
public:
    virtual void InitialiseFromBlueprints(const Asura_Blueprint *pxStartBlueprint, const Asura_Blueprint *pxTravelBlueprint, const Asura_Blueprint *pxHitBlueprint);
    virtual void InitialiseFromSequence(const Sniper2_BulletCam_Phase *pxPredecessor, const Sniper2_BulletCam_Phase *pxSuccessor);
    virtual void BeginPhase();
    virtual bool Update(float &fRemainingTimeslice);










    // match: 0x0177E090
    virtual float GetGameTimeScale() const { return (m_bHandlingFinalImpact && m_bHandledImpact) ? m_fPostHitGameTimeScale : m_fGameTimeScale;
    }
    // match: 0x0177E120
    virtual float GetInitialBulletOffset() const { return m_fBulletFirstSplineInitialOffset; }
    // match: 0x0177E160
    virtual float GetFinalBulletOffset() const { return m_fBulletImpactFinalOffset; }
protected:
    Sniper2_BulletCam_TravelPhase();
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    /* 0x002C */ float m_fImpactTime;
    /* 0x0030 */ float m_fPostHitGameTimeScale;
    /* 0x0034 */ float m_fBulletFirstSplineInitialOffset;
    /* 0x0038 */ float m_fBulletImpactFinalOffset;
    /* 0x003C */ unsigned int m_uInFlightSoundEventHash;
    /* 0x0040 */ float m_fInFlightSoundDelay;
    /* 0x0044 */ bool m_bHandledImpact;
    /* 0x0045 */ bool m_bHandlingInitialShot;
    /* 0x0046 */ bool m_bHandlingFinalImpact;
public:
    typedef Sniper2_BulletCam_Phase PARENT;
};

// vtable: 0x01A0D040
class Sniper2_BulletCam_HitPhase : public Sniper2_BulletCam_Phase {
public:










    // match: 0x0177EA90
    virtual void InitialiseFromBlueprints(const Asura_Blueprint *pxStartBlueprint, const Asura_Blueprint *pxTravelBlueprint, const Asura_Blueprint *pxHitBlueprint)
    {
        InitialiseFromMainBlueprint(pxHitBlueprint);
    }
    virtual void InitialiseFromSequence(const Sniper2_BulletCam_Phase *pxPredecessor, const Sniper2_BulletCam_Phase *pxSuccessor);
    virtual void BeginPhase();
    virtual void EndPhase();
    virtual bool Update(float &fRemainingTimeslice);



    // match: 0x0177EB00
    virtual bool GetHandlesBodyPartDamage() const { return m_bUseXRay; }
    // match: 0x0177EB40
    virtual float GetInitialBulletOffset() const { return m_fBulletInitialImpactOffset; }
    // match: 0x0177EB80
    virtual float GetFinalBulletOffset() const { return m_fBulletFinalImpactOffset; }
    // match: 0x0177EBC0
    virtual float GetGameTimeScale() const { return (m_bHandlingFinalImpact && m_bHandledImpact) ? m_fPostHitGameTimeScale : m_fGameTimeScale;
    }
protected:
    Sniper2_BulletCam_HitPhase();
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    void GenerateBulletPathThroughDamage();
    /* 0x002C */ float m_fImpactTime;
    /* 0x0030 */ float m_fExitTime;
    /* 0x0034 */ float m_fPostHitGameTimeScale;
    /* 0x0038 */ float m_fBulletInitialImpactOffset;
    /* 0x003C */ float m_fBulletFinalImpactOffset;
    /* 0x0040 */ float m_fHitEffectImpactOffset;
    /* 0x0044 */ bool m_bUseXRay;
    /* 0x0048 */ unsigned int m_uCrescendoSoundEventHash;
    /* 0x004C */ Asura_Vector_3 m_xDamagePathStart;
    /* 0x0058 */ Asura_Vector_3 m_xDamagePathEnd;
    /* 0x0064 */ float m_fExitPositionImpactOffset;
    /* 0x0068 */ float m_afBodyPartDamageTimes[10];
    /* 0x0090 */ unsigned int m_uLastDamagedBodyPart;
    /* 0x0094 */ float m_afExternalDamageTimes[8];
    /* 0x00B4 */ unsigned int m_uLastExternalDamage;
    /* 0x00B8 */ unsigned int m_uVictimPathIndex;
    /* 0x00BC */ bool m_bHandledImpact;
    /* 0x00BD */ bool m_bHandlingFinalImpact;
public:
    typedef Sniper2_BulletCam_Phase PARENT;
};

// vtable: 0x01A0D190
class Sniper2_BulletCam_StartPhase_ViewFirer : public Sniper2_BulletCam_StartPhase {
public:
















    // match: 0x0177FB80
    static unsigned int GetStaticClassHash() { return 0x087F2022; }
    // match: 0x0177FB30
    virtual unsigned int GetClassHash() const { return Sniper2_BulletCam_StartPhase_ViewFirer::GetStaticClassHash(); }
    Sniper2_BulletCam_StartPhase_ViewFirer();
    virtual void BeginPhase();
    virtual void UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri);
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync);
    virtual void ApplyMirroring();
    virtual bool GetStartsRightOfLine() const;
    virtual bool GetEndsRightOfLine() const;
protected:
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    /* 0x0038 */ unsigned int m_uCameraTargetMarker;
    /* 0x003C */ unsigned int m_uCameraPositionMarker;
    /* 0x0040 */ float m_fCameraAngleFromFirer;
    /* 0x0044 */ bool m_bUsePositionMarkerOrientation;
    /* 0x0048 */ Asura_Vector_3 m_xTarget;
    /* 0x0054 */ Asura_Vector_3 m_xBasePosition;
    /* 0x0060 */ Asura_Vector_3 m_xBaseDirection;
public:
    typedef Sniper2_BulletCam_StartPhase PARENT;
};

// vtable: 0x01A0D238
class Sniper2_BulletCam_TravelPhase_Chase : public Sniper2_BulletCam_TravelPhase {
public:
    enum {
        MAX_SIDE_SWITCHES = 3,
        MAX_STRAIGHTENED_SECTIONS = 5,
    };










    // match: 0x01780E10
    static unsigned int GetStaticClassHash() { return 0x455DCAA3; }
    // match: 0x01780DC0
    virtual unsigned int GetClassHash() const { return Sniper2_BulletCam_TravelPhase_Chase::GetStaticClassHash(); }
    Sniper2_BulletCam_TravelPhase_Chase();
    virtual void BeginPhase();
    virtual void UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri);
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync);
    virtual void ApplyMirroring();
    virtual bool GetStartsRightOfLine() const;
    virtual bool GetEndsRightOfLine() const;
protected:
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    /* 0x0048 */ float m_fCameraInitialAngleFromBullet;
    /* 0x004C */ float m_fCameraFinalAngleFromBullet;
    /* 0x0050 */ float m_fCameraSwitchAngleFromBulletMagnitude;
    /* 0x0054 */ int m_iNumSideSwitches;
    /* 0x0058 */ float m_fMinChasingProportion;
    /* 0x005C */ unsigned int m_uWhooshSoundEvent;
    /* 0x0060 */ float m_fWhooshRange;
    /* 0x0064 */ float m_fMinBulletSpeed;
    /* 0x0068 */ float m_fMaxBulletSpeed;
    /* 0x006C */ bool m_bFollowBulletAfterImpact;
    /* 0x006D */ bool m_bIgnoreCameraCollisions;
public:
protected:
    /* 0x006E */ bool m_abStraightenSection[5];
    /* 0x0074 */ float m_fStartDistance;
    /* 0x0078 */ float m_fStopDistance;
    /* 0x007C */ Asura_Vector_3 m_xStoppedCameraPos;
    /* 0x0088 */ Asura_Vector_3 m_xImpactPos;
    /* 0x0094 */ Asura_Vector_3 m_xLastCamPos;
    /* 0x00A0 */ int m_iFirstHandleToIgnore;
    /* 0x00A4 */ int m_iSecondHandleToIgnore;
    /* 0x00A8 */ bool m_bObjectInWhooshRange;
private:
    void CreateTrackingCameraPath(const Asura_Vector_3 &xStartPos, const Asura_Vector_3 &xDirection, float fDistance);
    void AddInterpolatorsForSection(float fBaseInitialAngle, float fBaseFinalAngle, float fStartDist, float fSectionLength, int iSectionIndex);
public:
    typedef Sniper2_BulletCam_TravelPhase PARENT;
};

// vtable: 0x01A0D388
class Sniper2_BulletCam_TravelPhase_ViewBoth : public Sniper2_BulletCam_TravelPhase {
public:





















    // match: 0x01783770
    static unsigned int GetStaticClassHash() { return 0xEBC70853; }
    // match: 0x01783720
    virtual unsigned int GetClassHash() const { return Sniper2_BulletCam_TravelPhase_ViewBoth::GetStaticClassHash(); }
    Sniper2_BulletCam_TravelPhase_ViewBoth();
    virtual void BeginPhase();
    virtual void UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri);
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync);
    virtual void ApplyMirroring();
    virtual bool GetStartsRightOfLine() const;
    virtual bool GetEndsRightOfLine() const;
    virtual float GetFieldOfView() const;
protected:
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    /* 0x0048 */ unsigned int m_uFirerCameraTargetMarker;
    /* 0x004C */ unsigned int m_uVictimCameraTargetMarker;
    /* 0x0050 */ float m_fVictimTargetProportionInitial;
    /* 0x0054 */ float m_fVictimTargetProportionFinal;
    /* 0x0058 */ unsigned int m_uVictimCameraPositionMarker;
    /* 0x005C */ float m_fInitialCameraSideOffset;
    /* 0x0060 */ float m_fFinalCameraSideOffset;
    /* 0x0064 */ float m_fOffsetForInitialFOV;
    /* 0x0068 */ float m_fNearInitialFOV;
    /* 0x006C */ float m_fNearOffsetForInitialFOV;
    /* 0x0070 */ Asura_Vector_3 m_xFirerTarget;
    /* 0x007C */ Asura_Vector_3 m_xVictimTarget;
    /* 0x0088 */ Asura_Vector_3 m_xCameraBase;
    /* 0x0094 */ float m_fActualInitialFOV;
public:
    typedef Sniper2_BulletCam_TravelPhase PARENT;
};

// vtable: 0x01A0D400
class Sniper2_BulletCam_HitPhase_CircleImpact : public Sniper2_BulletCam_HitPhase {
public:

















    // match: 0x01784D70
    static unsigned int GetStaticClassHash() { return 0x7950B47C; }
    // match: 0x01784D20
    virtual unsigned int GetClassHash() const { return Sniper2_BulletCam_HitPhase_CircleImpact::GetStaticClassHash(); }
    Sniper2_BulletCam_HitPhase_CircleImpact();
    virtual void BeginPhase();
    virtual bool Update(float &fRemainingTimeslice);
    virtual void UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri);
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync);
    virtual void GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const;
    virtual void GetInnerXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const;
    virtual bool GetXRayOriginLocked() const;
    virtual float GetGameTimeScale() const;
    virtual float GetBulletSpinRate() const;
    virtual float GetFieldOfView() const;
protected:
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    /* 0x00C0 */ float m_fCirclingRate;
    /* 0x00C4 */ float m_fSearchAngleRange;
    /* 0x00C8 */ float m_fMinAngleRange;
    /* 0x00CC */ float m_fCloseUpStartTime;
    /* 0x00D0 */ float m_fCloseUpEndTime;
    /* 0x00D4 */ float m_fCloseUpPostHitGameTimeScale;
    /* 0x00D8 */ float m_fCloseUpBulletInitialImpactOffset;
    /* 0x00DC */ float m_fCloseUpBulletFinalImpactOffset;
    /* 0x00E0 */ float m_fCloseUpBulletSpinRate;
    /* 0x00E4 */ float m_fCloseUpInitialFOV;
    /* 0x00E8 */ float m_fCloseUpFinalFOV;
    /* 0x00EC */ float m_fCloseUpInitialCameraOffset;
    /* 0x00F0 */ float m_fCloseUpFinalCameraOffset;
    /* 0x00F4 */ float m_fCloseUpCirclingRate;
    /* 0x00F8 */ float m_fCameraTargetLockTime;
    /* 0x00FC */ float m_fWideFOVAtCloseUpStart;
    /* 0x0100 */ float m_fWideCameraOffsetAtCloseUpStart;
    /* 0x0104 */ float m_fCurrentAngle;
    /* 0x0108 */ Asura_Vector_3 m_xInitialHitOffsetDirection;
    /* 0x0114 */ Asura_Vector_3 m_xInitialImpactPosition;
    /* 0x0120 */ bool m_bClockwiseRotation;
public:
    typedef Sniper2_BulletCam_HitPhase PARENT;
};

// vtable: 0x01A0D6C0
class Sniper2_BulletCam_HitPhase_ExplosiveXRay : public Sniper2_BulletCam_HitPhase {
public:

















    // match: 0x01787090
    static unsigned int GetStaticClassHash() { return 0xE7E93471; }
    // match: 0x01787040
    virtual unsigned int GetClassHash() const { return Sniper2_BulletCam_HitPhase_ExplosiveXRay::GetStaticClassHash(); }
    Sniper2_BulletCam_HitPhase_ExplosiveXRay();
    virtual void BeginPhase();
    virtual void EndPhase();
    virtual bool Update(float &fRemainingTimeslice);
    virtual void UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri);
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync);
    virtual void GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const;
    virtual float GetFieldOfView() const;
protected:
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    void SetupBodyPartDamage();
    /* 0x00C0 */ float m_fMaxXRayRadius;
    /* 0x00C4 */ unsigned int m_uMinDamagedBodyParts;
    /* 0x00C8 */ unsigned int m_uMaxDamagedBodyParts;
    /* 0x00CC */ float m_fMaxDamageRadius;
    /* 0x00D0 */ float m_fDamageRadiusLag;
    /* 0x00D4 */ float m_fImpactCameraOffset;
    /* 0x00D8 */ float m_fImpactFieldOfView;
    /* 0x00DC */ unsigned int m_uContainerAttachment;
    /* 0x00E0 */ unsigned int m_uAttachmentMarker;
    /* 0x00E4 */ Asura_Vector_3 m_xHitOffsetDirection;
    /* 0x00F0 */ Asura_Vector_3 m_xImpactPosition;
public:
    typedef Sniper2_BulletCam_HitPhase PARENT;
};

// vtable: 0x01A0D858
class Sniper2_BulletCam_HitPhase_MultipleKill : public Sniper2_BulletCam_HitPhase {
public:


















    // match: 0x01788CE0
    static unsigned int GetStaticClassHash() { return 0xF2B8EFD4; }
    // match: 0x01788C90
    virtual unsigned int GetClassHash() const { return Sniper2_BulletCam_HitPhase_MultipleKill::GetStaticClassHash(); }
    Sniper2_BulletCam_HitPhase_MultipleKill();
    virtual void BeginPhase();
    virtual bool Update(float &fRemainingTimeslice);
    virtual void OnSplineChange();
    virtual void UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri);
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync);
    virtual void GetXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const;
    virtual void GetInnerXRayPosition(Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, float &fRadius) const;
    virtual bool GetXRayOriginLocked() const;
    virtual float GetGameTimeScale() const;
    virtual float GetFieldOfView() const;
protected:
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    enum {
        MAX_VICTIMS = 4,
    };
    struct SingleVictimDefinition {
        /* 0x0000 */ float m_fInitialAngleFromShot;
        /* 0x0004 */ float m_fFinalAngleFromShot;
        /* 0x0008 */ float m_fInitialOffset;
        /* 0x000C */ float m_fFinalOffset;
        /* 0x0010 */ float m_fInitialFOV;
        /* 0x0014 */ float m_fFinalFOV;
        /* 0x0018 */ bool m_bLookAtBullet;
        /* 0x0019 */ bool m_bTrackBulletMovement;
        /* 0x001C */ float m_fPreHitTimeScale;
        /* 0x0020 */ float m_fInternalTimeScale;
        /* 0x0024 */ float m_fPostExitTimeScale;
        /* 0x0028 */ float m_fDuration;
        /* 0x002C */ float m_fImpactTime;
        /* 0x0030 */ float m_fExitTime;
        /* 0x0034 */ bool m_bInheritPreviousCamera;
        /* 0x0035 */ bool m_bInheritPreviousTimeScale;
        /* 0x0036 */ bool m_bInheritPreviousDuration;
    };
    /* 0x00C0 */ Sniper2_BulletCam_HitPhase_MultipleKill::SingleVictimDefinition m_axVictimDefinitions[4];
    /* 0x01A0 */ unsigned int m_uNumVictims;
    struct SingleVictimState {
        /* 0x0000 */ Asura_Vector_3 m_xInitialCameraBasePos;
        /* 0x000C */ float m_fStartTime;
        /* 0x0010 */ float m_fBulletInitialImpactOffset;
        /* 0x0014 */ float m_fBulletFinalImpactOffset;
    };
    /* 0x01A4 */ Sniper2_BulletCam_HitPhase_MultipleKill::SingleVictimState m_axVictimStates[4];
    /* 0x0204 */ unsigned int m_uCurrentVictim;
    /* 0x0208 */ Asura_Vector_3 m_xBulletDirection;
    /* 0x0214 */ float m_fXRayFade;
    /* 0x0218 */ Asura_Vector_3 m_xFirstExitPosition;
public:
    typedef Sniper2_BulletCam_HitPhase PARENT;
};

// vtable: 0x01A0D8D8
class Sniper2_BulletCam_HitPhase_Cutscene : public Sniper2_BulletCam_HitPhase {
public:





















    // match: 0x0178C950
    static unsigned int GetStaticClassHash() { return 0x43DB4F0B; }
    // match: 0x0178C900
    virtual unsigned int GetClassHash() const { return Sniper2_BulletCam_HitPhase_Cutscene::GetStaticClassHash(); }
    Sniper2_BulletCam_HitPhase_Cutscene();
    virtual void BeginPhase();
    virtual bool Update(float &fRemainingTimeslice);
    virtual void UpdatePositions(Asura_Vector_3 &xBulletPos, Asura_Vector_3 &xCameraPos, Asura_Matrix_3x3 &xCameraOri);
    virtual bool Validate(const Sniper2_BulletPathNode *pxNodes, unsigned int uFirstRelevantNode, unsigned int uLastRelevantNode, bool bMPSync);
protected:
    virtual void InitialiseFromMainBlueprint(const Asura_Blueprint *pxMainBlueprint);
    /* 0x00C0 */ unsigned int m_uCutsceneHash;
    /* 0x00C4 */ unsigned int m_uCutsceneController;
public:
    typedef Sniper2_BulletCam_HitPhase PARENT;
};

// guess: ExplodablePartsSearchData: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x106DF, 20 bytes
struct ExplodablePartsSearchData {
    /* 0x0000 */ unsigned int m_uBlueprintID;
    /* 0x0004 */ Asura_Vector_3 m_xPosition;
    /* 0x0010 */ float m_fDistanceFromSource;
};

// guess: Sniper2_SynchronisedBulletCam_Data: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0xB206, 964 bytes
class Sniper2_SynchronisedBulletCam_Data {
public:
    /* 0x0000 */ unsigned int m_uFirerGuid;
    /* 0x0004 */ unsigned int m_uNumPaths;
    /* 0x0008 */ Sniper2_BulletPathNode m_axPaths[20];
    /* 0x02D8 */ float m_fScore;
    /* 0x02DC */ unsigned int m_uVictimBCBlueprintHash;
    /* 0x02E0 */ unsigned int m_uSequenceBlueprintIndex;
    /* 0x02E4 */ unsigned int m_uStartupPhaseBlueprintIndex;
    /* 0x02E8 */ unsigned int m_uTravelPhaseBlueprintIndex;
    /* 0x02EC */ unsigned int m_uHitPhaseBlueprintIndex;
    /* 0x02F0 */ bool m_bDropFirstPhase;
    /* 0x02F4 */ unsigned int m_uNumDamagedBodyParts;
    /* 0x02F8 */ unsigned int m_auBPDBlueprints[10];
    /* 0x0320 */ unsigned int m_uNumStoredAnimStatuses;
    /* 0x0324 */ Sniper2_Vertebrate_AnimationStatus m_axActorKillAnimationStatuses[4];
};
