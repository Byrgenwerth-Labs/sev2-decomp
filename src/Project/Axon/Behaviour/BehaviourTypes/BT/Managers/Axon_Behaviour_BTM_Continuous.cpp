#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Continuous.h"

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Continuous.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"



























// match: 0x0184CF50
Axon_Behaviour_BTM_Continuous::Axon_Behaviour_BTM_Continuous(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_CONTINUOUS, xBrain)
    , m_fUpdatePeriod(0.0f)
    , m_fUpdateTimer(0.0f)
    , m_uContinuousNodeFlags(0)
    , m_pxActiveChild(NULL)
{
}
// match: 0x0184D170
bool Axon_Behaviour_BTM_Continuous::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTM_CONTINUOUS) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0184D1F0
void Axon_Behaviour_BTM_Continuous::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Continuous::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 3) {
        xStream >> m_fUpdatePeriod;
        xStream >> m_fUpdateTimer;

        unsigned int uNumExecutedChildren;
        xStream >> uNumExecutedChildren;
        while (uNumExecutedChildren--) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            if (pxChild != NULL) {
                m_xExecutedChildren.PushBack(pxChild);
            }
        }

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uContinuousNodeFlags);
        xStream >> xWrapper;

        bool bHadAnActiveChild;
        xStream >> bHadAnActiveChild;
        if (bHadAnActiveChild) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex--) {
                pxChild = pxChild->GetSibling();
            }
            m_pxActiveChild = pxChild;
        }
    } else if (uVersion == 2) {
        xStream >> m_fUpdatePeriod;
        xStream >> m_fUpdateTimer;

        unsigned int uNumExecutedChildren;
        xStream >> uNumExecutedChildren;
        while (uNumExecutedChildren--) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            if (pxChild != NULL) {
                m_xExecutedChildren.PushBack(pxChild);
            }
        }

        bool bVal;
        xStream >> bVal;
        m_bAnyChildFinishedInError = bVal;
        xStream >> bVal;
        m_bAnyChildFinishedWithSuccess = bVal;
        xStream >> bVal;
        m_bWaitingForChildToTerminate = bVal;

        bool bHadAnActiveChild;
        xStream >> bHadAnActiveChild;
        if (bHadAnActiveChild) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex--) {
                pxChild = pxChild->GetSibling();
            }
            m_pxActiveChild = pxChild;
        }
    } else if (uVersion == 1) {
        xStream >> m_fUpdatePeriod;
        xStream >> m_fUpdateTimer;

        unsigned int uNumExecutedChildren;
        xStream >> uNumExecutedChildren;
        while (uNumExecutedChildren--) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            if (pxChild != NULL) {
                m_xExecutedChildren.PushBack(pxChild);
            }
        }

        bool bVal;
        xStream >> bVal;
        m_bAnyChildFinishedInError = bVal;
        xStream >> bVal;
        m_bAnyChildFinishedWithSuccess = bVal;

        bool bHadAnActiveChild;
        xStream >> bHadAnActiveChild;
        if (bHadAnActiveChild) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex--) {
                pxChild = pxChild->GetSibling();
            }
            m_pxActiveChild = pxChild;
        }
    } else if (uVersion == 0) {
        xStream >> m_fUpdatePeriod;
        xStream >> m_fUpdateTimer;

        unsigned int uNumExecutedChildren;
        xStream >> uNumExecutedChildren;
        while (uNumExecutedChildren--) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            if (pxChild != NULL) {
                m_xExecutedChildren.PushBack(pxChild);
            }
        }

        bool bVal;
        xStream >> bVal;
        m_bAnyChildFinishedInError = bVal;

        bool bHadAnActiveChild;
        xStream >> bHadAnActiveChild;
        if (bHadAnActiveChild) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex--) {
                pxChild = pxChild->GetSibling();
            }
            m_pxActiveChild = pxChild;
        }
    }
}











































// match: 0x0184DD80
void Axon_Behaviour_BTM_Continuous::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_fUpdatePeriod;
    xStream << m_fUpdateTimer;
    xStream << m_xExecutedChildren.Size();

    for (Asura_LinkList_ConstIt<Axon_Behaviour *> xECIter(m_xExecutedChildren); !xECIter.Done(); xECIter.Next()) {
        unsigned int uIndex = 0;
        Axon_Behaviour *pxChild = GetChild();
        while (pxChild != NULL) {
            if (pxChild == *xECIter.GetCurrent()) {
                break;
            }
            ++uIndex;
            pxChild = pxChild->GetSibling();
        }
        xStream << uIndex;
    }

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uContinuousNodeFlags);
    xWrapper.Add(m_bAnyChildFinishedInError, 1);
    xWrapper.Add(m_bAnyChildFinishedWithSuccess, 1);
    xWrapper.Add(m_bWaitingForChildToTerminate, 1);
    xWrapper.Add(m_bExternallyRequestedChildToTerminate, 1);
    xStream << xWrapper;

    if (m_pxActiveChild != NULL) {
        xStream << true;

        unsigned int uIndex = 0;
        Axon_Behaviour *pxChild = GetChild();
        while (pxChild != NULL) {
            if (pxChild == m_pxActiveChild) {
                break;
            }
            ++uIndex;
            pxChild = pxChild->GetSibling();
        }
        xStream << uIndex;
    } else {
        xStream << false;
    }
}











// match: 0x0184E020
void Axon_Behaviour_BTM_Continuous::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_BTM_CONTINUOUS)) {
        const Axon_BehaviourParams_BTM_Continuous *pxCParams = static_cast<const Axon_BehaviourParams_BTM_Continuous *>(pxParams);
        m_fUpdatePeriod = pxCParams->m_fUpdatePeriod;
    }
}

