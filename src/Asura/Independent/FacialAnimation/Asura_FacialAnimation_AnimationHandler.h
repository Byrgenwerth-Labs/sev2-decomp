#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

class Asura_Animation;
class Asura_AnimationController_Group;
class Asura_Dialogue_Line;
class Asura_FacialAnimation_BoneDataModifier;
class Asura_FacialAnimation_FaceAnimationInstance;
// vtable: 0x019BB314
class Asura_FacialAnimation_AnimationHandler {
public:
    typedef Asura_TemplateHashTree<Asura_FacialAnimation_FaceAnimationInstance> FaceAnimationInstanceContainer;
    virtual ~Asura_FacialAnimation_AnimationHandler(); // vtable +0x00
    virtual void Update(const float) = 0; // vtable +0x04
    bool PlayFaceAnimation(const unsigned int uFaceAnimationHash, bool bLooped);
    bool PlayFaceAnimation(const Asura_Dialogue_Line &xDialogueLine, const int iSoundHandle);
    bool StopFaceAnimation(const unsigned int uFaceAnimationHash);
    void StopAllFaceAnimations();
    void SetExternalEyeData(const float fLeftRight, const float fUpDown, const float fFocus, const float fClose, const float fSquint, const float fBalance);
    void SetManualTimerUpdate(unsigned int uFaceAnimationHash, bool bSet, float fTimer);
    unsigned int GetFaceAnimationHash(const Asura_Dialogue_Line &xLine) const;
    void ZeroWeightsAndBalances();
    void SetActive(const bool bActive);
    bool IsActive() const;
    // match: 0x0175BF50
    void SetLODDistance(const float fFOVScaledDistance) { m_fLODRangeSq = fFOVScaledDistance * fFOVScaledDistance; }
    unsigned int GetFaceHash() const;
    bool IsPlayingFaceAnimation() const;
    unsigned int GetNumPlayingFaceAnimations() const;
    Asura_TemplateHashTree<Asura_FacialAnimation_FaceAnimationInstance> *GetFaceAnimInstanceContainer();
    void DestroyBoneDataModifier();
    bool DestroyAnimationGroup(Asura_Animation &xAnimation);
protected:
    Asura_FacialAnimation_AnimationHandler(const unsigned int uFaceHash, const char *szAnimationGroupName, const unsigned int uAnimationGroupPriority, const unsigned int uParentAnimationGroupHash);
private:
    Asura_FacialAnimation_AnimationHandler();
    Asura_FacialAnimation_AnimationHandler(const Asura_FacialAnimation_AnimationHandler &);
protected:
    virtual void OnActivation(); // vtable +0x08
    virtual void OnDeactivation(); // vtable +0x0C
    Asura_AnimationController_Group *CreateAnimationGroup(Asura_Animation &xAnimation);
    void UpdateAnimation(const float fTimeStep, Asura_Animation &xAnimation);
    bool IsInLODRange(const Asura_Animation &xAnimation);
public:
    typedef Asura_TemplateHashTree_Iterator<Asura_FacialAnimation_FaceAnimationInstance> FaceAnimationInstanceIterator;
    typedef Asura_TemplateHashTree_ConstIterator<Asura_FacialAnimation_FaceAnimationInstance> FaceAnimationInstanceConstIterator;
private:
    /* 0x0004 */ unsigned int m_uFaceHash;
    /* 0x0008 */ Asura_FacialAnimation_BoneDataModifier *m_pxBoneDataModifier;
    /* 0x000C */ const char *m_szAnimationGroupName;
    /* 0x0010 */ unsigned int m_uAnimationGroupHash;
    /* 0x0014 */ unsigned int m_uAnimationGroupPriority;
    /* 0x0018 */ unsigned int m_uParentAnimationGroupHash;
    /* 0x001C */ unsigned int m_uNumMuscleGroupAnimations;
    /* 0x0020 */ float *m_pfMuscleGroupAnimationWeights;
    /* 0x0024 */ float *m_pfMuscleGroupAnimationBalances;
    /* 0x0028 */ float *m_pfAnimationEyeValues;
    /* 0x002C */ bool m_bActive;
    /* 0x0030 */ float m_fExternalEyeLeftRight;
    /* 0x0034 */ float m_fExternalEyeUpDown;
    /* 0x0038 */ float m_fExternalEyeFocus;
    /* 0x003C */ float m_fExternalEyeClose;
    /* 0x0040 */ float m_fExternalEyeSquint;
    /* 0x0044 */ float m_fExternalEyeBalance;
    /* 0x0048 */ float m_fLODRangeSq;
    /* 0x004C */ Asura_TemplateHashTree<Asura_FacialAnimation_FaceAnimationInstance> m_xFaceAnimationInstanceContainer;
    Asura_FacialAnimation_AnimationHandler &operator=(const Asura_FacialAnimation_AnimationHandler &);
};

// guess: Asura_FacialAnimation_FaceAnimationInstance: out-of-line functions in Asura_FacialAnimation_AnimationHandler.cpp (5)
// pdbx: 0x10F4F, 20 bytes
class Asura_FacialAnimation_FaceAnimationInstance {
public:
    Asura_FacialAnimation_FaceAnimationInstance();
private:
    Asura_FacialAnimation_FaceAnimationInstance(const Asura_FacialAnimation_FaceAnimationInstance &);
public:
    void Initialise(const unsigned int uFaceAnimationHash, bool bLooped);
    void Initialise(const unsigned int uFaceAnimationHash, const int iSoundHandle, const unsigned int uSoundHash);
    bool Update(const float fTimeStep, float *pfWeights, float *pfBalances, float *pfEyeValues);
    void SetManualTimerUpdate(bool bSet, float fTimer);
    unsigned int GetFaceAnimationHash() const;
    float GetTimePlayed() const;
private:
    /* 0x0000 */ unsigned int m_uFaceAnimationHash;
    /* 0x0004 */ float m_fTimePlayed;
    /* 0x0008 */ int m_iSoundHandle;
    /* 0x000C */ unsigned int m_uSoundHash;
    /* 0x0010 */ bool m_bManualTimerUpdate;
    /* 0x0011 */ bool m_bLoopedAnim;
    Asura_FacialAnimation_FaceAnimationInstance &operator=(const Asura_FacialAnimation_FaceAnimationInstance &);
};
























// match: 0x01197710
inline bool Asura_FacialAnimation_AnimationHandler::StopFaceAnimation(const unsigned int uFaceAnimationHash) { return m_xFaceAnimationInstanceContainer.DeleteNodeByHash(uFaceAnimationHash); }
