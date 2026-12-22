#pragma once

#include "Physics/Asura_Physics_Object.h"

class Asura_Collision_Box;
template <typename T> class Asura_TemplateHashTree;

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
    unsigned int GetExplosionFX() const;
    unsigned int GetPreviewArcPFX() const;
    // match: 0x015BF3E0
    unsigned int GetTrailMarkerPoint() const { return m_uMarkerPointTrail; }
    unsigned int GetLinkMarkerPoint() const;
    // match: 0x015BEA40
    unsigned int GetRestAnim() const { return m_uRestAnim; }
    // match: 0x015BF5E0
    unsigned int GetSoundEventHash() const { return m_uSoundEventHash; }
    unsigned int GetProjectileHash() const;
    unsigned int GetCameraShakeHash() const;
    unsigned int GetVibrationHash() const;
    unsigned int GetImpactDamageType() const;
    float GetImpactDamageAtNearRange() const;
    float GetImpactImpulseAtNearRange() const;
    float GetImpactNearRange() const;
    float GetImpactFarRange() const;
    unsigned int GetRadialDamageType() const;
    float GetRadialDamageAtNearRange() const;
    float GetRadialImpulseAtNearRange() const;
    float GetRadialNearRange() const;
    float GetRadialFarRange() const { return m_fRadialFarRange; } // match: 0x0155C520
    float GetVibrationInnerRadius() const;
    float GetVibrationOuterRadius() const;
    float GetElasticity() const;
    float GetMaxBounceVelocity() const;
    float GetFriction() const;
    float GetGravityScale() const;
    float GetMass() const;
    float GetMuzzleVelocity() const;
    float GetPitchAdjustment() const;
    float GetMinPitch() const;
    float GetMaxPitch() const;
    float GetTimer() const;
    float GetCoverTopAngleLimit() const;
    float GetCoverLeftThrowAngleLimitRight() const;
    float GetCoverLeftThrowAngleLimitLeft() const;
    Asura_Physics_Object::COLLISION_PROXY GetCollisionProxy() const;
    // match: 0x0153B3A0
    const Asura_Collision_Box *GetCollisionBox() const { return m_pxCollisionBox; }
    Sniper2_GenericProjectileData::ImpactType GetImpactType() const;
    bool GetDoBallisticAdjustment() const;
    bool GetAvoidedByAI() const;
    bool GetForwardPredictedByAI() const;
    bool GetUseRenderMeshForCollisions() const;
    float GetSafety() const;
    unsigned int GetPickupHash() const;
    static const Sniper2_GenericProjectileData *GetDataByHash(const unsigned int uHash, const unsigned int uTypeHash, const unsigned int uMyBPHash);
    static void ResetStorage();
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
