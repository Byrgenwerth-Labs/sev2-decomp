#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Hash.h"
#include "FacialAnimation/Asura_FacialAnimation_MuscleGroup.h"

// data: 0x019BB748
const unsigned int Asura_FacialAnimation_Face::s_uChunkVersion = 3;
































































// match: 0x013DBAC0
Asura_FacialAnimation_Face::Asura_FacialAnimation_Face()
    : m_uNumMuscleGroups(0), m_pxMuscleGroups(NULL), m_uNumEyeBones(0), m_pxEyeBones(NULL)
{
    m_xEyeValues.SetDefaults();
}













// match: 0x013DBB50
Asura_FacialAnimation_Face::Asura_FacialAnimation_Face(const unsigned int uHash, Asura_Chunk_Stream &xStream)
    : m_pxMuscleGroups(NULL), m_uNumEyeBones(0), m_pxEyeBones(NULL)
{
    ReadFromChunkStream(xStream);
}










// match: 0x013DBBD0
Asura_FacialAnimation_Face::~Asura_FacialAnimation_Face()
{
    delete[] m_pxMuscleGroups;
    delete[] m_pxEyeBones;
}













// match: 0x013DBC60
Asura_AnimationController_Group *Asura_FacialAnimation_Face::CreateAnimationGroup(const char *szGroupName, const unsigned int uGroupPriority, const unsigned int uParentGroupHash, Asura_Animation &xAnimation) const
{
    const unsigned int uGroupFlags = 1;
    Asura_AnimationBlend *pxNewBlend = new Asura_AnimationBlend(1.0f);
    Asura_AnimationController_Group *pxParentGroup = (uParentGroupHash == 0) ? NULL : xAnimation.GetControllerGroupFromHash(uParentGroupHash);
    Asura_AnimationController_Group *pxNewGroup = xAnimation.CreateControllerGroup(Asura_GetHashID(szGroupName), uGroupFlags, uGroupPriority, pxNewBlend, pxParentGroup);









    if (pxNewGroup == NULL) {
        ASURA_ASSERT(false, "Failed to create animation-group for facial-animation.");
        return NULL;
    } else {
        pxNewGroup->SetName(szGroupName);

        const Asura_FacialAnimation_MuscleGroup *pxMuscleGroup = m_pxMuscleGroups;
        const char *szEmptyAnimation = "EmptyFacialAnimation";
        const unsigned int uEmptyAnimationHash = 0xA26F39CB;
        const unsigned int uAnimationFlags = 0x80001;
        unsigned int uAnimationPriority = 32768;

        Asura_AnimationController_Animation *pxAnimationController = xAnimation.CreateControllerAnimation(uEmptyAnimationHash, uAnimationFlags, uAnimationPriority, 0, NULL, pxNewGroup);












        if (pxAnimationController == NULL) {
            ASURA_ASSERT(false, "Failed to create animation-controller for empty-animation.");
        } else {
            pxAnimationController->SetName(szEmptyAnimation);
            pxAnimationController->SetEmptyAnimationAsDelta();

            for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u, ++pxMuscleGroup) {
                const unsigned int uNumAnimations = pxMuscleGroup->GetNumAnimations();
                for (unsigned int v = 0; v < uNumAnimations; ++v) {
                    const unsigned int uMGAnimHash = pxMuscleGroup->GetAnimationHash(v);









                    Asura_AnimationBlend *pxMGBlend = new Asura_AnimationBlend(0.0f);
                    Asura_AnimationController_Animation *pxMGAnim = xAnimation.CreateControllerAnimation(uAnimationFlags, uAnimationPriority, uMGAnimHash, pxMGBlend, pxNewGroup);
                    if (pxMGAnim != NULL) {
                        pxMGAnim->Play();
                        pxMGAnim->Pause();
                    }
                }
            }
        }

        return pxNewGroup;
    }
}












// match: 0x013DC150
Asura_FacialAnimation_MuscleGroup *Asura_FacialAnimation_Face::CreateMuscleGroups(const unsigned int uNumMuscleGroups)
{
    delete[] m_pxMuscleGroups;

    m_pxMuscleGroups = new Asura_FacialAnimation_MuscleGroup[uNumMuscleGroups];
    m_uNumMuscleGroups = uNumMuscleGroups;

    return m_pxMuscleGroups;
}













// match: 0x013DC280
unsigned int Asura_FacialAnimation_Face::UpdateAnimation(const float *pfMuscleGroupWeights, const float *pfMuscleGroupBalances, Asura_Animation &xAnimation, Asura_AnimationController_Group &xGroup) const
{
    if (pfMuscleGroupWeights == NULL) {

        ASURA_ASSERT(false, "NULL pfMuscleGroupWeights");
        return 0;
    }

    if (pfMuscleGroupBalances == NULL) {

        ASURA_ASSERT(false, "NULL pfMuscleGroupBalances");
        return 0;
    }

    if (m_pxMuscleGroups == NULL) {

        ASURA_ASSERT(false, "NULL m_pxMuscleGroups");
        return 0;
    }

    const Asura_FacialAnimation_MuscleGroup *pxMuscleGroup = m_pxMuscleGroups;
    unsigned int uNumAnimations = 0;

    for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u, ++pxMuscleGroup) {
        uNumAnimations += pxMuscleGroup->UpdateAnimation(*pfMuscleGroupWeights, *pfMuscleGroupBalances, xAnimation, xGroup);
        ++pfMuscleGroupWeights;
        ++pfMuscleGroupBalances;
    }

    return uNumAnimations;
}














