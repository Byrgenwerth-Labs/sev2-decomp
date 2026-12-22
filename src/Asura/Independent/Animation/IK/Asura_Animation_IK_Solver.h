#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

class Asura_Animation;
class Asura_Animation_IK_Chain;
class Asura_Hierarchy_Tween;
class Asura_Vector_3;
// pdbx: 0xAC92, 72 bytes
class Asura_Animation_IK_Solver {
public:
    enum RootBoneLerpState {
        ROOT_BONE_OUT = 0,
        ROOT_BONE_LERP_IN = 1,
        ROOT_BONE_IN = 2,
        ROOT_BONE_LERP_OUT = 3,
    };
    Asura_Animation_IK_Solver();
    ~Asura_Animation_IK_Solver();
    void Shutdown();
    static Asura_Animation_IK_Solver *CreateFromTemplate(unsigned int uTemplate, Asura_Animation *pxAnim);
    void AddChain(Asura_Animation_IK_Chain &xNewChain, unsigned int uChainID);
    void RemoveChain(Asura_Animation_IK_Chain &xChainToRemove);
    void RemoveChain(const unsigned int uChainID);
    void Clear();
    // match: 0x017528A0
    Asura_Animation_IK_Chain *GetFirstChain() const { return m_pxFirstChain; }
    Asura_Animation_IK_Chain *FindChain(const unsigned int uChainID) const;
    void SetLerp(const float fLerp) { m_fLerp = fLerp; } // match: 0x01753030
    float GetLerp() const;
    void Enable() { SetLerp(1.0f); } // match: 0x01752FD0
    void Disable() { SetLerp(0.0f); } // match: 0x01753100
    bool IsActive() const;
    bool SetChainEnabled(const unsigned int uChainID, const bool bEnable);
    bool IsChainActive(const unsigned int uChainID) const;
    void EnableRootBoneShift(float fHeightShift) { m_fRootBoneShift = fHeightShift; } // match: 0x015A5880
    void DisableRootBoneShift() { m_fRootBoneShift = Asura_Maths::LargeFloat; } // match: 0x015A53B0
    void EnableRootBoneMovement(const float fLerpTime);
    void DisableRootBoneMovement(const float fLerpTime);
    // match: 0x0175B150
    void SetRootRootBoneMaxMovement(const float fMaxDist) { m_fRootBoneMaxMovement = fMaxDist; }
    float GetRootRootBoneMaxMovement() const;
    const Asura_Vector_3 &GetRootBoneDisplacement() const;
    void UpdateBones(const Asura_Animation &xAnim, Asura_Hierarchy_Tween &xTweenStore);
    static void AddConsoleVars();
private:
    void UpdateRootBoneLerp();
    static bool Traverse_RemoveFromCollection(unsigned int uChainID, Asura_Animation_IK_Chain **const ppxChain, void *pUserData);
    /* 0x0000 */ Asura_TemplateHashTree<Asura_Animation_IK_Chain *> m_xChainCollection;
    /* 0x0020 */ Asura_Animation_IK_Chain *m_pxFirstChain;
    /* 0x0024 */ Asura_Animation_IK_Solver::RootBoneLerpState m_eRootBoneLerpState;
    /* 0x0028 */ Asura_Vector_3 m_xRootBoneDisplacement;
    /* 0x0034 */ float m_fLerp;
    /* 0x0038 */ float m_fRootBoneShift;
    /* 0x003C */ float m_fRootBoneLerp;
    /* 0x0040 */ float m_fRootBoneLerpTime;
    /* 0x0044 */ float m_fRootBoneMaxMovement;
};
// guess: ChainAndCollection: out-of-line functions in Asura_Animation_IK_Solver.cpp (1)
// pdbx: 0x22A95, 8 bytes
class ChainAndCollection {
public:
    ChainAndCollection(Asura_Animation_IK_Chain *pxChain, Asura_TemplateHashTree<Asura_Animation_IK_Chain *> &xCollection);
    /* 0x0000 */ Asura_Animation_IK_Chain *m_pxChain;
    /* 0x0004 */ Asura_TemplateHashTree<Asura_Animation_IK_Chain *> &m_xCollection;
};



























// match: 0x00B81F10
inline bool Asura_Animation_IK_Solver::IsActive() const { return m_fLerp > 0.0f; }











// match: 0x00B81F80
inline const Asura_Vector_3 &Asura_Animation_IK_Solver::GetRootBoneDisplacement() const { return m_xRootBoneDisplacement; }
