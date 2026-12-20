#include "Sniper2_Behaviour_BTM_Cover.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Sniper2_BehaviourParams_BTM_Cover.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Rendering/Asura_Font_System.h"






























// data: 0x01A32D48
const char *Sniper2_Behaviour_BTM_Cover::s_aszStateStrings[NUM_COVER_STATES] = {
    "Invalid",
    "Entering Cover",
    "In Cover",
    "Emerging From Cover",
    "At Emerge Point",
    "Returning To Cover",
    "Exiting Cover",
};

// match: 0x014AA3D0
// Sniper2_Behaviour_BTM_Cover::Sniper2_Behaviour_BTM_Cover
Sniper2_Behaviour_BTM_Cover::Sniper2_Behaviour_BTM_Cover(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTM_COVER, xBrain)
    , m_eState(COVER_STATE_INVALID)
    , m_ePendingState(NUM_COVER_STATES)
    , m_xCurrentCoverpoint(ASURA_GUID_UNREGISTERED, AsuraEntityClass_CoverpointNode)
{
}
// match: 0x014AA6B0
// Sniper2_Behaviour_BTM_Cover::IsBaseOrDerivativeOf
bool Sniper2_Behaviour_BTM_Cover::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTM_COVER) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014AA730
// Sniper2_Behaviour_BTM_Cover::ReadFromChunkStream
void Sniper2_Behaviour_BTM_Cover::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTM_Cover::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    Asura_ReadFromStream_Enum_Wrapper<Sniper2_Behaviour_BTM_Cover::State> xWrapper(m_eState);
    xReadHelper.Read(0, xWrapper);

    Asura_ReadFromStream_Enum_Wrapper<Sniper2_Behaviour_BTM_Cover::State> xPendingWrapper(m_ePendingState);
    xReadHelper.Read(0, xPendingWrapper);
}

// match: 0x014AA900
// Sniper2_Behaviour_BTM_Cover::WriteToChunkStream
void Sniper2_Behaviour_BTM_Cover::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

    Asura_WriteToStream_Enum_Wrapper<Sniper2_Behaviour_BTM_Cover::State> xWrapper(m_eState);
    xStream << xWrapper;

    Asura_WriteToStream_Enum_Wrapper<Sniper2_Behaviour_BTM_Cover::State> xPendingWrapper(m_ePendingState);
    xStream << xPendingWrapper;
}

// match: 0x014AAA10
// Sniper2_Behaviour_BTM_Cover::HandleParams
void Sniper2_Behaviour_BTM_Cover::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTM_COVER)) {
        const Sniper2_BehaviourParams_BTM_Cover *pxRParams = static_cast<const Sniper2_BehaviourParams_BTM_Cover *>(pxParams);

        const Axon_BehaviourTree *pxBT = Axon_BehaviourTree_System::GetBT(pxRParams->m_uEnterCoverBTHash);
        if (pxBT != NULL) {
            bool bOk = true;
            Axon_Behaviour *pxReferencedTree = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxRParams->m_uEnterCoverBTHash, bOk);
            if (pxReferencedTree != NULL) {
                if (bOk) {
                    LinkChild(pxReferencedTree);
                } else {
                    GetBrain().DestroyBehaviour(pxReferencedTree);
                }
            }
        }

        pxBT = Axon_BehaviourTree_System::GetBT(pxRParams->m_uExitCoverBTHash);
        if (pxBT != NULL) {
            bool bOk = true;
            Axon_Behaviour *pxReferencedTree = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxRParams->m_uExitCoverBTHash, bOk);
            if (pxReferencedTree != NULL) {
                if (bOk) {
                    LinkChild(pxReferencedTree);
                } else {
                    GetBrain().DestroyBehaviour(pxReferencedTree);
                }
            }
        }

        pxBT = Axon_BehaviourTree_System::GetBT(pxRParams->m_uInCoverBTHash);
        if (pxBT != NULL) {
            bool bOk = true;
            Axon_Behaviour *pxReferencedTree = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxRParams->m_uInCoverBTHash, bOk);
            if (pxReferencedTree != NULL) {
                if (bOk) {
                    LinkChild(pxReferencedTree);
                } else {
                    GetBrain().DestroyBehaviour(pxReferencedTree);
                }
            }
        }

        pxBT = Axon_BehaviourTree_System::GetBT(pxRParams->m_uEmergeFromBTHash);
        if (pxBT != NULL) {
            bool bOk = true;
            Axon_Behaviour *pxReferencedTree = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxRParams->m_uEmergeFromBTHash, bOk);
            if (pxReferencedTree != NULL) {
                if (bOk) {
                    LinkChild(pxReferencedTree);
                } else {
                    GetBrain().DestroyBehaviour(pxReferencedTree);
                }
            }
        }

        pxBT = Axon_BehaviourTree_System::GetBT(pxRParams->m_uReturnToBTHash);
        if (pxBT != NULL) {
            bool bOk = true;
            Axon_Behaviour *pxReferencedTree = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxRParams->m_uReturnToBTHash, bOk);
            if (pxReferencedTree != NULL) {
                if (bOk) {
                    LinkChild(pxReferencedTree);
                } else {
                    GetBrain().DestroyBehaviour(pxReferencedTree);
                }
            }
        }

        pxBT = Axon_BehaviourTree_System::GetBT(pxRParams->m_uEmergedBTHash);
        if (pxBT != NULL) {
            bool bOk = true;
            Axon_Behaviour *pxReferencedTree = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxRParams->m_uEmergedBTHash, bOk);
            if (pxReferencedTree != NULL) {
                if (bOk) {
                    LinkChild(pxReferencedTree);
                } else {
                    GetBrain().DestroyBehaviour(pxReferencedTree);
                }
            }
        }
    }
}

