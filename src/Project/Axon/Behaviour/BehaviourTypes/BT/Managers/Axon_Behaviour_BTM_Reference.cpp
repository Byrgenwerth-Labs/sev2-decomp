#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Reference.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Reference.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Axon_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"




























// match: 0x01854EC0
Axon_Behaviour_BTM_Reference::Axon_Behaviour_BTM_Reference(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_REFERENCE, xBrain)
    , m_uCurrentBTHashID(0u)
{
}
// match: 0x01855040
bool Axon_Behaviour_BTM_Reference::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTM_REFERENCE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018550C0
void Axon_Behaviour_BTM_Reference::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Reference::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        xStream >> m_uCurrentBTHashID;
    }
}
// match: 0x01855210
void Axon_Behaviour_BTM_Reference::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uCurrentBTHashID;
}
// match: 0x01855290
Axon_Behaviour::CanRunResult Axon_Behaviour_BTM_Reference::CanRun()
{
    Axon_Behaviour::CanRunResult eParentResult = Axon_Behaviour_BTM_Base::CanRun();
    if (eParentResult != Axon_Behaviour::KEEP_EVALUATING) return eParentResult;

    if (!CreateReferencedTree()) return Axon_Behaviour::CANNOT_RUN;

    Axon_Behaviour *pxReferencedTree = GetChild();
    return (pxReferencedTree != NULL) ? pxReferencedTree->CanRun() : Axon_Behaviour::KEEP_EVALUATING;
}






















// match: 0x01855360
bool Axon_Behaviour_BTM_Reference::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    bool bOk = CreateReferencedTree();

    Axon_Behaviour *pxReferencedTree = GetChild();
    if (bOk && pxReferencedTree != NULL) {

        bOk = pxReferencedTree->Activate();
        SetFinished(pxReferencedTree->IsFinished());
        SetInError(pxReferencedTree->IsInError());
    }
    else
    {
        SetFinished(true);
    }

    return bOk;
}
// match: 0x01855450
void Axon_Behaviour_BTM_Reference::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    Axon_Behaviour *pxReferencedTree = GetChild();
    if (pxReferencedTree != NULL) {

        SetFinished(pxReferencedTree->IsFinished());
        SetInError(pxReferencedTree->IsInError());

        return;
    }
    SetFinished(true);

}

// match: 0x01855500
void Axon_Behaviour_BTM_Reference::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);








    if (m_uCurrentBTHashID == 0u) {



        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "M: %s: *unset*", GetParams().GetName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

        return;
    }


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "M: %s: 0x%08X", GetParams().GetName(), m_uCurrentBTHashID);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;


}
// match: 0x018556B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTM_Reference::CreateReferencedTree()
{



    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTM_REFERENCE)) {

        return false;
    }

    const Axon_BehaviourParams_BTM_Reference &xRParams = static_cast<const Axon_BehaviourParams_BTM_Reference &>(xParams);

    bool bFoundTree = false;
    unsigned int uRequiredBTHash = 0u;

    Asura_Any_Expression::Context xContext(GetBrain().GetOwnerGuid(), *this);
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Axon_BehaviourParams_BTM_Reference::ExpressionAndTarget> > xIter = xRParams.m_xReferences.GetBegin();
        xIter.IsIterating();
        xIter.Next()) {

        const Axon_BehaviourParams_BTM_Reference::ExpressionAndTarget &xEnT = xIter.GetData();

        bool bResult;
        Asura_Any_Type xResult;

        if (xEnT.m_xExpression.IsEmpty() || (xEnT.m_xExpression.Evaluate(xResult, xContext) && xResult.CopyTo<bool>(bResult) && bResult)) {

            bFoundTree = true;
            uRequiredBTHash = xEnT.m_uTargetBTHash;
            break;
        }
    }

    if (!bFoundTree) {


        return false;
    }
    else if (uRequiredBTHash == m_uCurrentBTHashID) {


        return true;
    }
    else
    {



        DestroyAllChildren();

        m_uCurrentBTHashID = uRequiredBTHash;

        bool bOk = true;
        if (m_uCurrentBTHashID != 0u) {

            const Axon_BehaviourTree *pxBT = Axon_BehaviourTree_System::GetBT(m_uCurrentBTHashID);
            bOk = pxBT != NULL;
            if (bOk) {

                Axon_Behaviour *pxReferencedTree = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), m_uCurrentBTHashID, bOk);
                if (pxReferencedTree != NULL) {

                    if (bOk) {

                        LinkChild(pxReferencedTree);
                    }
                    else
                    {
                        GetBrain().DestroyBehaviour(pxReferencedTree);
                    }
                }
            }
            if (!bOk) {


                m_uCurrentBTHashID = 0u;
            }
        }
        return bOk;
    }
}
// match: 0x01855AB0
bool Axon_Behaviour_BTM_Reference::DestroyReferencedTree()
{

    if (HasActivateBeenCalled()) return false;

    DestroyAllChildren();
    m_uCurrentBTHashID = 0u;
    return true;
}
