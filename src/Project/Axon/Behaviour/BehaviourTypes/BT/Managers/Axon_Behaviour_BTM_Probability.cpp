#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Probability.h"

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Probability.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"
























// match: 0x01851FD0
Axon_Behaviour_BTM_Probability::Axon_Behaviour_BTM_Probability(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_PROBABILITY, xBrain)
    , m_bAnyChildFinishedInError(false)
    , m_bAnyChildFinishedWithSuccess(false)
    , m_pxActiveChild(NULL)
{
}
// match: 0x01852180
bool Axon_Behaviour_BTM_Probability::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTM_PROBABILITY) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01852200
void Axon_Behaviour_BTM_Probability::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Probability::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xExecutedChildren.Reserve(GetNumChildren(true));

    if (uVersion == 2) {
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
                m_xExecutedChildren.Insert(pxChild);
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
    } else if (uVersion == 1) {
        unsigned int uNumChildWeights;
        xStream >> uNumChildWeights;
        for (unsigned int u = 0; u < uNumChildWeights; ++u) {
            float fChildWeight;
            xStream >> fChildWeight;
        }
        float fTotalWeight;
        xStream >> fTotalWeight;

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
                m_xExecutedChildren.Insert(pxChild);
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
        unsigned int uNumChildWeights;
        xStream >> uNumChildWeights;
        for (unsigned int u = 0; u < uNumChildWeights; ++u) {
            float fChildWeight;
            xStream >> fChildWeight;
        }
        float fTotalWeight;
        xStream >> fTotalWeight;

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
                m_xExecutedChildren.Insert(pxChild);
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


































// match: 0x01852B00
void Axon_Behaviour_BTM_Probability::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xExecutedChildren.GetSize();

    for (Asura_Collection_Vector<Axon_Behaviour *>::ConstIterator xECIter = m_xExecutedChildren.BeginIteration(); xECIter.IsIterating(); xECIter.Next()) {
        unsigned int uIndex = 0;
        Axon_Behaviour *pxChild = GetChild();
        while (pxChild != NULL) {
            if (pxChild == xECIter.GetData()) {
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












// match: 0x01852CF0
void Axon_Behaviour_BTM_Probability::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    m_xExecutedChildren.Reserve(GetNumChildren(true));
}
// match: 0x01852D70
void Axon_Behaviour_BTM_Probability::DoUpdate(const float fTimeslice)
{
    if (!HasActivateBeenCalled()) {
        return;
    }

    Update(fTimeslice);
}


// match: 0x01852DF0
void Axon_Behaviour_BTM_Probability::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "M: %s: %s", GetParams().GetName(), s_aszExecutionStrings[GetExecutionPolicy()]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}


// match: 0x01852F00
bool Axon_Behaviour_BTM_Probability::Activate()
{
    if (!PARENT::Activate()) {
        return false;
    }

    m_xExecutedChildren.Clear();
    m_bAnyChildFinishedInError = false;
    m_bAnyChildFinishedWithSuccess = false;
    m_pxActiveChild = NULL;

    if (GetChild() != NULL) {
        Axon_Behaviour *pxOldActiveChild = NULL;
        unsigned int uLoopCount = GetNumChildren(true);
        while (uLoopCount--) {
            m_pxActiveChild = PickChildToRun(pxOldActiveChild);
            if (m_pxActiveChild != NULL) {
                if (m_pxActiveChild->Activate() && !m_pxActiveChild->IsFinished()) {
                    break;
                }
                pxOldActiveChild = m_pxActiveChild;
                OnActiveChildFinished();
                if (IsFinished()) {
                    break;
                }
            }
        }
    } else {
        SetFinished(true);
    }

    return true;
}












// match: 0x01853090
void Axon_Behaviour_BTM_Probability::Update(const float fTimeslice)
{
    Axon_Behaviour *pxOldActiveChild = m_pxActiveChild;
    if (m_pxActiveChild != NULL) {
        m_pxActiveChild->DoUpdate(fTimeslice);
        if (m_pxActiveChild->IsFinished()) {
            OnActiveChildFinished();
        }
    }

    PARENT::Update(fTimeslice);

    if (IsFinished()) {
        return;
    }

    if (m_pxActiveChild == NULL) {
        unsigned int uLoopCount = GetNumChildren(true);
        while (uLoopCount--) {
            m_pxActiveChild = PickChildToRun(pxOldActiveChild);
            if (m_pxActiveChild != NULL) {
                if (m_pxActiveChild->Activate() && !m_pxActiveChild->IsFinished()) {
                    return;
                }
                pxOldActiveChild = m_pxActiveChild;
                OnActiveChildFinished();
                if (IsFinished()) {
                    return;
                }
            }
        }
    }
}
















// match: 0x01853250
Axon_Behaviour *Axon_Behaviour_BTM_Probability::PickChildToRun(const Axon_Behaviour *pxOldActiveChild)
{
    const unsigned int uNumChildren = GetNumChildren(true);
    if (uNumChildren == 0) {
        return NULL;
    } else if (uNumChildren == 1) {
        return GetChild();
    } else {
        Asura_Collection_Vector<float> xChildWeights(uNumChildren, NULL);
        float fTotalWeight = 0.0f;
        bool bOk = false;

        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTM_PROBABILITY)) {
            bOk = true;
            const Axon_BehaviourParams_BTM_Probability &xPParams = static_cast<const Axon_BehaviourParams_BTM_Probability &>(xParams);

            Asura_Any_Type xWeight;
            float fWeight;
            Axon_BehaviourParams *pxParamsChild = xParams.GetChild();
            while (pxParamsChild != NULL && bOk) {
                if (pxParamsChild->IsEnabled()) {
                    Axon_BehaviourParams_BTM_Probability::ChildWeightCollection::ConstIterator xIter = xPParams.m_xChildWeights.FindIterator(pxParamsChild->GetPerTreeUniqueID());
                    if (xIter.IsValid() && xIter.GetData().ResolveToValue(*this, xWeight, Asura_Any_Type::s_xEmpty) && xWeight.CopyTo(fWeight)) {
                        xChildWeights.Insert(fWeight);
                        fTotalWeight += fWeight;
                    } else {
                        bOk = false;
                    }
                }
                pxParamsChild = pxParamsChild->GetSibling();
            }
        }

        if (!bOk) {
            xChildWeights.Clear();
            for (unsigned int u = 0; u < uNumChildren; ++u) {
                xChildWeights.Insert(1.0f);
            }
            fTotalWeight = static_cast<float>(uNumChildren);
        }

        Axon_Behaviour *pxChosenChild = NULL;
        unsigned int uNumLoops = 10;
        do {
            const float fRandomWeight = Asura_Random::GetFloat(0.0f, fTotalWeight);
            float fCumulativeWeight = 0.0f;

            Asura_Collection_Vector<float>::Iterator xWeightIter = xChildWeights.BeginIteration();
            Axon_Behaviour *pxChild = GetChild();
            for (; xWeightIter.IsIterating() && pxChild != NULL; xWeightIter.Next(), pxChild = pxChild->GetSibling()) {
                fCumulativeWeight += xWeightIter.GetData();
                if (fCumulativeWeight >= fRandomWeight) {
                    pxChosenChild = pxChild;
                    break;
                }
            }
        } while ((pxChosenChild == NULL || pxChosenChild == pxOldActiveChild) && uNumLoops--);

        if (pxChosenChild == NULL) {
            unsigned int uRandomChild = Asura_Random::GetIntU(0, uNumChildren - 1);
            pxChosenChild = GetChild();
            while (uRandomChild-- && pxChosenChild != NULL) {
                pxChosenChild = pxChosenChild->GetSibling();
            }
        }

        return pxChosenChild;
    }
}




























