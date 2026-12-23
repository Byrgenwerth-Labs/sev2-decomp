#pragma once

#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData.h"

class Asura_AVector3;
class Asura_Animation;
class Asura_AnimationController_Animation;
class Asura_ClientEntity_PhysicalObject;
class Asura_Hierarchy_Anim;
class Asura_Hierarchy_Skin;
class Asura_Quat;
class Axon_Gamescene_AnimTemplate;
class Axon_Gamescene_AnimTemplate_Entry;

// vtable: 0x01953B98
class Asura_MoveData_Animation : public Asura_MoveData {
public:
    Asura_MoveData_Animation(const unsigned int uAnimHash, const unsigned int uFlags, const unsigned int uPriority, const unsigned int uControllerGroupHash);
private:
    Asura_MoveData_Animation();
    Asura_MoveData_Animation(const Asura_MoveData_Animation &);
public:



































    // match: 0x00E48EE0
    virtual ~Asura_MoveData_Animation() {}
    virtual void Reset();
    virtual bool Start(const bool bLoopAtEnd, Asura_Animation &xAnimation); // vtable +0x08
    virtual bool Update(const float fTimeStep); // vtable +0x0C
    virtual void Finish(); // vtable +0x10
    virtual void StopLoopedAnims(); // vtable +0x14
    virtual bool CalculateMovementOffset(const float fParametricTimer, Asura_AVector3 *pxPosition, Asura_Quat *pxOrientation) const; // vtable +0x18
    virtual bool CalculateVelocity(const float fParametricTimer, Asura_AVector3 &xVelocity) const; // vtable +0x1C
    virtual bool CalculateAngularVelocity(const float fParametricTimer, Asura_AVector3 &xAxis, float &fAngle) const; // vtable +0x20




    // match: 0x00E5CFA0
    bool CalculateMovementOffset(Asura_AVector3 *pxPosition, Asura_Quat *pxOrientation) const { return CalculateMovementOffset(GetParametricTimer(), pxPosition, pxOrientation); }
    // match: 0x00E5D030
    bool CalculateVelocity(Asura_AVector3 &xVelocity) const { return CalculateVelocity(GetParametricTimer(), xVelocity); }
    // match: 0x00E58870
    bool CalculateAngularVelocity(Asura_AVector3 &xAxis, float &fAngle) const { return CalculateAngularVelocity(GetParametricTimer(), xAxis, fAngle); }
    // match: 0x00E48D90
    virtual unsigned int GetAnimationControllerHash() const { return m_uControllerAnimationHash; } // vtable +0x24
    virtual const Asura_AnimationController_Animation *GetAnimationController() const; // vtable +0x2C
    virtual Asura_AnimationController_Animation *GetAnimationController(); // vtable +0x28
    virtual float GetAnimationDuration() const; // vtable +0x30
    virtual const Asura_Hierarchy_Anim *GetHierarchyAnim() const; // vtable +0x34
    const Asura_Hierarchy_Skin *GetHierarchySkin() const;

    // match: 0x00E48DD0
    virtual void SetAnimHash(const unsigned int uHash) { m_uAnimHash = uHash; } // vtable +0x38
    void SetAnimFlags(const unsigned int uFlagsToSet) { m_uAnimFlags |= uFlagsToSet; } // match: 0x0159F8E0
    void ClearAnimFlags(const unsigned int uFlagsToClear) { m_uAnimFlags &= ~uFlagsToClear; } // match: 0x015A0560
    void SetAnimPriority(const unsigned int uPriority) { m_uAnimPriority = uPriority; } // match: 0x0159FA20
    void SetControllerGroupHash(const unsigned int uHash) { m_uControllerGroupHash = uHash; } // match: 0x0159FB60
    // match: 0x01538690
    void SetLeaveAnimAtEnd(const bool bValue) { m_bLeaveAnimAtEnd = bValue; }
    void SetWaitForCompletion(const bool bValue) { m_bWaitForCompletion = bValue; } // match: 0x0159FDD0
    void SetDontCalculateVelocity(const bool bValue) { m_bDontCalculateVelocity = bValue; } // match: 0x0159FF20
    void SetDontCalculateAngularVelocity(const bool bValue) { m_bDontCalculateAngularVelocity = bValue; } // match: 0x015A0070
    void SetTweenData(const float fTweenInDuration, const float fTweenOutDuration, const bool bAnimatedTween);
    void SetParametricTimes(const float fStartTime, const float fEndTime);
    // match: 0x015BBBF0
    void RequestAnimationDuration(const float fAnimDuration) { m_fRequestAnimDuration = fAnimDuration; }
    // match: 0x00E48E20
    virtual bool HasValidAnimation() const { return m_uAnimHash != ASURA_HASH_ID_UNSET; } // vtable +0x3C
    bool IsLooped() const;
    bool IsWaitingForCompletion() const;
    bool GetLeaveAnimAtEnd() const { return m_bLeaveAnimAtEnd; } // match: 0x0159F0D0
    bool GetUseAnimatedTween() const { return m_bAnimatedTween; } // match: 0x0159F490
    unsigned int GetAnimPriority() const;
    virtual float GetParametricTimer() const; // vtable +0x40
    float GetTweenInDuration() const { return m_fTweenInDuration; } // match: 0x0159F620
    float GetTweenOutDuration() const { return m_fTweenOutDuration; } // match: 0x0159F120
    unsigned int GetAnimHash() const { return m_uAnimHash; } // match: 0x015A8020
    unsigned int GetControllerGroupHash() const;
    float GetRequestAnimationDuration() const;
    virtual void UpdateTweenData(); // vtable +0x44
protected:
    /* 0x000C */ unsigned int m_uAnimHash;
    /* 0x0010 */ unsigned int m_uAnimFlags;
    /* 0x0014 */ unsigned int m_uAnimPriority;
    /* 0x0018 */ unsigned int m_uControllerGroupHash;
    /* 0x001C */ Asura_Animation *m_pxAnimation;
    /* 0x0020 */ unsigned int m_uControllerAnimationHash;
    /* 0x0024 */ float m_fTweenInDuration;
    /* 0x0028 */ float m_fTweenOutDuration;
    /* 0x002C */ float m_fParametricStartTime;
    /* 0x0030 */ float m_fParametricEndTime;
    /* 0x0034 */ float m_fRequestAnimDuration;
    union {
        /* 0x0038 */ unsigned int m_uFlags;
        struct {
            /* 0x0038:0 */ unsigned int m_bAnimatedTween : 1;
            /* 0x0038:1 */ unsigned int m_bWaitForCompletion : 1;
            /* 0x0038:2 */ unsigned int m_bLeaveAnimAtEnd : 1;
            /* 0x0038:3 */ unsigned int m_bDontCalculateVelocity : 1;
            /* 0x0038:4 */ unsigned int m_bDontCalculateAngularVelocity : 1;
        };
    };
public:
    typedef Asura_MoveData PARENT;
private:
    Asura_MoveData_Animation &operator=(const Asura_MoveData_Animation &);
};




























