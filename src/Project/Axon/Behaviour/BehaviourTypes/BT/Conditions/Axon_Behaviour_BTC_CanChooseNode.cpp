#include "Axon_Behaviour_BTC_CanChooseNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanChooseNode.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_PickItems.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_ScoreItems.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"

























// match: 0x01831EF0
// Axon_Behaviour_BTC_CanChooseNode::Axon_Behaviour_BTC_CanChooseNode
Axon_Behaviour_BTC_CanChooseNode::Axon_Behaviour_BTC_CanChooseNode(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_NODE, xBrain)
    , m_uCachedResultGuid(999u)
{
}
// match: 0x01832090
// Axon_Behaviour_BTC_CanChooseNode::IsBaseOrDerivativeOf
bool Axon_Behaviour_BTC_CanChooseNode::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01832110
// stop: relocation CRC 0x46454370 vs 0x2216C077 (data CRC and all instructions/referents identical; ucIgnore scope 5 vs 6)
// Axon_Behaviour_BTC_CanChooseNode::ReadFromChunkStream
void Axon_Behaviour_BTC_CanChooseNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_CanChooseNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2u) {
        return;
    }

    if (uVersion == 1u) {
        unsigned int uNumScoreItems;
        xStream >> uNumScoreItems;

        for (unsigned int u = 0u; u < uNumScoreItems; ++u) {
            unsigned int uScoreItemType;
            xStream >> uScoreItemType;

            Axon_ChooseNode_ScoreItem *pxScoreItem = Axon_ChooseNode_ScoreItem::Create(uScoreItemType);
            if (pxScoreItem != NULL) {
                pxScoreItem->ReadFromChunkStream(xStream);
            }
        }

        Asura_Blackboard_Var_Ref xBlackboardVarNode;
        xStream >> xBlackboardVarNode.m_uBlackboardTemplateHashID;
        xStream >> xBlackboardVarNode.m_uBlackboardVarHashID;
    } else {
        unsigned int uNodeType;
        unsigned int uNodeGuid;
        xStream >> uNodeType;
        xStream >> uNodeGuid;
    }
}

// match: 0x018323C0
// Axon_Behaviour_BTC_CanChooseNode::WriteToChunkStream
void Axon_Behaviour_BTC_CanChooseNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01832430
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Axon_Behaviour_BTC_CanChooseNode::DoCheckCondition
bool Axon_Behaviour_BTC_CanChooseNode::DoCheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    if (CanCheckCondition()) {
        SetConditionResult(CheckCondition(eContext));
        OnConditionChecked();
        return GetConditionResult();
    } else if (eContext == Axon_Behaviour_BTC_Base::CCC_CAN_RUN) {
        return GetConditionResult();
    } else if (GetConditionResult()) {
        const Axon_BehaviourParams &xParams = GetParams();
        if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_CAN_CHOOSE_NODE)) {
            return false;
        }

        const Axon_BehaviourParams_BTC_CanChooseNode &xCNParams = static_cast<const Axon_BehaviourParams_BTC_CanChooseNode &>(xParams);
        if (xCNParams.m_pxObjectTypeScoreItem == NULL || xCNParams.m_pxObjectTypeScoreItem->GetType() != 8u) {
            return false;
        }

        Axon_ChooseNode_ScoreItem_ObjectType &xOTScoreItem = static_cast<Axon_ChooseNode_ScoreItem_ObjectType &>(*xCNParams.m_pxObjectTypeScoreItem);

        Asura_GuidAndUserData xGnT(m_uCachedResultGuid, xOTScoreItem.GetObjectClassification());
        return xCNParams.m_xNode.SetValue(*this, Asura_Any_Type(xGnT), Asura_Any_Type::s_xEmpty);
    } else {
        return false;
    }
}

// match: 0x01832670
// Axon_Behaviour_BTC_CanChooseNode::RenderDebugInfo
void Axon_Behaviour_BTC_CanChooseNode::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}








































