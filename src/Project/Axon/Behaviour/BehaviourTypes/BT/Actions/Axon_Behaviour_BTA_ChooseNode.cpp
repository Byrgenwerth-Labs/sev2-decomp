#include "Axon_Behaviour_BTA_ChooseNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_ChooseNode.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_PickItems.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_ScoreItems.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Rendering/Asura_Font_System.h"































// match: 0x01813B70
Axon_Behaviour_BTA_ChooseNode::Axon_Behaviour_BTA_ChooseNode(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE, xBrain)
{
}
// match: 0x01813CA0
bool Axon_Behaviour_BTA_ChooseNode::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    const bool bChosenNode = ChooseNode();
    SetFinished(true);
    SetInError(!bChosenNode);
    return bChosenNode;
}
// match: 0x01813D40
bool Axon_Behaviour_BTA_ChooseNode::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01813DC0
// stop: CRC: $LN +1: the then-branch on lines 78..79 is empty and its else if starts on line 80 (its jmp and block record; exact CRC and line table that way); held for the ruling on empty blocks
void Axon_Behaviour_BTA_ChooseNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_ChooseNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2u) { return; }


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
    }
    else {

        unsigned int uNodeType;
        xStream >> uNodeType;
        unsigned int uNodeGuid;
        xStream >> uNodeGuid;
    }
}
// match: 0x01814070
void Axon_Behaviour_BTA_ChooseNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x018140E0
void Axon_Behaviour_BTA_ChooseNode::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x018141D0
bool Axon_Behaviour_BTA_ChooseNode::ChooseNode()
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE)) {

        return false;
    }


    const Axon_BehaviourParams_BTA_ChooseNode &xCNParams = static_cast<const Axon_BehaviourParams_BTA_ChooseNode &>(xParams);
    if (xCNParams.m_pxObjectTypeScoreItem == NULL || xCNParams.m_pxObjectTypeScoreItem->GetType() != 8u) {

        return false;
    }

    Axon_ChooseNode_ScoreItem_ObjectType &xOTScoreItem = *static_cast<Axon_ChooseNode_ScoreItem_ObjectType *>(xCNParams.m_pxObjectTypeScoreItem);


    bool bInitialisedOk = xOTScoreItem.PreScoreInitialise(*this);
    for (Axon_BehaviourParams_BTA_ChooseNode::ScoreItemCollection::ConstIterator xScoreItemIter = xCNParams.m_xScoreItems.BeginIteration();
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
    if (!xCNParams.m_xCollectionMaxRange.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<float>(fMaxRange)) {


        return false;
    }
    Asura_Vector_3 xBasePosition;
    if (!xCNParams.m_xCollectionPosition.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<Asura_Vector_3>(xBasePosition)) {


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










    for (Axon_BehaviourParams_BTA_ChooseNode::ScoreItemCollection::ConstIterator xScoreItemIter = xCNParams.m_xScoreItems.BeginIteration();
         xScoreItemIter.IsIterating();
         xScoreItemIter.Next()) {

        const Axon_ChooseNode_ScoreItem *pxScoreItem = xScoreItemIter.GetData();

        for (unsigned int uODIndex = 0u; uODIndex < uNumODs; ) {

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

    for (Axon_BehaviourParams_BTA_ChooseNode::ScoreItemCollection::ConstIterator xScoreItemIter = xCNParams.m_xScoreItems.BeginIteration();
         xScoreItemIter.IsIterating();
         xScoreItemIter.Next()) {

        xScoreItemIter.GetData()->PostScoreShutdown();
    }


    if (uNumODs > 0u) {

        unsigned int uChosenIndex;
        if (xCNParams.m_pxPickItem->Pick(pxODs, uNumODs, uChosenIndex)) {

            const unsigned int uWinningGuid = pxODs[uChosenIndex].GetServerEntity()->GetGuid();

            delete[] pxODs;


            Asura_GuidAndUserData xGnT(uWinningGuid, xOTScoreItem.GetObjectClassification());
            return xCNParams.m_xNode.SetValue(*this, Asura_Any_Type(xGnT), Asura_Any_Type::s_xEmpty);

        } else {



            delete[] pxODs;

            return false;
        }

    } else {





















        delete[] pxODs;
        return false;
    }
}
