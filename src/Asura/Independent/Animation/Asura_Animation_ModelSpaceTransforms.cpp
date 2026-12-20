#include "Animation/Asura_Animation_ModelSpaceTransforms.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"




























// match: 0x00B894F0
Asura_Animation_ModelSpaceTransforms::Asura_Animation_ModelSpaceTransforms() : m_xBaseTransform(Asura_Maths::IdentityAMatrix4x4), m_xInverseBaseTransform(Asura_Maths::IdentityAMatrix4x4), m_uMaxBones(0), m_pxBoneTransforms(NULL), m_uModelSpaceUpdateStamp(0)
{
}
// match: 0x00B89650
Asura_Animation_ModelSpaceTransforms::Asura_Animation_ModelSpaceTransforms(const Asura_Animation_ModelSpaceTransforms &xOther)
    : m_xBaseTransform(xOther.m_xBaseTransform)
    , m_xInverseBaseTransform(xOther.m_xInverseBaseTransform)
    , m_uMaxBones(xOther.m_uMaxBones)
    , m_pxBoneTransforms(NULL)
    , m_uModelSpaceUpdateStamp(0)
{

    if (m_uMaxBones > 0) {
        const unsigned int uAllocSize = m_uMaxBones * sizeof(Asura_AMatrix4x4);

        m_pxBoneTransforms = static_cast<Asura_AMatrix4x4 *>(Asura_AllocateAlign(uAllocSize, ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));

        for (unsigned int u = 0; u < m_uMaxBones; ++u) {
            m_pxBoneTransforms[u] = xOther.m_pxBoneTransforms[u];
        }
    }
}

// match: 0x00B89850
Asura_Animation_ModelSpaceTransforms::~Asura_Animation_ModelSpaceTransforms()
{
    Asura_DeallocateAlign(m_pxBoneTransforms, __FILE__, __LINE__);
}
// match: 0x00B898C0
Asura_Animation_ModelSpaceTransforms &Asura_Animation_ModelSpaceTransforms::operator=(const Asura_Animation_ModelSpaceTransforms &xOther)
{

    Asura_DeallocateAlign(m_pxBoneTransforms, __FILE__, __LINE__);

    m_xBaseTransform = xOther.m_xBaseTransform;
    m_xInverseBaseTransform = xOther.m_xInverseBaseTransform;
    m_uMaxBones = xOther.m_uMaxBones;
    m_uModelSpaceUpdateStamp = 0;



    if (m_uMaxBones > 0) {
        const unsigned int uAllocSize = m_uMaxBones * sizeof(Asura_AMatrix4x4);


        m_pxBoneTransforms = static_cast<Asura_AMatrix4x4 *>(Asura_AllocateAlign(uAllocSize, ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));

        for (unsigned int u = 0; u < m_uMaxBones; ++u) {
            m_pxBoneTransforms[u] = xOther.m_pxBoneTransforms[u];
        }
    } else {
        m_pxBoneTransforms = NULL;
    }

    return *this;
}


// match: 0x00B89A40
void Asura_Animation_ModelSpaceTransforms::Update(const Asura_Animation *pxAnim)
{
    const Asura_Hierarchy_Skin *pxSkin = pxAnim->GetSkin(0);
    if (pxSkin == NULL) {
        return;
    }

    const unsigned int uNumberOfBones = pxSkin->NumberOfBones;

    pxAnim->m_xControllerData.UpdateBones(pxAnim, Asura_Animation_ControllerData::ASURA_ANIMATION_USE_NORMAL_LOD);

    const Asura_Hierarchy_Tween *pxTweenStorage = pxAnim->GetTweenStore();





    if (pxTweenStorage == NULL) {
        ASURA_ASSERT(pxTweenStorage, "Code Error - no tween store");
        return;
    }


    if (!pxTweenStorage->IsBoneDataValid(0)) {
        ASURA_ASSERT(0, "Code Error - bone zero data not valid");
        return;
    }

    if (!pxTweenStorage->IsPositionDataInWorldspace()) {
        m_xBaseTransform = Asura_AMatrix4x4(pxAnim->GetOrientation(), pxAnim->GetPosition());

        Asura_AMatrix4x4 xBoneZero;
        pxTweenStorage->GetBoneData(0).GetTransform(xBoneZero);

        m_xBaseTransform.Apply(xBoneZero, m_xBaseTransform);
    } else {
        pxTweenStorage->GetBoneData(0).GetTransform(m_xBaseTransform);
    }

    m_xBaseTransform.InvertOrthogonal(m_xInverseBaseTransform);

    if (pxAnim->m_xControllerData.GetBonesUpdateStamp() != m_uModelSpaceUpdateStamp) {
        if (uNumberOfBones > m_uMaxBones) {
            const unsigned int uAllocSize = uNumberOfBones * sizeof(Asura_AMatrix4x4);























            Asura_DeallocateAlign(m_pxBoneTransforms, __FILE__, __LINE__);
            m_pxBoneTransforms = static_cast<Asura_AMatrix4x4 *>(Asura_AllocateAlign(uAllocSize, ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0));
            m_uMaxBones = uNumberOfBones;
        }

        m_uModelSpaceUpdateStamp = pxAnim->m_xControllerData.GetBonesUpdateStamp();

        Asura_AMatrix4x4 *pxBoneTransforms = m_pxBoneTransforms;

        pxBoneTransforms[0].Identity();

        if (pxTweenStorage->IsPositionDataInWorldspace()) {
            for (unsigned int u = 1; u < uNumberOfBones; ++u) {
                pxTweenStorage->GetBoneData(u).GetTransform(pxBoneTransforms[u]);
                m_xInverseBaseTransform.Apply(pxBoneTransforms[u], pxBoneTransforms[u]);
            }
        } else {
            const int *piBoneParents = pxSkin->ParentBone;

            for (unsigned int u = 1; u < uNumberOfBones; ++u) {
                const int iParentIndex = piBoneParents[u];

                Asura_AMatrix4x4 xParent;
                pxTweenStorage->GetBoneData(u).GetTransform(xParent);

                pxBoneTransforms[iParentIndex].Apply(xParent, pxBoneTransforms[u]);
            }
        }
    }
}

// match: 0x00B8AD50
void Asura_Animation_ModelSpaceTransforms::CalculateRestPoseSpaceTransforms(const Asura_Hierarchy_Skin &xSkin, Asura_AMatrix4x4 *pxOutputTransforms) const
{
    const Asura_AMatrix4x4 *pxBoneRestPoseInverseTransforms = xSkin.m_pxBoneRestPoseInverseTransforms;
    for (int i = 0; i < xSkin.NumberOfBones; ++i) {
        m_pxBoneTransforms[i].Apply(pxBoneRestPoseInverseTransforms[i], pxOutputTransforms[i]);
    }
}