// match: 0x014AAFE0
// Sniper2_Behaviour_BTM_Cover::CanRun
Axon_Behaviour::CanRunResult Sniper2_Behaviour_BTM_Cover::CanRun()
{
    Axon_Behaviour::CanRunResult eParentResult = PARENT::CanRun();
    if (eParentResult != Axon_Behaviour::KEEP_EVALUATING) {
        return eParentResult;
    }

    Axon_Behaviour *pxReferencedTree = GetChildForState(COVER_STATE_ENTER);
    return (pxReferencedTree != NULL) ? pxReferencedTree->CanRun() : Axon_Behaviour::KEEP_EVALUATING;
}

// match: 0x014AB0A0
// Sniper2_Behaviour_BTM_Cover::Activate
bool Sniper2_Behaviour_BTM_Cover::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    bool bOk = true;
    if (GetChild()) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch
    } else {
        bOk = false;
    }
    bOk &= GetParams().IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTM_COVER);
    if (bOk) {
        const Sniper2_BehaviourParams_BTM_Cover &xParams = static_cast<const Sniper2_BehaviourParams_BTM_Cover &>(GetParams());
        Asura_Any_Type xCoverpointAny;
        if (xParams.m_xCoverpointToUse.ResolveToValue(*this, xCoverpointAny, Asura_Any_Type::s_xEmpty) && xCoverpointAny.CopyTo<Asura_GuidAndUserData>(m_xCurrentCoverpoint)) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch
        } else {
            bOk = false;
        }
    }

    if (bOk) {
        m_eState = COVER_STATE_ENTER;
        Axon_Behaviour *pxReferencedTree = GetChildForState(GetCurrentState());
        if (pxReferencedTree != NULL) {
            bOk = pxReferencedTree->Activate();
        } else {
            bOk = false;
        }
    }

    return bOk;
}

// match: 0x014AB2F0
// Sniper2_Behaviour_BTM_Cover::Update
void Sniper2_Behaviour_BTM_Cover::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    Axon_Behaviour *pxCurrentlyActiveChild = GetChildForState(GetCurrentState());
    if (pxCurrentlyActiveChild != NULL) {
        pxCurrentlyActiveChild->DoUpdate(fTimeslice);
        if (pxCurrentlyActiveChild->IsFinished()) {
            OnStateFinished(pxCurrentlyActiveChild->IsInError());
            pxCurrentlyActiveChild = NULL;
        } else if (GetPendingState() != NUM_COVER_STATES && pxCurrentlyActiveChild->DoCanBeTerminated()) {
            OnStateFinished(pxCurrentlyActiveChild->IsInError());
            pxCurrentlyActiveChild = NULL;
        } else {
            return;
        }
    }

    Axon_Behaviour *pxNewChild = GetChildForState(GetCurrentState());
    while (pxNewChild == NULL) {
        if (GetCurrentState() == COVER_STATE_INVALID) {
            SetFinished(true);
            return;
        }

        OnStateFinished(false);
        pxNewChild = GetChildForState(GetCurrentState());
    }

    while (true) {
        bool bActivateSucceeded = true;
        bool bChildInError = false;
        if (pxNewChild != NULL) {
            bActivateSucceeded = pxNewChild->Activate();
            bChildInError = pxNewChild->IsInError();
            if (bActivateSucceeded && !pxNewChild->IsFinished()) {
                return;
            }
        } else if (GetCurrentState() == COVER_STATE_INVALID) {
            SetFinished(true);
            return;
        }

        OnStateFinished(!bActivateSucceeded || bChildInError);
        pxNewChild = GetChildForState(GetCurrentState());
    }
}

