#include "Animation\Asura_Animation_BoneDataModifier.h"
#include "Animation\Asura_Animation.h"
#include "Animation\Asura_Hierarchy.h"













// match: 0x00B801C0
Asura_Animation_BoneDataModifier::Asura_Animation_BoneDataModifier(Asura_Animation *pxAnimation, unsigned int uUpdateTimersPriority, unsigned int uUpdateBoneDataPriority)
    : m_pxAnimation(pxAnimation)
    , m_uUpdateTimersPriority(uUpdateTimersPriority)
    , m_uUpdateBoneDataPriority(uUpdateBoneDataPriority)
{
    ASURA_ASSERT(pxAnimation, "No animation specified");
    if (pxAnimation != NULL) {

        if (uUpdateTimersPriority != -1) {

            pxAnimation->AddToUpdateTimersList(this);
        }

        if (uUpdateBoneDataPriority != -1) {

            pxAnimation->AddToUpdateBoneDataList(this);

        }
    }
}

// match: 0x00B803C0
Asura_Animation_BoneDataModifier::~Asura_Animation_BoneDataModifier()
{
    if (m_pxAnimation != NULL) {
        if (m_uUpdateTimersPriority != -1) {
            m_pxAnimation->RemoveFromUpdateTimersList(this);
        }
        if (m_uUpdateBoneDataPriority != -1) {

            m_pxAnimation->RemoveFromUpdateBoneDataList(this);

        }
    }
}

// match: 0x00B80460
void Asura_Animation_BoneDataModifier::OnAnimationDestruction()
{
    m_pxAnimation = NULL;
}