// match: 0x013DC4B0
unsigned int Asura_FacialAnimation_Face::CalculateTotalNumMuscleGroupAnimations() const
{
    const Asura_FacialAnimation_MuscleGroup *pxMuscleGroup = m_pxMuscleGroups;
    unsigned int uTotalNumAnimations = 0;

    for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u, ++pxMuscleGroup) {
        const unsigned int uNumAnimations = pxMuscleGroup->GetNumAnimations();
        uTotalNumAnimations += uNumAnimations;
    }

    return uTotalNumAnimations;
}















// match: 0x013DC560
void Asura_FacialAnimation_Face::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1: {
        xStream >> m_uNumMuscleGroups;
        CreateMuscleGroups(m_uNumMuscleGroups);
        for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u) {
            m_pxMuscleGroups[u].ReadFromChunkStream(xStream);
        }
        m_xEyeValues.SetDefaults();
        break;
    }
    case 2: {











        ASURA_ASSERT(0, "Version not supported");
        xStream >> m_uNumMuscleGroups;
        CreateMuscleGroups(m_uNumMuscleGroups);
        for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u) {
            m_pxMuscleGroups[u].ReadFromChunkStream(xStream);
        }
        xStream.Skip(88);
        m_xEyeValues.SetDefaults();
        break;
    }
    case 3: {
        xStream >> m_uNumMuscleGroups;
        CreateMuscleGroups(m_uNumMuscleGroups);
        for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u) {
            m_pxMuscleGroups[u].ReadFromChunkStream(xStream);
        }
        xStream >> m_xEyeValues.m_fInLimit;
        xStream >> m_xEyeValues.m_fOutLimit;
        xStream >> m_xEyeValues.m_fUpLimit;
        xStream >> m_xEyeValues.m_fDownLimit;
        xStream >> m_xEyeValues.m_fUpSideLimit;
        xStream >> m_xEyeValues.m_fDownSideLimit;
        xStream >> m_xEyeValues.m_fLeftRightScale;
        xStream >> m_xEyeValues.m_fUpDownScale;

        xStream >> m_uNumEyeBones;












        m_pxEyeBones = (m_uNumEyeBones != 0) ? new Asura_FacialAnimation_Face_EyeBone[m_uNumEyeBones] : NULL;
        for (unsigned int i = 0; i < m_uNumEyeBones; ++i) {
            xStream >> m_pxEyeBones[i].m_iBoneIndex;
            xStream >> m_pxEyeBones[i].m_fRotSquint;
            xStream >> m_pxEyeBones[i].m_fRotClose;
            xStream >> m_pxEyeBones[i].m_fAngMin;
            xStream >> m_pxEyeBones[i].m_fAngMax;
            xStream >> m_pxEyeBones[i].m_uFlags;
        }
        break;
    }
    default: {




        ASURA_ASSERTF(false, "Unexpected chunk-version %d", uVersion);
    } break;
    }
}











// match: 0x013DCA80
void Asura_FacialAnimation_Face::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_uNumMuscleGroups;
    for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u) {
        m_pxMuscleGroups[u].WriteToChunkStream(xStream);
    }

    xStream << m_xEyeValues.m_fInLimit;
    xStream << m_xEyeValues.m_fOutLimit;
    xStream << m_xEyeValues.m_fUpLimit;
    xStream << m_xEyeValues.m_fDownLimit;
    xStream << m_xEyeValues.m_fUpSideLimit;
    xStream << m_xEyeValues.m_fDownSideLimit;
    xStream << m_xEyeValues.m_fLeftRightScale;
    xStream << m_xEyeValues.m_fUpDownScale;

    xStream << m_uNumEyeBones;
    for (unsigned int i = 0; i < m_uNumEyeBones; ++i) {
        xStream << m_pxEyeBones[i].m_iBoneIndex;
        xStream << m_pxEyeBones[i].m_fRotSquint;
        xStream << m_pxEyeBones[i].m_fRotClose;
        xStream << m_pxEyeBones[i].m_fAngMin;
        xStream << m_pxEyeBones[i].m_fAngMax;
        Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_pxEyeBones[i].m_uFlags);
        xFlagsBitfield.Add(m_pxEyeBones[i].m_bEye, 1);
        xFlagsBitfield.Add(m_pxEyeBones[i].m_bRight, 1);
        xStream << xFlagsBitfield;
    }
}








// match: 0x013DCD90
const Asura_FacialAnimation_Face_EyeBone *Asura_FacialAnimation_Face::GetEyeBone(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex<m_uNumEyeBones, "");
    return &m_pxEyeBones[uIndex];
}



























// match: 0x013DCE50
void Asura_FacialAnimation_Face_EyeValues::SetDefaults()
{
    m_fInLimit = Asura_Maths::DegToRad(31.0f);
    m_fOutLimit = Asura_Maths::DegToRad(40.0f);
    m_fUpLimit = Asura_Maths::DegToRad(24.0f);
    m_fDownLimit = Asura_Maths::DegToRad(28.0f);
    m_fUpSideLimit = Asura_Maths::DegToRad(12.0f);
    m_fLeftRightScale = Asura_Maths::Max(m_fInLimit, m_fOutLimit);
    m_fUpDownScale = Asura_Maths::Max(m_fUpLimit, m_fDownLimit);
}
