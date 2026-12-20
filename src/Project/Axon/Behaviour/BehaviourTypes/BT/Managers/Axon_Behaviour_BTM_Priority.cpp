#include "Axon_Behaviour_BTM_Priority.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x01850E60
Axon_Behaviour_BTM_Serial::Axon_Behaviour_BTM_Serial(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_SERIAL, xBrain)
    , m_bAnyChildFinishedInError(false)
    , m_bAnyChildFinishedWithSuccess(false)
    , m_pxActiveChild(NULL)
{
}

// match: 0x01851010
bool Axon_Behaviour_BTM_Serial::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTM_SERIAL) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01851090
void Axon_Behaviour_BTM_Serial::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Serial::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1) {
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

        xStream >> m_bAnyChildFinishedInError;
        xStream >> m_bAnyChildFinishedWithSuccess;

        bool bHadAnActiveChild;
        xStream >> bHadAnActiveChild;
        if (bHadAnActiveChild) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            m_pxActiveChild = pxChild;
        }
    } else if (uVersion == 0) {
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

        xStream >> m_bAnyChildFinishedInError;

        bool bHadAnActiveChild;
        xStream >> bHadAnActiveChild;
        if (bHadAnActiveChild) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            m_pxActiveChild = pxChild;
        }
    }
}

// match: 0x018515C0
void Axon_Behaviour_BTM_Serial::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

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

    xStream << m_bAnyChildFinishedInError;
    xStream << m_bAnyChildFinishedWithSuccess;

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

// match: 0x018517C0
void Axon_Behaviour_BTM_Serial::DoUpdate(const float fTimeslice)
{
    if (!HasActivateBeenCalled()) {
        return;
    }
    Update(fTimeslice);
}

// match: 0x01851840
void Axon_Behaviour_BTM_Serial::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "M: %s: %s", GetParams().GetName(), Axon_Behaviour_BTM_Base::s_aszExecutionStrings[GetExecutionPolicy()]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x01851950
bool Axon_Behaviour_BTM_Serial::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    m_xExecutedChildren.Clear();
    m_bAnyChildFinishedInError = false;
    m_bAnyChildFinishedWithSuccess = false;
    m_pxActiveChild = NULL;

    if (GetChild()) {
        Axon_Behaviour *pxChild = GetChild();
        while (pxChild != NULL) {
            m_pxActiveChild = pxChild;
            if (m_pxActiveChild->Activate()) {
                if (!pxChild->IsFinished()) {
                    break;
                }
            }

            OnActiveChildFinished();

            if (IsFinished()) {
                break;
            }

            pxChild = pxChild->GetSibling();
        }
    } else {
        SetFinished(true);
    }

    return true;
}

// match: 0x01851A90
void Axon_Behaviour_BTM_Serial::Update(const float fTimeslice)
{
    Axon_Behaviour *pxOriginallyActiveChild = m_pxActiveChild;
    if (m_pxActiveChild != NULL) {
        m_pxActiveChild->DoUpdate(fTimeslice);
        if (m_pxActiveChild->IsFinished()) {
            OnActiveChildFinished();
        }
    }

    Axon_Behaviour::Update(fTimeslice);

    if (IsFinished()) {
        return;
    }

    if (m_pxActiveChild == NULL) {
        if (pxOriginallyActiveChild != NULL && pxOriginallyActiveChild->GetSibling()) {
            m_pxActiveChild = pxOriginallyActiveChild->GetSibling();
        } else {
            m_pxActiveChild = GetChild();
        }

        while (m_pxActiveChild != NULL && m_pxActiveChild != pxOriginallyActiveChild) {
            if (m_pxActiveChild->Activate()) {
                if (!m_pxActiveChild->IsFinished()) {
                    return;
                }
            }
            if (pxOriginallyActiveChild == NULL) {
                pxOriginallyActiveChild = m_pxActiveChild;
            }

            Axon_Behaviour *pxPrevActiveChild = m_pxActiveChild;
            OnActiveChildFinished();

            if (IsFinished()) {
                return;
            }

            if (pxPrevActiveChild->GetSibling()) {
                m_pxActiveChild = pxPrevActiveChild->GetSibling();
            } else {
                m_pxActiveChild = GetChild();
            }

            if (m_pxActiveChild == pxOriginallyActiveChild) {
                m_pxActiveChild = NULL;
            }
        }
    }
}





























































// match: 0x01851CC0
void Axon_Behaviour_BTM_Serial::OnActiveChildFinished()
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
        SetInError(m_bAnyChildFinishedInError);
    } break;
    case EXECUTE_UNTIL_FAILURE: {
        if (m_bAnyChildFinishedInError || m_xExecutedChildren.Size() == GetNumChildren(true)) {
            SetFinished(true);
            SetInError(m_bAnyChildFinishedInError);
        }
    } break;
    case EXECUTE_UNTIL_SUCCESS: {
        if (m_bAnyChildFinishedWithSuccess || m_xExecutedChildren.Size() == GetNumChildren(true)) {
            SetFinished(true);
            SetInError(!m_bAnyChildFinishedWithSuccess);
        }
    } break;
    case EXECUTE_ALL: {
        if (m_xExecutedChildren.Size() == GetNumChildren(true)) {
            SetFinished(true);
            SetInError(m_bAnyChildFinishedInError);
        }
    } break;
    case EXECUTE_CONTINUOUSLY: {
        break;
    }
    default: {























        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Serial::PerFrameUpdate - bad execution policy (%d)", GetExecutionPolicy());
        SetInError(m_bAnyChildFinishedInError);
        SetFinished(true);
    } break;
    }
}