// match: 0x0184E0C0
void Axon_Behaviour_BTM_Continuous::DoUpdate(const float fTimeslice)
{
    if (!HasActivateBeenCalled()) {
        return;
    }

    Update(fTimeslice);
}


// match: 0x0184E140
void Axon_Behaviour_BTM_Continuous::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "M: %s: %s", GetParams().GetName(), s_aszExecutionStrings[GetExecutionPolicy()]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}


// match: 0x0184E250
bool Axon_Behaviour_BTM_Continuous::Activate()
{
    if (!PARENT::Activate()) {
        return false;
    }

    m_fUpdateTimer = 0.0f;
    m_xExecutedChildren.Clear();
    m_bAnyChildFinishedInError = 0;
    m_bAnyChildFinishedWithSuccess = 0;
    m_bWaitingForChildToTerminate = 0;
    m_bExternallyRequestedChildToTerminate = 0;
    m_pxActiveChild = NULL;

    if (GetChild() != NULL) {
        Axon_Behaviour *pxChild = GetChild();
        while (pxChild != NULL) {
            if (pxChild->CanRun() == CAN_RUN) {
                m_pxActiveChild = pxChild;
                if (m_pxActiveChild->Activate() && !pxChild->IsFinished()) {
                    break;
                }
                OnActiveChildFinished();
                break;
            }
            pxChild = pxChild->GetSibling();
        }
    } else {
        SetFinished(true);
    }

    return true;
}












// match: 0x0184E400
void Axon_Behaviour_BTM_Continuous::Update(const float fTimeslice)
{
    m_fUpdateTimer += fTimeslice;
    bool bRecheckChildren = (m_fUpdateTimer >= m_fUpdatePeriod);
    if (bRecheckChildren) {
        m_fUpdateTimer = 0.0f;
    }

    if (m_pxActiveChild != NULL) {
        m_pxActiveChild->DoUpdate(fTimeslice);

        if (m_bExternallyRequestedChildToTerminate && m_pxActiveChild->DoCanBeTerminated()) {
            m_pxActiveChild->DoDeactivate();
            m_pxActiveChild = NULL;
            m_bExternallyRequestedChildToTerminate = 0;
            SetFinished(true);
        } else if (m_bWaitingForChildToTerminate && m_pxActiveChild->DoCanBeTerminated()) {
            m_pxActiveChild->DoDeactivate();
            m_pxActiveChild = NULL;
            m_bWaitingForChildToTerminate = 0;
            bRecheckChildren = true;
        } else if (m_pxActiveChild->IsFinished()) {
            OnActiveChildFinished();
            if (!IsFinished()) {
                bRecheckChildren = true;
            }
        }
    } else {
        bRecheckChildren = true;
    }

    PARENT::Update(fTimeslice);

    if (IsFinished()) {
        return;
    }

    if (!bRecheckChildren) {
        return;
    }

    Axon_Behaviour *pxChild = GetChild();
    while (pxChild != NULL && pxChild != m_pxActiveChild) {
        if (pxChild->CanRun() == CAN_RUN) {
            if (m_pxActiveChild != NULL) {
                if (!m_pxActiveChild->IsFinished() && !m_pxActiveChild->DoCanBeTerminated()) {
                    m_pxActiveChild->DoRequestTerminate();
                    m_bWaitingForChildToTerminate = 1;
                    return;
                }
                m_pxActiveChild->DoDeactivate();
            }

            m_pxActiveChild = pxChild;
            if (m_pxActiveChild->Activate() && !pxChild->IsFinished()) {
                return;
            }
            OnActiveChildFinished();
            return;
        }
        pxChild = pxChild->GetSibling();
    }
}




























// match: 0x0184E770
void Axon_Behaviour_BTM_Continuous::OnActiveChildFinished()
{
    if (m_pxActiveChild == NULL) {
        return;
    }

    const bool bFinishedInError = m_pxActiveChild->IsInError();
    m_bAnyChildFinishedInError |= bFinishedInError;
    m_bAnyChildFinishedWithSuccess |= !bFinishedInError;

    if (!m_xExecutedChildren.Find(m_pxActiveChild)) {
        m_xExecutedChildren.PushBack(m_pxActiveChild);
    }

    m_pxActiveChild->DoDeactivate();
    m_pxActiveChild = NULL;

    switch (GetExecutionPolicy()) {
    case EXECUTE_ONE: {
        SetFinished(true);
        SetInError(static_cast<bool>(m_bAnyChildFinishedInError));
        break;
    }
    case EXECUTE_UNTIL_FAILURE: {
        if (m_bAnyChildFinishedInError) {
            SetFinished(true);
            SetInError(static_cast<bool>(m_bAnyChildFinishedInError));
        }
        break;
    }
    case EXECUTE_UNTIL_SUCCESS: {
        if (m_bAnyChildFinishedWithSuccess) {
            SetFinished(true);
            SetInError(!m_bAnyChildFinishedWithSuccess);
        }
        break;
    }
    case EXECUTE_ALL: {
        if (m_xExecutedChildren.Size() == GetNumChildren(true)) {
            SetFinished(true);
            SetInError(static_cast<bool>(m_bAnyChildFinishedInError));
        }
        break;
    }
    case EXECUTE_CONTINUOUSLY: {
        break;
    }
    default: {

















        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Continuous::OnActiveChildFinished - bad execution policy (%d)", GetExecutionPolicy());
        SetInError(static_cast<bool>(m_bAnyChildFinishedInError));
        SetFinished(true);
        break;
    }
    }
}
