#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Sentinel.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Sentinel.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"























// Axon_Behaviour_BTM_Sentinel::Axon_Behaviour_BTM_Sentinel
// match: 0x01856240
Axon_Behaviour_BTM_Sentinel::Axon_Behaviour_BTM_Sentinel(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_SENTINEL, xBrain), m_uState(ENTRY_TREE_ACTIVATE), m_bTerminationRequested(false), m_bEntryTreeFailed(false), m_bMainTreeFailed(false)
{
}
// match: 0x018563E0
bool Axon_Behaviour_BTM_Sentinel::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTM_SENTINEL) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01856460
void Axon_Behaviour_BTM_Sentinel::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Probability::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xStream >> m_uState;
    xStream >> m_bTerminationRequested;
    xStream >> m_bEntryTreeFailed;
    xStream >> m_bMainTreeFailed;
}
// match: 0x018565E0
void Axon_Behaviour_BTM_Sentinel::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uState;
    xStream << m_bTerminationRequested;
    xStream << m_bEntryTreeFailed;
    xStream << m_bMainTreeFailed;
}
// match: 0x018566A0
void Axon_Behaviour_BTM_Sentinel::DoUpdate(const float fTimeslice)
{
    if (!HasActivateBeenCalled()) return;

    Update(fTimeslice);
}

// match: 0x01856720
void Axon_Behaviour_BTM_Sentinel::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
}

// match: 0x01856780
bool Axon_Behaviour_BTM_Sentinel::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    m_uState = ENTRY_TREE_ACTIVATE;
    m_bTerminationRequested = false;
    m_bEntryTreeFailed = false;
    m_bMainTreeFailed = false;


    UpdateState(0.0f);

    return true;
}
// match: 0x01856820
void Axon_Behaviour_BTM_Sentinel::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (m_uState != FINISHED) {

        UpdateState(fTimeslice);
    }
}
// match: 0x018568A0
bool Axon_Behaviour_BTM_Sentinel::CanTerminate() const
{
    Axon_Behaviour *pxEntryChild = NULL;
    Axon_Behaviour *pxMainChild = NULL;
    Axon_Behaviour *pxExitChild = NULL;
    FindSubTreeTypeChildren(pxEntryChild, pxMainChild, pxExitChild);

    switch (m_uState) {
        case ENTRY_TREE_EXECUTE:



            return (pxMainChild == NULL && pxExitChild == NULL);



        case MAIN_TREE_EXECUTE:
            return pxExitChild == NULL;


        case EXIT_TREE_EXECUTE:
            return true;

        case FINISHED:
            return true;

        default:
            return false;
    }
}
// match: 0x01856A50
void Axon_Behaviour_BTM_Sentinel::RequestTerminate()
{
    m_bTerminationRequested = true;
}

