#pragma once
#include "Core/Maths/Asura_Interpolator.h"
class Asura_Animation;
class Asura_AnimationBlend;
class Asura_AnimationController_Group;
class Asura_Bounding_Box;
class Asura_Hierarchy_Skin;

// vtable: 0x01920468
// pdbx: 0x6198, 36 bytes
class Asura_AnimationController {
public:
    enum MessageType {
        PLAY_MSG = 0,
        PAUSE_MSG = 1,
        STOP_MSG = 2,
        DESTROY_MSG = 3,
        DESTROY_FROM_TWEEN_IN_MSG = 4,
        SYNC_TIMER_TO_MSG = 5,
        MAX_MESSAGE_TYPES = 6,
    };
    virtual ~Asura_AnimationController(); // vtable +0x00
    virtual void Activate(); // vtable +0x04
    virtual void Deactivate(); // vtable +0x08
    virtual int GetFlagsForLastFrame() const = 0; // vtable +0x0C
    virtual unsigned int TweenBoneData(const Asura_Hierarchy_Skin &, const unsigned int, const unsigned int, const unsigned int, const float, const bool, Asura_AnimationController_Group *) = 0; // vtable +0x10
    virtual unsigned int TweenBoundingBox(Asura_Bounding_Box &) = 0; // vtable +0x14
    virtual unsigned int TweenVelocity(const Asura_Hierarchy_Skin &, const float, const bool, const bool, Asura_AnimationController_Group *) = 0; // vtable +0x18
    virtual bool HandleMessage(const unsigned int, void *) = 0; // vtable +0x1C
    virtual void UpdateTimers(const float, bool) = 0; // vtable +0x20
    virtual bool AreAllBonesUsingDeltas() const = 0; // vtable +0x24
    virtual bool IsUsingSubsetOfBones() const = 0; // vtable +0x28
    virtual bool IsFinished() const = 0; // vtable +0x2C
    virtual bool IsReadyForDestruction() const = 0; // vtable +0x30
    virtual float GetTimeUntilFinished() const = 0; // vtable +0x34
    const char *GetName() const;
    Asura_Animation *GetAsuraAnimation();
    const Asura_Animation *GetAsuraAnimation() const;
    Asura_AnimationBlend *GetBlendToNextController() const;
    Asura_AnimationBlend *GetBlendToPreviousController() const;
    unsigned int GetControllerHash() const;
    unsigned int GetParentControllerHash() const;
    unsigned int GetPriority() const;
    unsigned int GetControllerFlags() const;
    void SetName(const char *szName) { m_szName = szName; } // match: 0x013DC100
    // match: 0x00B6F950
    void SetAsuraAnimation(Asura_Animation *pxAsuraAnimation) { m_pxAsuraAnimation = pxAsuraAnimation; }
    void SetBlendToNextController(Asura_AnimationBlend *pxController);
    void SetBlendToPreviousController(Asura_AnimationBlend *pxController);
    void SetControllerHash(const unsigned int uHash);
    void SetParentControllerHash(const unsigned int uHash);
    // match: 0x01751580
    void SetPriority(const unsigned int uPriority) { m_uPriority = uPriority; }
    void SetControllerFlags(unsigned int uFlags);
    // match: 0x00B73070
    bool IsActive() const { return (m_uControllerFlags & 1) != 0; }
    void ReplaceBlendToNextController(Asura_AnimationBlend *pxNewBlend);
    void ReplaceBlendToPreviousController(Asura_AnimationBlend *pxNewBlend);
    virtual Asura_AnimationController *Duplicate(Asura_Animation *) const = 0; // vtable +0x38
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const; // vtable +0x3C
    Asura_AnimationBlend *DelinkNextBlend();
protected:
    /* 0x0004 */ const char *m_szName;
    /* 0x0008 */ Asura_Animation *m_pxAsuraAnimation;
    /* 0x000C */ unsigned int m_uControllerHash;
    /* 0x0010 */ unsigned int m_uParentControllerHash;
    /* 0x0014 */ unsigned int m_uControllerFlags;
    /* 0x0018 */ unsigned int m_uPriority;
    /* 0x001C */ Asura_AnimationBlend *m_pxBlendToNextController;
    /* 0x0020 */ Asura_AnimationBlend *m_pxBlendToPreviousController;
    Asura_AnimationController(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority);
private:
    Asura_AnimationController();
    Asura_AnimationController(const Asura_AnimationController &);
    Asura_AnimationController &operator=(const Asura_AnimationController &);
};























// match: 0x00BA72D0
inline void Asura_AnimationController::Activate() { m_uControllerFlags |= 1; }
// match: 0x00BA7320
inline void Asura_AnimationController::Deactivate() { m_uControllerFlags &= ~1; }


























// match: 0x00BA30E0
inline Asura_Animation *Asura_AnimationController::GetAsuraAnimation() { return m_pxAsuraAnimation; }
// match: 0x00BB4E60
inline Asura_AnimationBlend *Asura_AnimationController::GetBlendToNextController() const { return m_pxBlendToNextController; }
// match: 0x00BB4EA0
inline Asura_AnimationBlend *Asura_AnimationController::GetBlendToPreviousController() const { return m_pxBlendToPreviousController; }
// match: 0x00BA3880
inline unsigned int Asura_AnimationController::GetControllerHash() const { return m_uControllerHash; }
// match: 0x00B83ED0
inline unsigned int Asura_AnimationController::GetParentControllerHash() const { return m_uParentControllerHash; }
// match: 0x00BB4EE0
inline unsigned int Asura_AnimationController::GetPriority() const { return m_uPriority; }
// match: 0x00BAEDE0
inline unsigned int Asura_AnimationController::GetControllerFlags() const { return m_uControllerFlags; }
// match: 0x00BA77E0
inline void Asura_AnimationController::SetBlendToNextController(Asura_AnimationBlend *pxController) { m_pxBlendToNextController = pxController; }
// match: 0x00BA7830
inline void Asura_AnimationController::SetBlendToPreviousController(Asura_AnimationBlend *pxController) { m_pxBlendToPreviousController = pxController; }
// match: 0x00B838F0
inline void Asura_AnimationController::SetControllerHash(const unsigned int uHash) { m_uControllerHash = uHash; }
// match: 0x00BB4F20
inline void Asura_AnimationController::SetParentControllerHash(const unsigned int uHash) { m_uParentControllerHash = uHash; }
