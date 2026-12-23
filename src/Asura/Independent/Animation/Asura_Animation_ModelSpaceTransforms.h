#pragma once
#include "Animation/Asura_Hierarchy.h"
class Asura_AMatrix4x4;
class Asura_Animation;
class Asura_Hierarchy_Skin;

// pdbx: 0x6CE1, 140 bytes
class Asura_Animation_ModelSpaceTransforms {
public:
    Asura_Animation_ModelSpaceTransforms();
    Asura_Animation_ModelSpaceTransforms(const Asura_Animation_ModelSpaceTransforms &xOther);
    ~Asura_Animation_ModelSpaceTransforms();
    Asura_Animation_ModelSpaceTransforms &operator=(const Asura_Animation_ModelSpaceTransforms &xOther);
    void Update(const Asura_Animation *pxAnim);
    const Asura_AMatrix4x4 *GetBoneTransformArray() const;
    const Asura_AMatrix4x4 &GetBoneTransform(const unsigned int uBone) const;
    // match: 0x01533FB0
    const Asura_AMatrix4x4 &GetBaseTransform() const { return m_xBaseTransform; }
    const Asura_AMatrix4x4 &GetInverseBaseTransform() const;
    void CalculateRestPoseSpaceTransforms(const Asura_Hierarchy_Skin &xSkin, Asura_AMatrix4x4 *pxOutputTransforms) const;
protected: friend class Asura_Animation;
    /* 0x0000 */ Asura_AMatrix4x4 m_xBaseTransform;
    /* 0x0040 */ Asura_AMatrix4x4 m_xInverseBaseTransform;
    /* 0x0080 */ unsigned int m_uMaxBones;
    /* 0x0084 */ Asura_AMatrix4x4 *m_pxBoneTransforms;
    /* 0x0088 */ unsigned int m_uModelSpaceUpdateStamp;
};















// match: 0x00B81AC0
inline const Asura_AMatrix4x4 &Asura_Animation_ModelSpaceTransforms::GetBoneTransform(const unsigned int uBone) const { return m_pxBoneTransforms[uBone]; }
// match: 0x00B81B10
inline const Asura_AMatrix4x4 &Asura_Animation_ModelSpaceTransforms::GetInverseBaseTransform() const { return m_xInverseBaseTransform; }
