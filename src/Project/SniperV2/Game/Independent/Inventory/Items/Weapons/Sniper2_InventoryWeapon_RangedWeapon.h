#pragma once

#include "Collections/Asura_Collection_LinkedList.h"
#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
static float dbg_fOverLoadTimeout = 3.0f;
class Asura_Animation;
class Asura_BitPacker;
class Asura_BitUnpacker;
class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_ConstIterator_List;
template <typename T> class Asura_Graph;
class Asura_LOS_OutputData;
template <typename T> class Asura_LinkList;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_PhysicalObject_AttachmentManager;
class Asura_Vector_2;
class Asura_Vector_3;
class Sniper2_AmmoType;
class Sniper2_BulletPathNode_DetailedEntityHit;
class Sniper2_ClientEntity_Actor;
struct Sniper2_DetailedLOS_BoneSurfaceIntersection;
class Sniper2_DetailedLOS_Result;
class Sniper2_Inventory_Group;

// guess: Sniper2_BulletPathNode_DetailedEntityHit: out-of-line functions in Sniper2_InventoryWeapon_RangedWeapon.cpp (9)
// pdbx: 0xB081, 68 bytes
class Sniper2_BulletPathNode_DetailedEntityHit {
public:
    Sniper2_BulletPathNode_DetailedEntityHit();
    Sniper2_BulletPathNode_DetailedEntityHit(const Sniper2_BulletPathNode_DetailedEntityHit &xCopyFrom);
    ~Sniper2_BulletPathNode_DetailedEntityHit();
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *GetFirstBoneImpact() const;
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *GetLastBoneExit() const;
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > BeginBoneIntersectionIteration() const;
    void CopyBoneIntersections(const Sniper2_DetailedLOS_Result *pxLOSResult);
    void PackBoneIntersections(Asura_BitPacker &xBitPacker);
    void UnpackBoneIntersections(Asura_BitUnpacker &xBitUnpacker);
    /* 0x0000 */ Asura_Vector_3 m_xPredictedEntityPos;
    /* 0x000C */ unsigned int m_uImpactSurface;
    /* 0x0010 */ unsigned int m_uExitSurface;
    /* 0x0014 */ unsigned int m_uImpactCollisionType;
    /* 0x0018 */ unsigned int m_uExitCollisionType;
    /* 0x001C */ int m_iImpactAttachID;
    /* 0x0020 */ int m_iExitAttachID;
private:
    /* 0x0024 */ Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *> m_xBoneIntersections;
};



























































