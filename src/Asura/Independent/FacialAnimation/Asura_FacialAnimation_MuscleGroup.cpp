#include "FacialAnimation/Asura_FacialAnimation_MuscleGroup.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"

// data: 0x019BBA04
const unsigned int Asura_FacialAnimation_MuscleGroup::s_uChunkVersion = 1u;


































































// match: 0x013DDDD0
Asura_FacialAnimation_MuscleGroup::Asura_FacialAnimation_MuscleGroup()
    : m_eControlType(CT_SINGLE), m_uNumAnimations(0u)
{
}










// match: 0x013DDE20
Asura_FacialAnimation_MuscleGroup::Asura_FacialAnimation_MuscleGroup(Asura_Chunk_Stream &xStream)
{
    ReadFromChunkStream(xStream);
}











// match: 0x013DDE80
Asura_FacialAnimation_MuscleGroup::Asura_FacialAnimation_MuscleGroup(const unsigned int uHash, Asura_Chunk_Stream &xStream)
{
    ReadFromChunkStream(xStream);
}













// match: 0x013DDEE0
unsigned int Asura_FacialAnimation_MuscleGroup::UpdateAnimation(const float fWeight, const float fBalance, Asura_Animation &xAnimation, Asura_AnimationController_Group &xGroup) const
{
    Asura_AnimationController_Animation *pxAnimation = xAnimation.GetControllerAnimationFromHash(m_auAnimationHashes[0]);


    if (pxAnimation == NULL) {

        ASURA_ASSERT(false, "Mismatch between the muscle-groups and animations for this face.");
        return 0u;

    } else {

        Asura_AnimationBlend *pxPreviousBlend = pxAnimation->GetBlendToPreviousController();

        if (pxPreviousBlend == NULL) {

            ASURA_ASSERT(false, "All animations should have a previous blend - something's gone wrong.");
            return 0u;

        } else {


            switch (m_eControlType) {

            case CT_SINGLE:
            {
                pxPreviousBlend->SetWeight(fWeight);
                return 1u;
            }

            case CT_SINGLE_PAIR:
            {

                Asura_AnimationBlend *pxNextBlend = pxAnimation->GetBlendToNextController();

                if (fWeight == 0.0f) {

                    pxPreviousBlend->SetWeight(0.0f);
                    pxNextBlend->SetWeight(0.0f);
                } else if (fWeight < 0.0f) {


                    pxPreviousBlend->SetWeight(-fWeight);
                    pxNextBlend->SetWeight(0.0f);
                } else {


                    pxPreviousBlend->SetWeight(0.0f);
                    pxNextBlend->SetWeight(fWeight);
                }
                return 2u;
            }

            case CT_BALANCE:
            {
                pxPreviousBlend->SetWeight(fWeight);

                if (fWeight > 0.0f) {

                    const float fParametric = (fBalance + 1.0f) * 0.5f;

                    pxAnimation->SetParametricTimer(fParametric, true);
                }
                return 1u;
            }

            case CT_BALANCE_PAIR:
            {

                Asura_AnimationBlend *pxNextBlend = pxAnimation->GetBlendToNextController();

                if (fWeight == 0.0f) {
                    pxPreviousBlend->SetWeight(0.0f);
                    pxNextBlend->SetWeight(0.0f);
                } else {
                    Asura_AnimationController_Animation *pxNextAnimation = xAnimation.GetControllerAnimationFromHash(m_auAnimationHashes[1]);
                    const float fParametric = (fBalance + 1.0f) * 0.5f;

                    if (fWeight < 0.0f) {

                        pxPreviousBlend->SetWeight(-fWeight);
                        pxAnimation->SetParametricTimer(fParametric, true);
                        pxNextBlend->SetWeight(0.0f);
                    } else {


                        pxPreviousBlend->SetWeight(0.0f);
                        pxNextBlend->SetWeight(fWeight);
                        pxNextAnimation->SetParametricTimer(fParametric, true);
                    }
                }
                return 2u;
            }


            default:
            {
                ASURA_ASSERT(false, "Unexpected control-type found.");
                return 0u;
            }
            }
        }
    }
}










// match: 0x013DE350
void Asura_FacialAnimation_MuscleGroup::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{



    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {


    case 1u:
    {
        unsigned int uControlType;
        xStream >> uControlType;
        xStream >> m_uNumAnimations;

        for (unsigned int u = 0u; u < m_uNumAnimations; ++u) {

            xStream >> m_auAnimationHashes[u];
        }

        m_eControlType = static_cast<ControlType>(uControlType);
        break;
    }
    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk-version %d", uVersion);
        break;
    }
    }
}












// match: 0x013DE510
void Asura_FacialAnimation_MuscleGroup::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uControlType = static_cast<unsigned int>(m_eControlType);
    xStream << s_uChunkVersion;

    xStream << uControlType;
    xStream << m_uNumAnimations;

    for (unsigned int u = 0u; u < m_uNumAnimations; ++u) {
        xStream << m_auAnimationHashes[u];
    }
}
