#pragma once

class Asura_Animation;
class Asura_AnimationBlend;
class Asura_AnimationController_Group;
class Asura_Matrix_3x3;
class Asura_Vector_3;
class Sniper2_Actor_AnimStateData;
class Sniper2_Actor_FidgetAnimHandler;
class Sniper2_Animation_BodyRig;
class Sniper2_ClientEntity_Actor;

// pdbx: 0x24776, 112 bytes, vtable 0x01A03F60
class Sniper2_Actor_AnimationHandler {
public:
    Sniper2_Actor_AnimationHandler(Sniper2_ClientEntity_Actor &xOwner);
private:
    Sniper2_Actor_AnimationHandler();
    Sniper2_Actor_AnimationHandler(const Sniper2_Actor_AnimationHandler &);
public:
    virtual ~Sniper2_Actor_AnimationHandler(); // vtable +0x00
    virtual void Initialise(); // vtable +0x04
    virtual void Shutdown(); // vtable +0x08
    bool PlayDeathAnimation(unsigned int uDeathAnimId, bool bForceToRagdollPosition);
    void CancelDeathAnimation();



















protected:
    /* 0x0004 */ Asura_Animation *m_pxAnimation;
    /* 0x0008 */ Sniper2_Animation_BodyRig *m_pxBodyRig;
    /* 0x000C */ Sniper2_Actor_FidgetAnimHandler *m_pxFidgetAnimHandler;
    /* 0x0010 */ unsigned int m_uOwnerGuid;
    /* 0x0014 */ Sniper2_ClientEntity_Actor &m_xOwnerActor;
    /* 0x0018 */ unsigned int m_uSkinHash;
    /* 0x001C */ unsigned int m_uRootStatesGroupHash;
    /* 0x0020 */ unsigned int m_uStatesGroupHash;
    /* 0x0024 */ unsigned int m_uRootFiringGroupHash;
    /* 0x0028 */ unsigned int m_uRootWeaponGroupHash;
    /* 0x002C */ unsigned int m_uWeaponActionGroupHash;
    /* 0x0030 */ unsigned int m_uWeaponActionGroupWeaponHash;
    /* 0x0034 */ unsigned int m_uThrowGroupHash;
    /* 0x0038 */ unsigned int m_uRootLegsFlinchGroupHash;
    /* 0x003C */ unsigned int m_uRootArmsFlinchGroupHash;
    /* 0x0040 */ unsigned int m_uRootTorsoFlinchGroupHash;
    /* 0x0044 */ unsigned int m_uTweenAACGHash;
    /* 0x0048 */ unsigned int m_uCurrentExtendWeaponAnimHashID;
    /* 0x004C */ unsigned int m_uCurrentRetractWeaponAnimHashID;
    /* 0x0050 */ unsigned int m_uCurrentPermanentWeaponAnimHashID;
    /* 0x0054 */ unsigned int m_uDeathAnimController;
    /* 0x0058 */ unsigned int m_uNumTargetMarkerPoints;
    /* 0x005C */ float m_fRagdollFlagParametric;
    union {
        /* 0x0060 */ unsigned int m_uFlags;
        struct {
            /* 0x0060:0 */ unsigned int m_bRequestedDefaultAnimation : 1;
            /* 0x0060:1 */ unsigned int m_bNotFirstUpdate : 1;
            /* 0x0060:2 */ unsigned int m_bDamaged : 1;
        };
    };
    struct MoveNextAnimOverrideData {
        MoveNextAnimOverrideData();
        /* 0x0000 */ float m_fTweenTime;
        /* 0x0004 */ unsigned int m_uRegion;
        union {
            /* 0x0008 */ unsigned int m_uFlags;
            struct {
                /* 0x0008:0 */ unsigned int m_bSync : 1;
                /* 0x0008:1 */ unsigned int m_bSetTweenTimeOverride : 1;
                /* 0x0008:2 */ unsigned int m_bSetSyncOverride : 1;
                /* 0x0008:3 */ unsigned int m_bSetRegionOverride : 1;
            };
        };
    };
    /* 0x0064 */ Sniper2_Actor_AnimationHandler::MoveNextAnimOverrideData m_xMoveNextAnimOverrideData;
    static const unsigned int s_auTargetMarkerPointHashes[2];
    static const unsigned int s_uNullDelta;
private:
    static unsigned int s_uConsoleVarReferenceCount;
    Sniper2_Actor_AnimationHandler &operator=(const Sniper2_Actor_AnimationHandler &);
public:















    // match: 0x016E2A10
    // Sniper2_Actor_AnimationHandler::IsRagdoll
    virtual bool IsRagdoll() const { return false; } // vtable +0x0C
    virtual void UpdateSkin() = 0; // vtable +0x10
    virtual void Reset(); // vtable +0x14
    virtual void Update(); // vtable +0x18
    virtual void Render() const; // vtable +0x1C
    virtual void RenderDebugInfo(); // vtable +0x24
protected:
    virtual void RenderDebugInfo(Asura_Vector_3 &xOutputPos); // vtable +0x20
public:
    virtual bool GetCameraData(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const; // vtable +0x28



    // match: 0x014D80A0
    // Sniper2_Actor_AnimationHandler::GetAnimation
    Asura_Animation *GetAnimation() const { return m_pxAnimation; }
    unsigned int PlayAnimation(const unsigned int uAnimFlags, const unsigned int uPriority, unsigned int uAnimHashID, Asura_AnimationBlend *pxBlend, Asura_AnimationController_Group *pxParentGroup, const float fParametricStartTime) const;
    virtual void UpdateAnimStateData(const Sniper2_Actor_AnimStateData *, const Sniper2_Actor_AnimStateData *, const bool, const float, const float, const float, const bool) = 0; // vtable +0x2C
    virtual void PauseCurrentAnimState() = 0; // vtable +0x30
    virtual void PlayCurrentAnimState() = 0; // vtable +0x34
    virtual bool IsCurrentAnimStateFinished() const = 0; // vtable +0x38
    virtual void SetCurrentAnimStateLooped(const bool) = 0; // vtable +0x3C
    void UpdateFidgetHandler();








    // match: 0x0155C420
    // Sniper2_Actor_AnimationHandler::SetDamaged
    void SetDamaged(const bool bSet) { m_bDamaged = bSet; }
    bool IsDamaged() const;
    bool IsActivateAnimPlaying() const;
    bool IsDeactivateAnimPlaying() const;
    bool IsDeathAnimPlaying() const;
    float GetDeathAnimTimer() const;
    virtual const Sniper2_Actor_AnimStateData *GetCurrentAnimStateData() const = 0; // vtable +0x40







    // match: 0x016E2A50
    // Sniper2_Actor_AnimationHandler::GetAnimStateData
    virtual const Sniper2_Actor_AnimStateData *GetAnimStateData(const unsigned int uWeaponHash, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed, unsigned int uRegionIndex, unsigned int uAnimIndex) const // vtable +0x44
    {
        return NULL;
    }
    // match: 0x01543410
    Sniper2_Animation_BodyRig *GetBodyRig() { return m_pxBodyRig; }
    const Sniper2_Animation_BodyRig *GetBodyRig() const { return m_pxBodyRig; }
    // match: 0x014DBA40
    // Sniper2_Actor_AnimationHandler::GetFidgetAnimHandler
    Sniper2_Actor_FidgetAnimHandler *GetFidgetAnimHandler() { return m_pxFidgetAnimHandler; }
    const Sniper2_Actor_FidgetAnimHandler *GetFidgetAnimHandler() const;
    unsigned int GetFiringGroupHash() const;
    unsigned int GetWeaponGroupHash() const;
    static bool SetDebugGuidToLocalPlayerGuid(bool bHelp);
    void SetMoveForcedTweenTime(float fTweenTime);
    void SetMoveForcedSync(bool bSync);
    void SetMoveForcedRegion(unsigned int uRegion);
    // match: 0x016E2A90
    // Sniper2_Actor_AnimationHandler::EnableIKSolver
    virtual void EnableIKSolver() { } // vtable +0x48
    virtual void DisableIKSolver() { } // vtable +0x4C
    // match: 0x016E2B10
    virtual unsigned int GetFootStepFlags() const { return 0u; } // vtable +0x50
    // match: 0x016E2B50
    virtual Asura_AnimationController_Group *GetIdleGroup() { return NULL; } // vtable +0x54
    bool GetHasMoveForcedData() const;
    unsigned int GetRootStatesGroupHash() const;
    void RecreateStatesGroup(const float fTweenTime, const bool bSync, const bool bAnimatedTween);





    // match: 0x01598040
    // Sniper2_Actor_AnimationHandler::GetStatesGroupHash
    unsigned int GetStatesGroupHash() const { return m_uStatesGroupHash; }


    // match: 0x016E2B90
    // Sniper2_Actor_AnimationHandler::UpdateWeaponHoldAndLoweredAnims
    virtual void UpdateWeaponHoldAndLoweredAnims(const Sniper2_Actor_AnimStateData *pxStateData, Asura_AnimationController_Group *pxDestGroup, bool bHoldAnimOnly) // vtable +0x58
    {
    }
protected:
    void CreateChildWeaponGroup(float, float, bool, bool);
    bool GetCanUpdateAnimStateData() const;
};
// match: 0x016E2BD0
// Sniper2_Actor_AnimationHandler::RenderDebugInfo
inline void Sniper2_Actor_AnimationHandler::RenderDebugInfo(Asura_Vector_3 &xOutputPos) { }


















































// match: 0x016E2C10
// Sniper2_Actor_AnimationHandler::MoveNextAnimOverrideData::MoveNextAnimOverrideData
inline Sniper2_Actor_AnimationHandler::MoveNextAnimOverrideData::MoveNextAnimOverrideData() : m_uFlags(0u) { }