// match: 0x0159F660
inline void Asura_MoveData_Animation::SetTweenData(const float fTweenInDuration, const float fTweenOutDuration, const bool bAnimatedTween)
{
    m_fTweenInDuration = fTweenInDuration;
    m_fTweenOutDuration = fTweenOutDuration;
    m_bAnimatedTween = bAnimatedTween;
}
// match: 0x015A02D0
inline void Asura_MoveData_Animation::SetParametricTimes(const float fStartTime, const float fEndTime)
{
    m_fParametricStartTime = fStartTime;
    m_fParametricEndTime = fEndTime;
}












// vtable: 0x01953FC8
class Asura_MoveData_GS2AnimationTemplate : public Asura_MoveData_Animation {
public:
    Asura_MoveData_GS2AnimationTemplate(Asura_ClientEntity_PhysicalObject &xOwner, const unsigned int uAnimTemplateUniqueID, const unsigned int uPriority, const unsigned int uControllerGroupHash);
private:
    Asura_MoveData_GS2AnimationTemplate();
    Asura_MoveData_GS2AnimationTemplate(const Asura_MoveData_GS2AnimationTemplate &);
public:
    virtual void Reset();
    virtual bool Start(const bool bLoopAtEnd, Asura_Animation &xAnimation);
    virtual bool Update(const float fTimeStep);
    virtual void StopLoopedAnims();
    virtual bool CalculateMovementOffset(const float fParametricTimer, Asura_AVector3 *pxPosition, Asura_Quat *pxOrientation) const;
    virtual bool CalculateVelocity(const float fParametricTimer, Asura_AVector3 &xVelocity) const;
    virtual bool CalculateAngularVelocity(const float fParametricTimer, Asura_AVector3 &xAxis, float &fAngle) const;
    virtual float GetAnimationDuration() const;
    // match: 0x00E4ABE0
    virtual void SetAnimHash(const unsigned int uHash) { ASURA_ASSERT(false, "SetAnimHash - not applicable to Asura_MoveData_GS2AnimationTemplate"); }
    virtual float GetParametricTimer() const;
    // match: 0x015386F0
    void SetTemplateTime(const float fTime) { m_fTemplateTime = fTime; }
    // match: 0x01538C60
    const Axon_Gamescene_AnimTemplate_Entry *GetCurrentEntry() const { return m_pxCurrentEntry; }
private:
    bool PlayAnimForEntry(const Axon_Gamescene_AnimTemplate_Entry &xEntry, const float fTimeRemainder, Asura_Animation &xAnimation);
    /* 0x003C */ Asura_ClientEntity_PhysicalObject &m_xOwner;
    /* 0x0040 */ Axon_Gamescene_AnimTemplate *m_pxAnimTemplate;
    /* 0x0044 */ Asura_MetaTag_Query m_xMetaTagContext;
    /* 0x00C8 */ const Axon_Gamescene_AnimTemplate_Entry *m_pxCurrentEntry;
    /* 0x00CC */ float m_fTemplateDuration;
    /* 0x00D0 */ float m_fTemplateTime;
    Asura_MoveData_GS2AnimationTemplate &operator=(const Asura_MoveData_GS2AnimationTemplate &);
public:
    typedef Asura_MoveData_Animation PARENT;
};
