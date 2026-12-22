#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Physics/Asura_Physics_Object.h"
class Asura_Collision_Box;

// pdbx: 0x24C60, 172 bytes
class Sniper2_GenericProjectileData {
public:
    enum ImpactType {
        IMPACT_NONE = 0,
        IMPACT_EXPLODE = 1,
        NUM_IMPACT_TYPES = 2,
    };
    Sniper2_GenericProjectileData();
    ~Sniper2_GenericProjectileData();
    void InitialiseFromBlueprint(const unsigned int uBlueprintHash, const unsigned int uTypeBP, const unsigned int uMyBP);
    // match: 0x015BEA00
    unsigned int GetSkin() const { return m_uSkinHash; }
    // match: 0x015BFD40
    unsigned int GetContainerTrailHash() const { return m_uContainerTrailHash; }
    // match: 0x015BF3A0
    unsigned int GetTrailPFX() const { return m_uPFXTrail; }
    // match: 0x015C83B0
    unsigned int GetExplosionFX() const { return m_uExplosionFX; }
    // match: 0x015BF3E0
    unsigned int GetTrailMarkerPoint() const { return m_uMarkerPointTrail; }
    // match: 0x015C5910
    unsigned int GetLinkMarkerPoint() const { return m_uMarkerPointLink; }
    // match: 0x015BEA40
    unsigned int GetRestAnim() const { return m_uRestAnim; }
    // match: 0x015BF5E0
    unsigned int GetSoundEventHash() const { return m_uSoundEventHash; }
    // match: 0x015C83F0
    unsigned int GetProjectileHash() const { return m_uHashID; }
    // match: 0x015C8430
    unsigned int GetCameraShakeHash() const { return m_uCameraShakeHash; }
    unsigned int GetVibrationHash() const;
    // match: 0x015C78A0
    unsigned int GetImpactDamageType() const { return m_uImpactDamageTypeHash; }
    // match: 0x015C78E0
    float GetImpactDamageAtNearRange() const { return m_fImpactDamageAtNearRange; }
    // match: 0x015C7920
    float GetImpactImpulseAtNearRange() const { return m_fImpactImpulseAtNearRange; }
    float GetImpactNearRange() const; float GetImpactFarRange() const;
    // match: 0x015C8470
    unsigned int GetRadialDamageType() const { return m_uRadialDamageTypeHash; }
    // match: 0x015C84B0
    float GetRadialDamageAtNearRange() const { return m_fRadialDamageAtNearRange; }
    // match: 0x015C84F0
    float GetRadialImpulseAtNearRange() const { return m_fRadialImpulseAtNearRange; }
    // match: 0x015C8530
    float GetRadialNearRange() const { return m_fRadialNearRange; }
    // match: 0x0155C520
    float GetRadialFarRange() const { return m_fRadialFarRange; }
    float GetVibrationInnerRadius() const; float GetVibrationOuterRadius() const;
    // match: 0x015C6720
    float GetElasticity() const { return m_fElasticity; }
    // match: 0x015C7410
    float GetMaxBounceVelocity() const { return m_fMaxBounceVelocity; }
    // match: 0x015C6760
    float GetFriction() const { return m_fFriction; }
    // match: 0x016B9A20
    float GetMinPitch() const { return m_fMinPitch; }
    // match: 0x016BBE60
    unsigned int GetPreviewArcPFX() const { return m_uPFXPreviewArc; }
    // match: 0x015C67A0
    float GetGravityScale() const { return m_fGravityScale; }
    // match: 0x015C67E0
    float GetMass() const { return m_fMass; }
    // match: 0x015C5950
    float GetMuzzleVelocity() const { return m_fMuzzleVelocity; }
    // match: 0x015C5990
    float GetTimer() const { return m_fTimer; }
    // match: 0x016B9630
    float GetCoverTopAngleLimit() const { return m_fCoverTopAngleLimit; }
    // match: 0x016B9670
    float GetCoverLeftThrowAngleLimitRight() const { return m_fCoverLeftThrowAngleLimitRight; }
    // match: 0x016B96B0
    float GetCoverLeftThrowAngleLimitLeft() const { return m_fCoverLeftThrowAngleLimitLeft; }
    // match: 0x015C6820
    Asura_Physics_Object::COLLISION_PROXY GetCollisionProxy() const { return m_eCollisionProxy; }
    // match: 0x0153B3A0
    const Asura_Collision_Box *GetCollisionBox() const { return m_pxCollisionBox; }
    // match: 0x015C6860
    Sniper2_GenericProjectileData::ImpactType GetImpactType() const { return m_eImpactType; }
    bool GetDoBallisticAdjustment() const;
    // match: 0x015C8860
    bool GetAvoidedByAI() const { return m_bAvoidedByAI; }
    // match: 0x015C8950
    bool GetForwardPredictedByAI() const { return m_bForwardPredictedByAI; }
    // match: 0x015C59D0
    bool GetUseRenderMeshForCollisions() const { return m_bUseRenderMeshForCollisions; }
    // match: 0x015C7450
    float GetSafety() const { return m_fSafety; }
    // match: 0x016B9A60
    float GetMaxPitch() const { return m_fMaxPitch; }
    // match: 0x016B99E0
    float GetPitchAdjustment() const { return m_fPitchAdjustment; }
    // match: 0x015C7080
    unsigned int GetPickupHash() const { return m_uPickupHash; }
    static const Sniper2_GenericProjectileData *GetDataByHash(const unsigned int uHash, const unsigned int uTypeHash, const unsigned int uMyBPHash);
    // match: 0x014F4990
    static void ResetStorage() { s_xHashTree.Reset(); }
private:
    /* 0x0000 */ unsigned int m_uSkinHash;
    /* 0x0004 */ unsigned int m_uContainerTrailHash;
    /* 0x0008 */ unsigned int m_uPFXTrail;
    /* 0x000C */ unsigned int m_uExplosionFX;
    /* 0x0010 */ unsigned int m_uPFXPreviewArc;
    /* 0x0014 */ unsigned int m_uMarkerPointTrail;
    /* 0x0018 */ unsigned int m_uMarkerPointLink;
    /* 0x001C */ unsigned int m_uRestAnim;
    /* 0x0020 */ unsigned int m_uSoundEventHash;
    /* 0x0024 */ unsigned int m_uHashID;
    /* 0x0028 */ unsigned int m_uImpactDamageTypeHash;
    /* 0x002C */ unsigned int m_uRadialDamageTypeHash;
    /* 0x0030 */ unsigned int m_uCameraShakeHash;
    /* 0x0034 */ unsigned int m_uVibrationHash;
    /* 0x0038 */ float m_fImpactDamageAtNearRange;
    /* 0x003C */ float m_fImpactImpulseAtNearRange;
    /* 0x0040 */ float m_fImpactNearRange;
    /* 0x0044 */ float m_fImpactFarRange;
    /* 0x0048 */ float m_fRadialDamageAtNearRange;
    /* 0x004C */ float m_fRadialImpulseAtNearRange;
    /* 0x0050 */ float m_fRadialNearRange;
    /* 0x0054 */ float m_fRadialFarRange;
    /* 0x0058 */ float m_fVibrationInnerRadius;
    /* 0x005C */ float m_fVibrationOuterRadius;
    /* 0x0060 */ float m_fElasticity;
    /* 0x0064 */ float m_fMaxBounceVelocity;
    /* 0x0068 */ float m_fFriction;
    /* 0x006C */ float m_fGravityScale;
    /* 0x0070 */ float m_fMass;
    /* 0x0074 */ float m_fMuzzleVelocity;
    /* 0x0078 */ float m_fPitchAdjustment;
    /* 0x007C */ float m_fMinPitch;
    /* 0x0080 */ float m_fMaxPitch;
    /* 0x0084 */ float m_fTimer;
    /* 0x0088 */ Asura_Physics_Object::COLLISION_PROXY m_eCollisionProxy;
    /* 0x008C */ Sniper2_GenericProjectileData::ImpactType m_eImpactType;
    /* 0x0090 */ Asura_Collision_Box *m_pxCollisionBox;
    /* 0x0094 */ float m_fCoverTopAngleLimit;
    /* 0x0098 */ float m_fCoverLeftThrowAngleLimitRight;
    /* 0x009C */ float m_fCoverLeftThrowAngleLimitLeft;
    /* 0x00A0 */ float m_fSafety;
    /* 0x00A4 */ unsigned int m_uPickupHash;
    union {
        /* 0x00A8 */ unsigned int m_uFlags;
        struct {
            /* 0x00A8:0 */ unsigned int m_bDoBallisticAdjustment : 1;
            /* 0x00A8:1 */ unsigned int m_bAvoidedByAI : 1;
            /* 0x00A8:2 */ unsigned int m_bForwardPredictedByAI : 1;
            /* 0x00A8:3 */ unsigned int m_bUseRenderMeshForCollisions : 1;
        };
    };
    static Asura_TemplateHashTree<Sniper2_GenericProjectileData> s_xHashTree;
};
