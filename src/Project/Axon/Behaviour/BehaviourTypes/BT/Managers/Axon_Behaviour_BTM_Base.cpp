#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A3B1FC
const char *Axon_Behaviour_BTM_Base::s_aszExecutionStrings[5] = {
    "Execute One",
    "Execute Until Failure",
    "Execute Until Success",
    "Execute All",
    "Execute Continuously",
};





























// match: 0x0184CA30
void Axon_Behaviour_BTM_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 0) {
        xStream >> m_iExecutionPolicy;
    }
}



// match: 0x0184CB80
void Axon_Behaviour_BTM_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iExecutionPolicy;
}

// match: 0x0184CC00
Axon_Behaviour::CanRunResult Axon_Behaviour_BTM_Base::CanRun()
{
    Axon_Behaviour::CanRunResult eParentResult = Axon_Behaviour::CanRun();
    if (eParentResult != KEEP_EVALUATING) {
        return eParentResult;
    }

    if (GetChild() && GetExecutionPolicy() == EXECUTE_CONTINUOUSLY) {
        return CAN_RUN;
    }

    Axon_Behaviour *pxChild = GetChild();
    while (pxChild != NULL) {
        Axon_Behaviour::CanRunResult eChildResult = pxChild->CanRun();
        if (ShouldStopCanRunEvaluation(eChildResult, pxChild->GetSibling() != NULL)) {
            return eChildResult;
        }
        pxChild = pxChild->GetSibling();
    }

    return KEEP_EVALUATING;
}







// match: 0x0184CD50
bool Axon_Behaviour_BTM_Base::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTM_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}















// match: 0x0184CDD0
bool Axon_Behaviour_BTM_Base::ShouldStopCanRunEvaluation(Axon_Behaviour::CanRunResult eChildResult, const bool bMoreChildrenToEvaluate) const
{
    if (eChildResult == KEEP_EVALUATING) {
        return false;
    } else if (eChildResult == CAN_RUN) {
        return true;
    } else {
        switch (GetExecutionPolicy()) {
        case EXECUTE_ONE:
            return true;
        case EXECUTE_UNTIL_FAILURE:
            return true;
        case EXECUTE_UNTIL_SUCCESS:
            return bMoreChildrenToEvaluate ? false : true;
        case EXECUTE_ALL:
            return bMoreChildrenToEvaluate ? false : true;
        case EXECUTE_CONTINUOUSLY:
            return false;
        default:
            return true;
        }
    }
}

























// match: 0x0184CEB0
void Axon_Behaviour_BTM_Base::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);
    if (pxParams->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTM_BASE)) {
        const Axon_BehaviourParams_BTM_Base *pxBParams = static_cast<const Axon_BehaviourParams_BTM_Base *>(pxParams);
        m_iExecutionPolicy = pxBParams->m_iExecutionPolicy;
    }
}
