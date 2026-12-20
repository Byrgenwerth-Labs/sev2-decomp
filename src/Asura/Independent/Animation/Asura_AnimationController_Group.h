#pragma once

#include "Animation/Asura_AnimationController.h"

class Asura_Animation;
class Asura_AnimationBlend;
class Asura_Bounding_Box;
class Asura_Hierarchy_Skin;
class Asura_Hierarchy_Tween;
class Asura_Quat;
class Asura_Vector_3;

// pdbx: 0x61CA, 56 bytes, vtable 0x019214B8
class Asura_AnimationController_Group : public Asura_AnimationController {
public:
    Asura_AnimationController_Group(const unsigned int uControllerHash, const unsigned int uInitialFlags, const unsigned int uPriority, Asura_AnimationController_Group *pxParentGroup);
private:
    Asura_AnimationController_Group();
    Asura_AnimationController_Group(const Asura_AnimationController_Group &);
public:
    virtual ~Asura_AnimationController_Group();
    bool AddChildController(Asura_AnimationController &xController, Asura_AnimationBlend *pxBlend);
    bool DestroyChildController(Asura_AnimationController *pxController);
    bool DestroyChildControllers(bool (__cdecl *pfnShouldDeleteCallback)(const Asura_AnimationController *));
    bool DestroyAllChildControllers();
    // match: 0x014DEC50
    Asura_AnimationController *GetFirstChildController() const { return m_pxFirstChildController; }
    void CloneTweenStore(const Asura_AnimationController_Group &xGroup);
    virtual void Deactivate();
    virtual int GetFlagsForLastFrame() const;
    virtual unsigned int TweenBoneData(const Asura_Hierarchy_Skin &xSkin, const unsigned int uFirstBone, const unsigned int uLODLastBone, const unsigned int uRealLastBone, const float fWeight, const bool bDeltasUseBlends, Asura_AnimationController_Group *pxParentGroup);
    virtual unsigned int TweenBoundingBox(Asura_Bounding_Box &xBB);
    virtual unsigned int TweenVelocity(const Asura_Hierarchy_Skin &xSkin, const float fWeight, const bool bDeltasUseBlends, const bool bSlerpVelocity, Asura_AnimationController_Group *pxParentGroup);
    virtual bool HandleMessage(const unsigned int uType, void *pvUserData);
    virtual void UpdateTimers(const float fTimeStep, bool bIgnoreTimerFrameStamp);
    virtual bool AreAllBonesUsingDeltas() const;
    virtual bool IsUsingSubsetOfBones() const;
    virtual bool IsFinished() const;
    virtual bool IsReadyForDestruction() const;
    virtual float GetTimeUntilFinished() const;
    bool SetBlendWeights(const float *pfWeights, const unsigned int uNumWeights);
    bool SetControllerWeights(const float *pfWeights, const unsigned int uNumControllers);
    void SetDeltasUseBlends(const bool);
    bool GetDeltasUseBlends() const;
    bool GetVelocity(Asura_Vector_3 &xOutput) const;
    bool GetAngularVelocity(Asura_Vector_3 &xOutputAxis, float &fOutputAngle) const;
    bool GetMovementOffset(Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat) const;
    void GetCachedVelocity(Asura_Vector_3 &) const;
    void GetCachedAngularVelocity(Asura_Vector_3 &, float &) const;
    void GetCachedMovementOffset(Asura_Vector_3 *, Asura_Quat *) const;
    unsigned int GetNumChildBlends() const;
    unsigned int GetNumChildControllers() const;
    Asura_Hierarchy_Tween &GetTweenStore();
    const Asura_Hierarchy_Tween &GetTweenStore() const;
    virtual Asura_AnimationController *Duplicate(Asura_Animation *pxDestAnimation) const;
    virtual void PrintDebugInfo(unsigned int &uRow, unsigned int &uCol, float &fAlpha, const Asura_AnimationController_Group *pxParentGroup, const char *szFilename) const;
    unsigned int GetFrameNumberStamp() const;
protected:
    union {
        /* 0x0024 */ unsigned int m_uGroupFlags;
        struct {
            /* 0x0024:0 */ unsigned int m_uNumChildControllers : 16;
            /* 0x0024:16 */ unsigned int m_bIsUsingSubsetOfBones : 1;
            /* 0x0024:17 */ unsigned int m_bDeltasUseBlends : 1;
            /* 0x0024:18 */ unsigned int m_bNeedsToDeleteTweenStore : 1;
        };
    };
    /* 0x0028 */ Asura_Hierarchy_Tween *m_pxTweenStore;
    /* 0x002C */ Asura_AnimationController *m_pxFirstChildController;
    /* 0x0030 */ Asura_AnimationController *m_pxLastChildController;
    /* 0x0034 */ unsigned int m_uFrameNumberStamp;
private:
    Asura_AnimationController_Group &operator=(const Asura_AnimationController_Group &);
};