// match: 0x018537E0
void Axon_Behaviour_BTM_Probability::OnActiveChildFinished()
{
    if (m_pxActiveChild == NULL) {
        return;
    }

    const bool bFinishedInError = m_pxActiveChild->IsInError();
    m_bAnyChildFinishedInError |= bFinishedInError;
    m_bAnyChildFinishedWithSuccess |= !bFinishedInError;

    unsigned int uDummy;
    if (!m_xExecutedChildren.FindIndex(m_pxActiveChild, uDummy)) {
        m_xExecutedChildren.Insert(m_pxActiveChild);
    }

    m_pxActiveChild->DoDeactivate();
    m_pxActiveChild = NULL;

    switch (GetExecutionPolicy()) {
    case EXECUTE_ONE: {
        SetFinished(true);
        SetInError(m_bAnyChildFinishedInError);
        break;
    }
    case EXECUTE_UNTIL_FAILURE: {
        if (m_bAnyChildFinishedInError) {
            SetFinished(true);
            SetInError(m_bAnyChildFinishedInError);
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
        if (m_xExecutedChildren.GetSize() == m_xExecutedChildren.GetCapacity()) {
            SetFinished(true);
            SetInError(m_bAnyChildFinishedInError);
        }
        break;
    }
    case EXECUTE_CONTINUOUSLY: {
        break;
    }
    default: {



















        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Priority::PerFrameUpdate - bad execution policy (%d)", GetExecutionPolicy());
        SetInError(m_bAnyChildFinishedInError);
        SetFinished(true);
        break;
    }
    }
}