// match: 0x01856A90
// Axon_Behaviour_BTM_Sentinel::FindSubTreeTypeChildren
void Axon_Behaviour_BTM_Sentinel::FindSubTreeTypeChildren(Axon_Behaviour *&pxEntryChild, Axon_Behaviour *&pxMainChild, Axon_Behaviour *&pxExitChild) const
{
    pxEntryChild = NULL;
    pxMainChild = NULL;
    pxExitChild = NULL;

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTM_SENTINEL)) {

        return;
    }

    const Axon_BehaviourParams_BTM_Sentinel &xSParams = static_cast<const Axon_BehaviourParams_BTM_Sentinel &>(xParams);

    if (xSParams.m_auChildUniqueID[CSTT_ENTRY] != 0) {

        pxEntryChild = GetChildWithParamsUniqueID(xSParams.m_auChildUniqueID[CSTT_ENTRY]);
    }
    if (xSParams.m_auChildUniqueID[CSTT_MAIN] != 0) {

        pxMainChild = GetChildWithParamsUniqueID(xSParams.m_auChildUniqueID[CSTT_MAIN]);
    }
    if (xSParams.m_auChildUniqueID[CSTT_EXIT] != 0) {

        pxExitChild = GetChildWithParamsUniqueID(xSParams.m_auChildUniqueID[CSTT_EXIT]);
    }
}
// match: 0x01856BC0
void Axon_Behaviour_BTM_Sentinel::UpdateState(const float fTimeslice)
{
    Axon_Behaviour *pxEntryChild = NULL;
    Axon_Behaviour *pxMainChild = NULL;
    Axon_Behaviour *pxExitChild = NULL;
    FindSubTreeTypeChildren(pxEntryChild, pxMainChild, pxExitChild);

    bool bUpdateAgain;
    do {


        bUpdateAgain = false;

        switch (m_uState) {
            case ENTRY_TREE_ACTIVATE:


                if (pxEntryChild != NULL) {

                    m_bEntryTreeFailed = (pxEntryChild->Activate() == 0);
                    if (m_bEntryTreeFailed || pxEntryChild->IsFinished()) {

                        bUpdateAgain = true;
                        m_uState = ENTRY_TREE_DEACTIVATE; } else {

                        if (m_bTerminationRequested) {

                            if (pxEntryChild->DoCanBeTerminated()) {

                                bUpdateAgain = true;
                                m_uState = ENTRY_TREE_DEACTIVATE;

                            } else {

                                pxEntryChild->DoRequestTerminate();
                                m_uState = ENTRY_TREE_EXECUTE;
                            }

                        } else {

                            m_uState = ENTRY_TREE_EXECUTE;
                        }
                    }
                } else {

                    bUpdateAgain = true;
                    m_uState = MAIN_TREE_ACTIVATE;
                }
                break;

            case ENTRY_TREE_EXECUTE:


                pxEntryChild->DoUpdate(fTimeslice);
                if (pxEntryChild->IsFinished() || (m_bTerminationRequested && pxEntryChild->DoCanBeTerminated())) {

                    m_bEntryTreeFailed = pxEntryChild->IsInError();
                    bUpdateAgain = true;
                    m_uState = ENTRY_TREE_DEACTIVATE;
                }
                break;

            case ENTRY_TREE_DEACTIVATE:


                pxEntryChild->DoDeactivate();
                bUpdateAgain = true;
                m_uState = (!m_bEntryTreeFailed && !m_bTerminationRequested) ? MAIN_TREE_ACTIVATE : EXIT_TREE_ACTIVATE;
                break;

            case MAIN_TREE_ACTIVATE:


                if (pxMainChild != NULL) {

                    m_bMainTreeFailed = (pxMainChild->Activate() == 0);
                    if (m_bMainTreeFailed || pxMainChild->IsFinished()) {

                        bUpdateAgain = true;
                        m_uState = MAIN_TREE_DEACTIVATE; } else {

                        if (m_bTerminationRequested) {

                            if (pxMainChild->DoCanBeTerminated()) {

                                bUpdateAgain = true;
                                m_uState = MAIN_TREE_DEACTIVATE;

                            } else {

                                pxMainChild->DoRequestTerminate();
                                m_uState = MAIN_TREE_EXECUTE;
                            }

                        } else {

                            m_uState = MAIN_TREE_EXECUTE;
                        }
                    }
                } else {

                    bUpdateAgain = true;
                    m_uState = EXIT_TREE_ACTIVATE;
                }
                break;

            case MAIN_TREE_EXECUTE:


                pxMainChild->DoUpdate(fTimeslice);
                if (pxMainChild->IsFinished() || (m_bTerminationRequested && pxMainChild->DoCanBeTerminated())) {

                    m_bMainTreeFailed = pxMainChild->IsInError();
                    bUpdateAgain = true;
                    m_uState = MAIN_TREE_DEACTIVATE;
                }
                break;

            case MAIN_TREE_DEACTIVATE:


                pxMainChild->DoDeactivate();
                bUpdateAgain = true;
                m_uState = EXIT_TREE_ACTIVATE;
                break;

            case EXIT_TREE_ACTIVATE:


                if (pxExitChild != NULL) {

                    if (!pxExitChild->Activate() || pxExitChild->IsFinished()) {

                        bUpdateAgain = true;
                        m_uState = EXIT_TREE_DEACTIVATE; } else {

                        if (m_bTerminationRequested) {

                            if (pxExitChild->DoCanBeTerminated()) {

                                bUpdateAgain = true;
                                m_uState = EXIT_TREE_DEACTIVATE;

                            } else {

                                pxExitChild->DoRequestTerminate();
                                m_uState = EXIT_TREE_EXECUTE;
                            }

                        } else {

                            m_uState = EXIT_TREE_EXECUTE;
                        }
                    }
                } else {

                    bUpdateAgain = true;
                    m_uState = INTO_FINISHED;
                }
                break;

            case EXIT_TREE_EXECUTE:


                pxExitChild->DoUpdate(fTimeslice);
                if (pxExitChild->IsFinished() || (m_bTerminationRequested && pxExitChild->DoCanBeTerminated())) {

                    bUpdateAgain = true;
                    m_uState = EXIT_TREE_DEACTIVATE;
                }
                break;

            case EXIT_TREE_DEACTIVATE:


                pxExitChild->DoDeactivate();
                bUpdateAgain = true;
                m_uState = INTO_FINISHED;
                break;

            case INTO_FINISHED:


                SetInError(m_bEntryTreeFailed || m_bMainTreeFailed);
                SetFinished(true);
                m_uState = FINISHED;
                break;
            default:
                break;
        }





    } while (bUpdateAgain);
}