// match: 0x014AB5B0
// Sniper2_Behaviour_BTM_Cover::DoUpdate
void Sniper2_Behaviour_BTM_Cover::DoUpdate(const float fTimeslice)
{
    if (!HasActivateBeenCalled()) {
        return;
    }

    Update(fTimeslice);
}

// match: 0x014AB630
// Sniper2_Behaviour_BTM_Cover::DoPause
void Sniper2_Behaviour_BTM_Cover::DoPause()
{
    if (!HasActivateBeenCalled() || IsPaused()) {
        return;
    }

    Axon_Behaviour *pxCurrentChild = GetChildForState(GetCurrentState());
    if (pxCurrentChild != NULL && pxCurrentChild->HasActivateBeenCalled() && !pxCurrentChild->IsPaused()) {
        pxCurrentChild->DoDeactivate();
        m_eState = COVER_STATE_INVALID;
        m_ePendingState = NUM_COVER_STATES;
        SetFinished(true);
    }

    Axon_Behaviour *pxChild = GetChild();
    while (pxChild != NULL) {
        pxChild->DoPause();
        pxChild = pxChild->GetSibling();
    }

    Pause();
}

// match: 0x014AB7D0
// Sniper2_Behaviour_BTM_Cover::PostLoadInitialise
void Sniper2_Behaviour_BTM_Cover::PostLoadInitialise()
{
    Axon_Behaviour::PostLoadInitialise();
    if (!GetChild()) {
        const Axon_BehaviourParams &xParams = GetParams();
        HandleParams(&xParams);
    }
}

// match: 0x014AB870
// Sniper2_Behaviour_BTM_Cover::CanTerminate
bool Sniper2_Behaviour_BTM_Cover::CanTerminate() const
{
    return GetCurrentState() == COVER_STATE_INVALID;
}

// match: 0x014AB8D0
// Sniper2_Behaviour_BTM_Cover::RequestTerminate
void Sniper2_Behaviour_BTM_Cover::RequestTerminate()
{
    if (GetProjectBrain().IsReactingToGrenade()) {
        RequestState(COVER_STATE_INVALID);
    } else {
        switch (GetCurrentState()) {
        case COVER_STATE_ENTER:
        case COVER_STATE_IN:
        case COVER_STATE_EMERGING:
        case COVER_STATE_EMERGED:
        case COVER_STATE_RETURNING:
            RequestState(COVER_STATE_EXIT);
            break;
        default:
            return;
        }
    }

    if (GetPendingState() == NUM_COVER_STATES) {
        Axon_Behaviour *pxNewChild = GetChildForState(GetCurrentState());
        while (GetCurrentState() != COVER_STATE_INVALID) {
            bool bActivateSucceeded = true;
            bool bChildInError = false;
            if (pxNewChild != NULL) {
                bActivateSucceeded = pxNewChild->Activate();
                bChildInError = pxNewChild->IsInError();
                if (bActivateSucceeded && !pxNewChild->IsFinished()) {
                    break;
                }
            }

            OnStateFinished(!bActivateSucceeded || bChildInError);
            pxNewChild = GetChildForState(GetCurrentState());
        }

        if (GetCurrentState() == COVER_STATE_INVALID) {
            SetFinished(true);
        }
    }
}

