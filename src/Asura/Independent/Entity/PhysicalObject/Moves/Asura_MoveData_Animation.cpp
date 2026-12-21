#include "Entity/PhysicalObject/Moves/Asura_MoveData_Animation.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationController_Animation.h"

// match: 0x00E48C30
Asura_MoveData::Asura_MoveData()
    : m_pxParentMove(NULL), m_uMoveDataFlags(0u)
{
}

// match: 0x00E48C90
void Asura_MoveData::Reset()
{
    m_pxParentMove = NULL;
}

// match: 0x00E48D50
Asura_MoveData::~Asura_MoveData()
{
}

// match: 0x00E48FF0
void Asura_MoveData::ChangeState(Asura_MoveData::State eState)
{
    m_eState = eState;
}

// match: 0x00E48D90
unsigned int Asura_MoveData_Animation::GetAnimationControllerHash() const
{
    return m_uControllerAnimationHash;
}

// match: 0x00E48DD0
void Asura_MoveData_Animation::SetAnimHash(const unsigned int uHash)
{
    m_uAnimHash = uHash;
}

// match: 0x00E48E20
bool Asura_MoveData_Animation::HasValidAnimation() const
{
    return m_uAnimHash != 0u;
}

// match: 0x00E48EE0
Asura_MoveData_Animation::~Asura_MoveData_Animation()
{
}

// match: 0x00E48B00
Asura_MoveData_Animation::Asura_MoveData_Animation(const unsigned int uAnimHash, const unsigned int uFlags, const unsigned int uPriority, const unsigned int uControllerGroupHash)
    : m_uAnimHash(uAnimHash), m_uAnimFlags(uFlags), m_uAnimPriority(uPriority), m_uControllerGroupHash(uControllerGroupHash), m_pxAnimation(NULL), m_uControllerAnimationHash(0u)
{
    m_fTweenInDuration = 0.200000003f;
    m_fTweenOutDuration = 0.0f;
    m_fParametricStartTime = 0.0f;
    m_fParametricEndTime = 1.0f;
    m_fRequestAnimDuration = -1.0f;
    m_uFlags = 0u;
    m_uFlags = m_uFlags | 2;
}

// match: 0x00E48F40
void Asura_MoveData_Animation::Reset()
{
    Asura_MoveData::Reset();
    if (m_pxAnimation != NULL && !m_bLeaveAnimAtEnd) {
        m_pxAnimation->DestroyController(m_uControllerAnimationHash);
    }
    m_pxAnimation = NULL;
    m_uControllerAnimationHash = 0u;
    ChangeState(Asura_MoveData::WAITING);
}

// match: 0x00E49A30
void Asura_MoveData_Animation::Finish()
{
    ChangeState(Asura_MoveData::FINISHED);
}

// match: 0x00E49A90
void Asura_MoveData_Animation::StopLoopedAnims()
{
    Asura_AnimationController_Animation *pxAnimationController;
    pxAnimationController = GetAnimationController();
    if (pxAnimationController != NULL) {
        if (pxAnimationController->GetControllerFlags() & 0x10000) {
            pxAnimationController->Stop();
        }
    }
}