// match: 0x01832760
// Axon_Behaviour_BTC_CanChooseNode::ChooseNode
bool Axon_Behaviour_BTC_CanChooseNode::ChooseNode(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    m_uCachedResultGuid = 999u;

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_CAN_CHOOSE_NODE)) {
        return false;
    }

    const Axon_BehaviourParams_BTC_CanChooseNode &xCNParams = static_cast<const Axon_BehaviourParams_BTC_CanChooseNode &>(xParams);
    if (xCNParams.m_pxObjectTypeScoreItem == NULL || xCNParams.m_pxObjectTypeScoreItem->GetType() != 8u) {
        return false;
    }

    Axon_ChooseNode_ScoreItem_ObjectType &xOTScoreItem = static_cast<Axon_ChooseNode_ScoreItem_ObjectType &>(*xCNParams.m_pxObjectTypeScoreItem);

    bool bInitialisedOk = xOTScoreItem.PreScoreInitialise(*this);
    for (Axon_BehaviourParams_BTC_CanChooseNode::ScoreItemCollection::ConstIterator xScoreItemIter = xCNParams.m_xScoreItems.BeginIteration();
         xScoreItemIter.IsIterating() && bInitialisedOk;
         xScoreItemIter.Next()) {
        bInitialisedOk &= xScoreItemIter.GetData()->PreScoreInitialise(*this);
    }

    bInitialisedOk &= (xCNParams.m_pxPickItem != NULL && xCNParams.m_pxPickItem->PrePickInitialise(*this));
    if (!bInitialisedOk) {
        return false;
    }

    Asura_Any_Type xAny;
    float fMaxRange;
    if (!xCNParams.m_xCollectionMaxRange.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) ||
        !xAny.CopyTo<float>(fMaxRange)) {
        return false;
    }

    Asura_Vector_3 xBasePosition;
    if (!xCNParams.m_xCollectionPosition.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) ||
        !xAny.CopyTo<Asura_Vector_3>(xBasePosition)) {
        return false;
    }










    const unsigned int uMaxNumODs = xOTScoreItem.GetMaxObjectCount();
    unsigned int uNumODs = 0u;
    Axon_ChooseNode_ObjectData *pxODs = new Axon_ChooseNode_ObjectData[uMaxNumODs];
    if (pxODs == NULL) {
        return false;
    }

    xOTScoreItem.BuildObjectDataList(*this, fMaxRange, xBasePosition, pxODs, uNumODs, uMaxNumODs);
    xOTScoreItem.PostScoreShutdown();

    for (Axon_BehaviourParams_BTC_CanChooseNode::ScoreItemCollection::ConstIterator xScoreItemIter = xCNParams.m_xScoreItems.BeginIteration();
         xScoreItemIter.IsIterating();
         xScoreItemIter.Next()) {
        const Axon_ChooseNode_ScoreItem *pxScoreItem = xScoreItemIter.GetData();
        unsigned int uODIndex = 0u;
        while (uODIndex < uNumODs) {
            Axon_ChooseNode_ObjectData &xOD = pxODs[uODIndex];
            const float fNodeScore = pxScoreItem->GetScore(*this, xOD);
            if (fNodeScore >= 0.0f) {
                xOD.AddToScore(fNodeScore);
                ++uODIndex;
            } else {
                pxODs[uODIndex] = pxODs[--uNumODs];
            }
        }
    }

    for (Axon_BehaviourParams_BTC_CanChooseNode::ScoreItemCollection::ConstIterator xScoreItemIter = xCNParams.m_xScoreItems.BeginIteration();
         xScoreItemIter.IsIterating();
         xScoreItemIter.Next()) {
        xScoreItemIter.GetData()->PostScoreShutdown();
    }

    if (uNumODs > 0u) {
        unsigned int uChosenIndex;
        if (xCNParams.m_pxPickItem->Pick(pxODs, uNumODs, uChosenIndex)) {
            m_uCachedResultGuid = pxODs[uChosenIndex].GetServerEntity()->GetGuid();
            delete[] pxODs;

            if (eContext == Axon_Behaviour_BTC_Base::CCC_CAN_RUN) {
                return true;
            } else {
                Asura_GuidAndUserData xGnT(m_uCachedResultGuid, xOTScoreItem.GetObjectClassification());
                return xCNParams.m_xNode.SetValue(*this, Asura_Any_Type(xGnT), Asura_Any_Type::s_xEmpty);
            }
        } else {
            delete[] pxODs;
            return false;
        }
    } else {
        delete[] pxODs;
        return false;
    }
}