// match: 0x014ABAA0
// Sniper2_Behaviour_BTM_Cover::RenderDebugInfo
void Sniper2_Behaviour_BTM_Cover::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "M: %s: %s", GetParams().GetName(), s_aszStateStrings[GetCurrentState()]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x014ABBB0
// Sniper2_Behaviour_BTM_Cover::GetChildForState
Axon_Behaviour *Sniper2_Behaviour_BTM_Cover::GetChildForState(Sniper2_Behaviour_BTM_Cover::State eState)
{
    if (!GetParams().IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTM_COVER)) {
        return NULL;
    }

    const Sniper2_BehaviourParams_BTM_Cover &xParams = static_cast<const Sniper2_BehaviourParams_BTM_Cover &>(GetParams());
    unsigned int uBTID = 0u;
    switch (eState) {
    case COVER_STATE_ENTER:
        uBTID = xParams.m_uEnterCoverBTHash;
        break;
    case COVER_STATE_IN:
        uBTID = xParams.m_uInCoverBTHash;
        break;
    case COVER_STATE_EMERGING:
        uBTID = xParams.m_uEmergeFromBTHash;
        break;
    case COVER_STATE_EMERGED:
        uBTID = xParams.m_uEmergedBTHash;
        break;
    case COVER_STATE_RETURNING:
        uBTID = xParams.m_uReturnToBTHash;
        break;
    case COVER_STATE_EXIT:
        uBTID = xParams.m_uExitCoverBTHash;
        break;
    default:
        break;
    }

    Axon_Behaviour *pxChild = GetChild();
    while (pxChild != NULL) {
        if (pxChild->GetBTHashID() == uBTID) {
            return pxChild;
        }
        pxChild = pxChild->GetSibling();
    }

    return NULL;
}

// match: 0x014ABD80
// Sniper2_Behaviour_BTM_Cover::RequestState
void Sniper2_Behaviour_BTM_Cover::RequestState(Sniper2_Behaviour_BTM_Cover::State eState)
{
    if (eState == GetCurrentState() && eState != COVER_STATE_EXIT) {
        return;
    }

    Axon_Behaviour *pxCurrentChild = GetChildForState(GetCurrentState());
    if (pxCurrentChild != NULL) {
        if (pxCurrentChild->IsFinished() || pxCurrentChild->DoCanBeTerminated()) {
            pxCurrentChild->DoDeactivate();
            pxCurrentChild = NULL;
            m_eState = eState;
            m_ePendingState = NUM_COVER_STATES;
        } else {
            pxCurrentChild->DoRequestTerminate();
            m_ePendingState = eState;
        }
        return;
    }

    m_eState = eState;
    m_ePendingState = NUM_COVER_STATES;
}





























































































































// match: 0x014ABE90
// Sniper2_Behaviour_BTM_Cover::OnStateFinished
void Sniper2_Behaviour_BTM_Cover::OnStateFinished(bool bInError)
{
    if (GetPendingState() != NUM_COVER_STATES) {
        RequestState(GetPendingState());
        return;
    }

    if (bInError) {
        switch (GetCurrentState()) {
        case COVER_STATE_ENTER: {
            SetInError(true);
            RequestState(COVER_STATE_INVALID);
            break;
        }
        case COVER_STATE_IN:
        case COVER_STATE_EMERGING:
        case COVER_STATE_EMERGED:
        case COVER_STATE_RETURNING: {
            SetInError(true);
            RequestState(COVER_STATE_EXIT);
            break;
        }
        case COVER_STATE_EXIT: {
            SetInError(true);
            RequestState(COVER_STATE_INVALID);
            break;
        }
        default: {














            ASURA_ASSERT(0, "State 'invalid' finished in error? Really?!");
            break;
        }
        }
        return;
    }

    switch (GetCurrentState()) {
    case COVER_STATE_ENTER: {
        RequestState(COVER_STATE_IN);
        break;
    }
    case COVER_STATE_IN: {
        if (GetChildForState(COVER_STATE_EMERGING)) {
            RequestState(COVER_STATE_EMERGING);
        } else {
            RequestState(COVER_STATE_EXIT);
        }
        break;
    }
    case COVER_STATE_EMERGING: {
        RequestState(COVER_STATE_EMERGED);
        break;
    }
    case COVER_STATE_EMERGED: {
        RequestState(COVER_STATE_RETURNING);
        break;
    }
    case COVER_STATE_RETURNING: {
        RequestState(COVER_STATE_IN);
        break;
    }
    case COVER_STATE_EXIT: {
        RequestState(COVER_STATE_INVALID);
        break;
    }
    default: {




















        ASURA_ASSERT(0, "'Invalid' state finished?\n");
        break;
    }
    }
}

// match: 0x014AC170
// Sniper2_Behaviour_BTM_Cover::GetProjectBrain
Axon_Project_Brain &Sniper2_Behaviour_BTM_Cover::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}
