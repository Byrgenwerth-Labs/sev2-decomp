#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Inventory/Sniper2_Inventory_Item.h"
class Asura_AnimationController_Animation;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_PhysicalObject_AttachmentManager;
template <typename T> class Asura_Spline;
class Asura_Vector_3;
class Sniper2_GenericProjectileData;
class Sniper2_Inventory_Group;
class Sniper2_Projectile_Arc;
// vtable: 0x01A02208
class Sniper2_InventoryItem_Projectile : public Sniper2_Inventory_Item {
public:
    enum ProjectileUsageTypes {
        UT_PROJECTILE = 1,
        NUM_PROJECTILE_USAGE_TYPES = 2,
    };
    Sniper2_InventoryItem_Projectile(Sniper2_Inventory_Group &xParentGroup, const unsigned int uBlueprint);
private:
    Sniper2_InventoryItem_Projectile();
    Sniper2_InventoryItem_Projectile(const Sniper2_InventoryItem_Projectile &);
public:
    virtual ~Sniper2_InventoryItem_Projectile();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool CanUse() const;
    // match: 0x016B6060
    virtual unsigned int GetUsageType() const { return UT_PROJECTILE; }
    virtual bool RequestEndUsage(const bool bInstant, const unsigned int uTransitionType);
    virtual bool GetCanUseIdling(const bool bInstant, const unsigned int uTransitionType) const;
    virtual void AttachItem(unsigned int uBPHash, Asura_PhysicalObject_AttachmentManager &xAttachmentManager);
    // match: 0x016B60A0
    virtual bool GetReorientateWhenUsing() const { return GetCurrentState() == Sniper2_Inventory_Item::END_USING; }
    unsigned int GetMaxActiveProjectiles() const;
    void SetProjectileGuid(const unsigned int uGuid);
    unsigned int GetProjectileGuid() const;
    // match: 0x016FF420
    float GetTimer() const { return m_fTimer; }
    // match: 0x01714F60
    // Sniper2_InventoryItem_Projectile::HasArc
    bool HasArc() const { return m_pxProjectileArc != NULL; }
    // match: 0x01562790
    bool SentThrowMessage() { return m_bSentThrowMessage; }
    // match: 0x015627D0
    void DropProjectile() { m_bDropProjectile = true; }
    Asura_Vector_3 GetPredictedProjectileImpactPos() const;
    Asura_Vector_3 GetArcPosAtTime(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xStartVel, const float fTime, const float fGravity) const;
    virtual Sniper2_MovementSpeed GetMovementSpeedLimit() const;
    virtual bool IsAttachIDCritical(unsigned int uAttachID) const;
    virtual unsigned int GetCriticalInventoryItem() const;
    // match: 0x016B6100
    virtual bool CanCancelUsing() const { return true; }
protected:
    const Sniper2_InventoryItem_Projectile *GetClientProjectile() const;
    virtual void OnStateChange(const unsigned int uOldState, const unsigned int uNewState);
    virtual void PlayAnimation(const unsigned int uState); // vtable +0xC0
    virtual bool IsAnimPlaying() const; // vtable +0xC4
    virtual unsigned int GetAnimFlags() const; // vtable +0xC8
    virtual void UpdateClientState();
    virtual void UpdateServerState();
    unsigned int GetCoverQuickThrowAnimParam() const;
    static void CalculateAdjustedProjectileVelocity(Asura_Vector_3 &xOutputVel, const Asura_Vector_3 &xAimDirection, const Sniper2_GenericProjectileData *pxGPD);
private:
    void CreateProjectile();
    void ThrowProjectile();
    void CancelProjectile();
    static bool GetThrowFlagTimer(unsigned int uHash, Asura_AnimationController_Animation *pxAnimController, void *pData);
    static float s_fThrowFlagTimer;
public:
    typedef Sniper2_Inventory_Item PARENT;
private:
    /* 0x005C */ unsigned int m_uProjectileAACAHash;
    /* 0x0060 */ unsigned int m_uProjectileDeltaAACAHash;
    /* 0x0064 */ unsigned int m_uCurrentProjectileGuid;
    /* 0x0068 */ float m_fTimer;
    /* 0x006C */ bool m_bSentCreateMessage;
    /* 0x006D */ bool m_bSentThrowMessage;
    /* 0x006E */ bool m_bWeaponStowed;
    /* 0x0070 */ Sniper2_Projectile_Arc *m_pxProjectileArc;
    /* 0x0074 */ bool m_bDropProjectile;
    /* 0x0078 */ float m_fOwnerLastHealth;
    /* 0x007C */ bool m_bQuickThrow;
    /* 0x0080 */ mutable unsigned int m_uMarkerHash;
    unsigned int GetMarkerHash() const;
    static const unsigned int uMARKERSAMPLES = 2;
    /* 0x0084 */ Asura_Vector_3 m_axMarkerPosHistory[2];
    /* 0x009C */ Asura_Quat m_axMarkerOriHistory[2];
    /* 0x00BC */ float m_afMarkerHistoryTimes[2];
    Sniper2_InventoryItem_Projectile &operator=(const Sniper2_InventoryItem_Projectile &);
};
// vtable: 0x01A02604
class Sniper2_Projectile_Arc {
public:
    enum ProjectileArcState {
        SNIPER2_PROJECTILE_ARC_OFF = 0,
        SNIPER2_PROJECTILE_ARC_FADE_IN = 1,
        SNIPER2_PROJECTILE_ARC_ON = 2,
        SNIPER2_PROJECTILE_ARC_FADE_OUT = 3,
        NUM_SNIPER2_PROJECTILE_ARC_FADE_STATES = 4,
    };
    Sniper2_Projectile_Arc(const Sniper2_GenericProjectileData *pxProjectileData);
    virtual ~Sniper2_Projectile_Arc(); // vtable +0x00
    void Update();
    void UpdateArc();
    void SetLaunchParameters(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity);
    Asura_Vector_3 GetArcPosAtTime(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xStartVel, float t);
    /* 0x0004 */ const Sniper2_GenericProjectileData *m_pxProjectileData;
    // match: 0x016B8CC0
    void FadeIn() { m_eFadeState = SNIPER2_PROJECTILE_ARC_FADE_IN; }
    void FadeOut();
    // match: 0x016B8D10
    void SetFadedOut() { m_eFadeState = SNIPER2_PROJECTILE_ARC_OFF; m_fAlpha = 0.0f; }
    /* 0x0008 */ unsigned int m_uPFXHandle;
    /* 0x000C */ Asura_Vector_3 m_xPosition;
    /* 0x0018 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x003C */ Asura_Vector_3 m_xVelocity;
    /* 0x0048 */ Asura_Spline<Asura_Vector_3> *m_pxSpline;
    /* 0x004C */ Asura_Vector_3 *m_axPositions;
    /* 0x0050 */ unsigned int m_uNumPositions;
    /* 0x0054 */ unsigned int m_uMaxPositions;
    /* 0x0058 */ Sniper2_Projectile_Arc::ProjectileArcState m_eFadeState;
    /* 0x005C */ float m_fAlpha;
    /* 0x0060 */ float m_fFadeTime;
};