// pdbx: 0xB069, 36 bytes
class Sniper2_BulletPathNode {
public:
    enum TYPE {
        MIDAIR = 0,
        START = 1,
        HITENV = 2,
        EXITENV = 3,
        RICOCHET = 4,
        HITENT = 5,
        EXITENT = 6,
    };
    /* 0x0000 */ Asura_Vector_3 m_xPos;
    /* 0x000C */ Asura_Vector_3 m_xNormal;
    union {
        /* 0x0018 */ unsigned int m_uFlags;
        struct {
            /* 0x0018:0 */ unsigned int m_eType : 3;
            /* 0x0018:3 */ unsigned int m_uHitBoneID : 7;
            /* 0x0018:10 */ unsigned int m_bBCFatalHit : 1;
            /* 0x0018:11 */ unsigned int m_bActorKill : 1;
        };
    };
    union {
        /* 0x001C */ unsigned int m_uMetaData;
        /* 0x001C */ unsigned int m_uEntity;
        /* 0x001C */ unsigned int m_uEnvMaterialHash;
    };
    /* 0x0020 */ Sniper2_BulletPathNode_DetailedEntityHit *m_pxDetailedEntityHit;
    // match: 0x016D4260
    Sniper2_BulletPathNode() : m_xPos(Asura_Maths::ZeroVector3), m_xNormal(Asura_Maths::ZeroVector3), m_uFlags(0), m_uMetaData(0), m_pxDetailedEntityHit(NULL) {}
    // match: 0x016D4300
    ~Sniper2_BulletPathNode()
    {
        delete m_pxDetailedEntityHit;
    }
    // match: 0x01770FE0
    Sniper2_BulletPathNode &operator=(const Sniper2_BulletPathNode &xRHS) {
        m_xPos = xRHS.m_xPos;
        m_xNormal = xRHS.m_xNormal;
        m_uFlags = xRHS.m_uFlags;
        m_uMetaData = xRHS.m_uMetaData;

        delete m_pxDetailedEntityHit;
        if (xRHS.m_pxDetailedEntityHit != NULL)
        {
            m_pxDetailedEntityHit = new Sniper2_BulletPathNode_DetailedEntityHit(*xRHS.m_pxDetailedEntityHit);

        }
        else {
            m_pxDetailedEntityHit = NULL;
        }

        return *this;
    }
};
// vtable: 0x01A033E0
class Sniper2_InventoryWeapon_RangedWeapon : public Sniper2_InventoryItem_Weapon {
public:
    enum RangedWeaponTransitionType {
        TT_SHOOT = 4,
        NUM_RANGED_WEAPON_TRANSITION_TYPES = 5,
    };
    enum RangedWeaponUsageType {
        UT_FULL_AUTO_PRIMARY = 2,
        UT_N_BULLET_BURST_PRIMARY = 3,
        NUM_RANGED_WEAPON_USAGE_TYPES = 4,
    };
    Sniper2_InventoryWeapon_RangedWeapon(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprintHash);
private:
    Sniper2_InventoryWeapon_RangedWeapon();
    Sniper2_InventoryWeapon_RangedWeapon(const Sniper2_InventoryWeapon_RangedWeapon &);
public:
    virtual ~Sniper2_InventoryWeapon_RangedWeapon();
    static Sniper2_InventoryWeapon_RangedWeapon *CreateWeaponFromBlueprint(unsigned int uBPHash, Sniper2_Inventory_Group &xWeaponGroup);
    virtual void PostLoadInitialise();
    virtual void InitialiseFromBlueprint();
    virtual void StartUsing(const unsigned int uUsageType);
    virtual void StopUsing(const unsigned int uUsageType, bool bInstant);
    void UpdateFiring();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    float GetCurrentBaseSpread() const;
    float GetCurrentSpreadMultiplier() const;
    // match: 0x016CBA00
    float GetCurrentSpread() const { return m_fCurrentSpread; }
    float GetAISpreadVsDistanceModifier(const float fDistance) const;
    // match: 0x016D89B0
    float GetAISpreadInCoverModifier() const { return m_fAISpreadInCoverModifier; }
    float GetAISpreadDistanceToTargetMultiplier(const unsigned int uTargetGuid, const Asura_Vector_3 &xFirerPos) const;
    float GetAISpreadTargetInCoverMultiplier(const unsigned int uTargetGuid) const;
    // match: 0x016D7D10
    bool CanReload() const { return m_bCanReload; }
    virtual bool ReadyToFire() const;
    virtual Asura_Animation *GetSkin();
    virtual const Asura_Blueprint *GetBlueprint() const;
    void CalculateAimPoint(Asura_Vector_3 &xAimPoint, const Asura_Vector_3 &xTargetVelocity) const;
    // match: 0x016CD0A0
    unsigned int GetPrimaryProjectile() const { return m_uBPHashProjectile; }
    // match: 0x016C8270
    float GetRateOfFire() const { return m_fRateOfFire; }
    // match: 0x016CA5C0
    unsigned int GetBurstFireMinShots() const { return m_uBurstFireMinShots; }
    // match: 0x016CA600
    unsigned int GetBurstFireMaxShots() const { return m_uBurstFireMaxShots; }
    // match: 0x016D90E0
    float GetForceReloadWhenAmmoFallTo() const { return m_fForceReloadWhenAmmoFallTo; }
    // match: 0x016CBA40
    unsigned int GetNumProjectilesPerShot() const { return m_uNumProjectilesPerShot; }
    // match: 0x01489DF0
    bool IsFullAuto() const { return m_bIsFullAuto; }
    // match: 0x016D9120
    bool GetEnableForceReloadFlag() const { return m_bEnableForceReload; }
    // match: 0x016CBA80
    unsigned int GetClickHash() const { return m_uClickHash; }
    // match: 0x016CBAC0
    unsigned int GetClickHashDirect() const { return m_uClickHashDirect; }
    Asura_Graph<float> *GetWeaponRecoil() const;
    // match: 0x016C8F30
    virtual unsigned int GetAmmoType() const { return m_uAmmoType; }
    Sniper2_AmmoType *GetAmmoTypePtr() const;
    // match: 0x016C8F70
    virtual unsigned int GetCurrentAmmoQuantity() const { return m_uCurrentAmmoQuantity; }
    virtual void SetCurrentAmmoQuantity(const unsigned int uQuantity);
    virtual unsigned int IncreaseAmmoQuantity(const unsigned int uQuantity);
    virtual unsigned int DecreaseAmmoQuantity(const unsigned int uQuantity);
    // match: 0x016C8FB0
    virtual unsigned int GetMagazineSize() const { return m_uMagazineSize; } // vtable +0x108
    // match: 0x016C8FF0
    virtual bool IsEmpty() const { return m_uCurrentAmmoQuantity == 0; }
    // match: 0x016C9040
    virtual bool IsFull() const { return m_uCurrentAmmoQuantity >= m_uMagazineSize; }
    virtual unsigned int IncreaseQuantityFromPickup(const unsigned int uQuantity, const bool bFillGun);
    virtual bool CanIncreaseFromPickup(const bool bFillGun);
    bool ReadyToAutoReloadNow() const;
    // match: 0x01573E20
    bool IsReloading() const { return m_bIsReloading; }
    // match: 0x016CA810
    bool IsSingleBulletReload() const { return m_bSingleBulletReload; }
    // match: 0x016D4410
    bool IsSilenced() const { return m_bIsSilenced; }
    float GetMaxRange() const;
    // match: 0x01587DD0
    unsigned int GetPickupWeaponBlueprintHash() const { return m_uPickupWeaponBlueprintHash; }
    unsigned int GetPickupAmmoBlueprintHash() const;
    virtual void ProcessPlayerInput(const Sniper2_ClientEntity_Actor &xActor);
    unsigned int GetBurstSize() const;
    // match: 0x01570E60
    const Asura_Vector_3 &GetTargetPosition() const { return m_xTargetPosition; }
    const Asura_Vector_3 &GetPreviousTargetPosition() const;
    // match: 0x016C90A0
    virtual const Sniper2_RangedWeapon_ClientEffectsHandler *GetClientEffectsHandler() const { return m_pxClientEffectsHandler; } // vtable +0x10C
    void PlayZoomSound(bool bZoomInSound);
    void PlayWeaponSound(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect);
    void PlayGlintEffect() const;
    virtual bool GetIgnoreNearbyObstructions() const;
    unsigned int GetBulletStartMarker() const;
    void UpdatePlayerAimData();
    // match: 0x0176A570
    Asura_Vector_3 GetADSProneOffset() const { return m_xWeaponADSOffsetProne; }
    // match: 0x01769A70
    Asura_Vector_3 GetADSCrouchOffset() const { return m_xWeaponADSOffsetCrouch; }
    // match: 0x01769AD0
    Asura_Vector_3 GetADSEmergedLeftOffset() const { return m_xWeaponADSOffsetEmergedLeft; }
    // match: 0x0176A5D0
    Asura_Vector_3 GetADSCrouchMovingOffset() const { return m_xWeaponADSOffsetCrouchMoving; }
    // match: 0x0176A630
    Asura_Vector_3 GetADSStandOffset() const { return m_xWeaponADSOffsetStand; }
    // match: 0x016F8640
    const Asura_Vector_3 &GetFirstImpact() const { return m_xFirstImpact; }
    void RestartEffectActorAnim(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect, float fTimer);
    void RenderEmitters();
    virtual void ChangeItemLocation(const unsigned int uNewMarkerPointID);
    virtual bool NeedsRenderingWithEntity() const;
    virtual void RenderWithEntity();
    bool IsOwnerLocalPlayer() const;
    static void AddConsoleCmdsAndVars();
    static float GetFakeRange(float fActualRange);
    // match: 0x014F4950
    static void ResetStaticData() { s_bScoreParamsLoaded = false; }
    // match: 0x014F6320
    static float GetScoreStep() { return s_fScoreStep; }
    static float GetScoreMultiplierForMultiKill(unsigned int uKills);
    static float GetScoreMultiplierForKillStreak(unsigned int uStreak);
    static float GetScoreMultiplierForDifficulty();
    // match: 0x01684720
    static float GetBulletCamScoreThresholdInitialMultiplier() { return s_fBulletCamScoreThresholdInitialMultiplier; }
    // match: 0x01682C20
    static float GetBulletCamScoreThresholdReductionMultiplier() { return s_fBulletCamScoreThresholdReductionMultiplier; }
    // match: 0x01684760
    static float GetBulletCamScoreThresholdHoldTime() { return s_fBulletCamScoreThresholdHoldTime; }
    // match: 0x01682C60
    static float GetBulletCamScoreThresholdReductionTime() { return s_fBulletCamScoreThresholdReductionTime; }
    // match: 0x01682CA0
    static float GetBulletCamScoreThresholdZeroValue() { return s_fBulletCamScoreThresholdZeroValue; }
    // match: 0x016847A0
    static bool GetBulletCamScoreThresholdAddNewScore() { return s_bBulletCamScoreThresholdAddNewScore; }
    // match: 0x016847E0
    static float GetBulletCamRecentSequenceLowScoreMultiplier() { return s_fBulletCamRecentSequenceLowScoreMultiplier; }
    // match: 0x01684820
    static float GetBulletCamRecentSequenceLowScoreThreshold() { return s_fBulletCamRecentSequenceLowScoreThreshold; }
    // match: 0x01684860
    static float GetBulletCamRecentSequenceLowScoreDecayTime() { return s_fBulletCamRecentSequenceLowScoreDecayTime; }
    // match: 0x016848A0
    static float GetBulletCamRecentSequenceHighScoreMultiplier() { return s_fBulletCamRecentSequenceHighScoreMultiplier; }
    // match: 0x016848E0
    static float GetBulletCamRecentSequenceHighScoreThreshold() { return s_fBulletCamRecentSequenceHighScoreThreshold; }
    // match: 0x01684920
    static float GetBulletCamRecentSequenceHighScoreDecayTime() { return s_fBulletCamRecentSequenceHighScoreDecayTime; }
    static void SetupScoreBreakdown(unsigned int uFinalScoreForStats, unsigned int uShotTicket);
    static void RenderScoreBreakdown();
    virtual bool IsAttachIDCritical(unsigned int uAttachID) const;
    virtual unsigned int GetCriticalInventoryItem() const;
    void PlayEffectAsMuzzleFlash(unsigned int uEffectHash);
protected:
    /* 0x00C0 */ Sniper2_RangedWeapon_ClientEffectsHandler *m_pxClientEffectsHandler;
    /* 0x00C4 */ Sniper2_Ephemeron_Emitter *m_pxCasingEmitter;
    /* 0x00C8 */ Sniper2_Ephemeron_Emitter *m_pxAmmoClipEmitter;
    /* 0x00CC */ bool m_bAttackHeld;
    /* 0x00D0 */ unsigned int m_uBurstBulletsToFire;
    /* 0x00D4 */ unsigned int m_uMaxBurstBulletsToFire;
    /* 0x00D8 */ float m_fGruntTimer;
    /* 0x00DC */ bool m_bStartedFireLoop;
    /* 0x00DD */ bool m_bReAttachClip;
    /* 0x00DE */ bool m_bReloadHandled;
    /* 0x00DF */ bool m_bCasingToEject;
    /* 0x00E0 */ unsigned int m_uBPHashProjectile;
    /* 0x00E4 */ unsigned int m_uAmmoClipAttachmentHash;
    /* 0x00E8 */ unsigned int m_uClipMarkerHash;
    /* 0x00EC */ unsigned int m_uAmmoRoundAttachmentHash;
    /* 0x00F0 */ unsigned int m_uRoundMarkerHash;
    /* 0x00F4 */ unsigned int m_uScopeAttachmentHash;
    /* 0x00F8 */ Asura_Vector_3 m_xLastActorClipPos;
    /* 0x0104 */ Asura_Vector_3 m_xLastWeaponClipPos;
    /* 0x0110 */ unsigned int m_uPickupWeaponBlueprintHash;
    /* 0x0114 */ unsigned int m_uPickupAmmoBlueprintHash;
    /* 0x0118 */ float m_fMinSpread;
    /* 0x011C */ float m_fMaxSpread;
    /* 0x0120 */ float m_fBaseSpread;
    /* 0x0124 */ float m_fCurrentSpread;
    /* 0x0128 */ float m_fSpreadShotBoost;
    /* 0x012C */ float m_fSpreadHeatUp;
    /* 0x0130 */ float m_fSpreadCoolDown;
    /* 0x0134 */ float m_fSpreadCoolDownTimer;
    /* 0x0138 */ float m_fSpreadCoolDownDelayTime;
    /* 0x013C */ float m_fProneSpreadModifier;
    /* 0x0140 */ float m_fCrouchSpreadModifier;
    /* 0x0144 */ float m_fStandSpreadModifier;
    /* 0x0148 */ float m_fWalkSpreadModifier;
    /* 0x014C */ float m_fRunSpreadModifier;
    /* 0x0150 */ float m_fADSSpreadModifier;
    /* 0x0154 */ bool m_bModifyShotBoost;
    /* 0x0158 */ float m_fRateOfFire;
    /* 0x015C */ bool m_bRateOfFireFromAnim;
    /* 0x0160 */ unsigned int m_uCurrentAmmoQuantity;
    /* 0x0164 */ unsigned int m_uMagazineSize;
    /* 0x0168 */ unsigned int m_uNumProjectilesPerShot;
    /* 0x016C */ unsigned int m_uClickHash;
    /* 0x0170 */ unsigned int m_uClickHashDirect;
    /* 0x0174 */ Asura_Graph<float> *m_pxWeaponRecoil;
    /* 0x0178 */ unsigned int m_uAmmoType;
    /* 0x017C */ float m_fNextShotDelay;
    /* 0x0180 */ float m_fMuzzleVelocity;
    /* 0x0184 */ float m_fMaxHeadshotRange;
    /* 0x0188 */ float m_fScoreMultiplier;
    /* 0x018C */ bool m_bSingleBulletReload;
    /* 0x0190 */ unsigned int m_uBurstFireMinShots;
    /* 0x0194 */ unsigned int m_uBurstFireMaxShots;
    /* 0x0198 */ float m_fForceReloadWhenAmmoFallTo;
    /* 0x019C */ Asura_Vector_3 m_xWeaponADSOffsetProne;
    /* 0x01A8 */ Asura_Vector_3 m_xWeaponADSOffsetCrouch;
    /* 0x01B4 */ Asura_Vector_3 m_xWeaponADSOffsetEmergedLeft;
    /* 0x01C0 */ Asura_Vector_3 m_xWeaponADSOffsetCrouchMoving;
    /* 0x01CC */ Asura_Vector_3 m_xWeaponADSOffsetStand;
    /* 0x01D8 */ unsigned int m_uBulletFirePosMarkerHash;
    /* 0x01DC */ float m_fRadialDamageAtNearRange;
    /* 0x01E0 */ float m_fRadialImpulseAtNearRange;
    /* 0x01E4 */ float m_fRadialNearRange;
    /* 0x01E8 */ float m_fRadialFarRange;
    /* 0x01EC */ Asura_Graph<float> *m_pxAISpreadVsDistanceGraph;
    /* 0x01F0 */ float m_fAISpreadMaxDistance;
    /* 0x01F4 */ float m_fAISpreadInCoverModifier;
    /* 0x01F8 */ float m_fHRBoostPerShot;
    /* 0x01FC */ float m_fChestKillzoneRadius;
    /* 0x0200 */ float m_fGutIncapacitateRadius;
    union {
        /* 0x0204 */ unsigned int m_uFlags;
        struct {
            /* 0x0204:0 */ unsigned int m_bIsFullAuto : 1;
            /* 0x0204:1 */ unsigned int m_bEnableForceReload : 1;
            /* 0x0204:2 */ unsigned int m_bIsSilenced : 1;
        };
    };
    const Sniper2_InventoryWeapon_RangedWeapon *GetClientRangedWeapon() const;
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState);
    virtual void UpdateClientState();
    virtual void SkipClientState();
    virtual void AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
    virtual void DetachItem(Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
    virtual Sniper2_RangedWeapon_ClientEffectsHandler *CreateClientEffectsHandler(); // vtable +0x110
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void HandleStartFiringEffects(const unsigned int uUsageType); // vtable +0x114
    virtual void UpdateFireEffects(const unsigned int uUsageType); // vtable +0x118
    virtual void HandleFireShotEffects(const unsigned int uUsageType); // vtable +0x11C
    virtual void HandleStopFiringEffects(const unsigned int uUsageType); // vtable +0x120
    void HandleStartReloadEffects();
    void HandleStopReloadEffects(bool bInstant);
    void DoReload();
    bool IsRoomToFire(Asura_LinkList<Asura_Vector_2> &xList, Asura_Vector_2 &xVec, float &fMinRange, int &iErrorCount);
    virtual void HandleReload(); // vtable +0x124
    void CalculateFiringData(unsigned int uMuzMP, float fMaxRange, Asura_Vector_3 &xFirePosition, Asura_Vector_3 &xFireDirection, Asura_Matrix_3x3 &xMuzzleOri, float &fRange, unsigned int *puTargetGuid);
    float CalculateFiringTarget(const float fMaxRange, const Asura_Vector_3 &xFirePosition, const Asura_Matrix_3x3 &xFireOrientation, Asura_Vector_3 &xTargetPosition) const;
    float CalculateFiringDataForCamera(const float fMaxRange, Asura_Vector_3 &xFirePosition, Asura_Matrix_3x3 &xFireOrientation) const;
    void FireShot(const Asura_Vector_3 &xShotDirection);
    void CheckAndHandleWhizzBy(const Sniper2_ClientEntity_Actor *pxActorToCheck, const Sniper2_BulletPathNode *pxPoints, const unsigned int uPoints);
    unsigned int GetImpactSurface(const unsigned int uSurface, const bool bHeadshot, const bool bFatal);
    float FindBulletImpact(Asura_Vector_3 &xPos, Asura_Vector_3 &xDirection, float fMaxRange, float *pfVelocity, Asura_LOS_OutputData *pxLastImpact, bool bPerformLOS) const;
    virtual void SendCreateProjectileMessage(const Asura_Vector_3 &xShotDirection); // vtable +0x128
    virtual bool StillFiring() const; // vtable +0x12C
    virtual void CheckForAutomaticReload(); // vtable +0x130
    virtual bool ShouldAllowReload(); // vtable +0x134
    static float GetScoreMultiplierForRange(float fRange);
    static float GetScoreMultiplierForLocations(const Sniper2_DetailedLOS_Result *pxDetailedLOS);
    static float GetDamageResistanceForLocations(const Sniper2_DetailedLOS_Result *pxDetailedLOS, unsigned int uDamageType);
    static float AdjustBulletCamScore(float fBaseScore);
    static float s_fGrenadeShotScore;
    static float s_fMovingTargetScore;
    static float s_fScoreStep;
    static float s_fEmptyLungMultiplier;
    static const unsigned int uSNIPER2_SCORING_NUM_RANGES;
    static float s_afScoreRanges[5];
    static float s_afScoreRangeMultipliers[5];
    static float s_fLegScore;
    static float s_fArmScore;
    static float s_fHeadScore;
    static float s_fChestScore;
    static float s_fAbdoScore;
    static float s_fMultiKillMultiplier;
    static unsigned int s_uMaximumKillStreakForScore;
    static float s_fKillStreakMultiplier;
    static bool s_bScoreParamsLoaded;
private:
    void GetSurfaceParametersForBulletImpact_FromMaterial(unsigned int uMaterialID, float *pfPenetrationStrength, float *pfPenetrationStrengthPerMetre, float *pfRicochetDampen, float *pfRicochetMinAngle, float *pfRicochetMaxAngle, float *pfDeflectionStrength);
    void GetSurfaceParametersForBulletImpact_FromSurface(unsigned int uSurfaceTypeID, float *pfPenetrationStrength, float *pfPenetrationStrengthPerMetre, float *pfRicochetDampen, float *pfRicochetMinAngle, float *pfRicochetMaxAngle, float *pfDeflectionStrength);
    void GetShotStartPosition(Asura_Vector_3 &xStartPos, Asura_Matrix_3x3 *pxStartOri, bool bForceGun) const;
    float GetCurrentCameraFOV() const;
    float GetCurrentCameraFOVScaledForGraph() const;
public:
    typedef Sniper2_InventoryItem_Weapon PARENT;
private:
    /* 0x0208 */ bool m_bIsReloading;
    /* 0x0209 */ bool m_bCanReload;
    /* 0x020C */ Asura_Vector_3 m_xFirstImpact;
    /* 0x0218 */ Asura_Vector_3 m_xTargetPosition;
    /* 0x0224 */ Asura_Vector_3 m_xPreviousTargetPosition;
    Sniper2_InventoryWeapon_RangedWeapon &operator=(const Sniper2_InventoryWeapon_RangedWeapon &);
    static const unsigned int uMINIMUM_CHUNK_VERSION;
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static bool s_bEnableBulletCam;
    static float s_fFakeRangePower;
    static float s_fBulletCamScoreThresholdInitialMultiplier;
    static float s_fBulletCamScoreThresholdReductionMultiplier;
    static float s_fBulletCamScoreThresholdHoldTime;
    static float s_fBulletCamScoreThresholdReductionTime;
    static float s_fBulletCamScoreThresholdZeroValue;
    static bool s_bBulletCamScoreThresholdAddNewScore;
    static float s_fBulletCamRecentSequenceLowScoreMultiplier;
    static float s_fBulletCamRecentSequenceLowScoreThreshold;
    static float s_fBulletCamRecentSequenceLowScoreDecayTime;
    static float s_fBulletCamRecentSequenceHighScoreMultiplier;
    static float s_fBulletCamRecentSequenceHighScoreThreshold;
    static float s_fBulletCamRecentSequenceHighScoreDecayTime;
    static int s_iShowFinalBulletPath;
    static float s_fPathLineLifeTime;
};
