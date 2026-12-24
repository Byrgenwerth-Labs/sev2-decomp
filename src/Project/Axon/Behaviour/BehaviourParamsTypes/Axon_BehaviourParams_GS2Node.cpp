#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Node.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Set_Node_Params.h"
#include "Network/Asura_Message.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
























































// match: 0x01857920
Axon_BehaviourParams_GS2Node::Axon_BehaviourParams_GS2Node(const Axon_BehaviourParams_GS2Node &xNodeParams)
    : Axon_BehaviourParams(xNodeParams), m_bStopHere(xNodeParams.m_bStopHere), m_uAnimSet(xNodeParams.m_uAnimSet), m_iExitCondition(xNodeParams.m_iExitCondition), m_fMinExitWaitTime(xNodeParams.m_fMinExitWaitTime), m_fMaxExitWaitTime(xNodeParams.m_fMaxExitWaitTime)
{
}










// match: 0x01857B20
Axon_BehaviourParams_GS2Node::Axon_BehaviourParams_GS2Node(const unsigned int uBehaviourType)
    : Axon_BehaviourParams(AXON_BP_TYPE_GS2_NODE, uBehaviourType), m_bStopHere(false), m_uAnimSet(0xFFFFFFFFu), m_iExitCondition(0), m_fMinExitWaitTime(0.0f), m_fMaxExitWaitTime(0.0f)
{
    SetRequestUpdateOnFinish(true);
}










// match: 0x01857BE0
Axon_BehaviourParams_GS2Node::Axon_BehaviourParams_GS2Node(const unsigned int uParamsType, const unsigned int uBehaviourType)
    : Axon_BehaviourParams(uParamsType, uBehaviourType), m_bStopHere(false), m_uAnimSet(0xFFFFFFFFu), m_iExitCondition(0), m_fMinExitWaitTime(0.0f), m_fMaxExitWaitTime(0.0f)
{
    SetRequestUpdateOnFinish(true);
}
// match: 0x01857CA0
bool Axon_BehaviourParams_GS2Node::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_GS2_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01857D20
void Axon_BehaviourParams_GS2Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, 0xFFFFFFFFu))
    {


        ASURA_ASSERTF(false, "Axon_BehaviourParams_GS2Node::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read<bool>(0u, m_bStopHere);
    xReadHelper.Read<unsigned int>(0u, m_uAnimSet);
    xReadHelper.Read<int>(0u, m_iExitCondition);
    xReadHelper.Read<float>(0u, m_fMinExitWaitTime);
    xReadHelper.Read<float>(0u, m_fMaxExitWaitTime);

    if (xReadHelper.GetVersion() < 1u)
    {

        SetRequestUpdateOnFinish(true);
    }
}
// match: 0x01857EF0
void Axon_BehaviourParams_GS2Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bStopHere;
    xStream << m_uAnimSet;
    xStream << m_iExitCondition;
    xStream << m_fMinExitWaitTime;
    xStream << m_fMaxExitWaitTime;
}
// match: 0x01857FC0
bool Axon_BehaviourParams_GS2Node::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage->GetMsgID() == ASURA_MSG_AXON_GS2_SET_NODE_PARAMS)
    {
        const Axon_Msg_GS2_Set_Node_Params *pxSNPMsg = static_cast<const Axon_Msg_GS2_Set_Node_Params *>(pxMessage->GetData());

        if (pxSNPMsg->IsStopAtNodeSet())
        {
            m_bStopHere = pxSNPMsg->GetStopAtNode();
        }
        if (pxSNPMsg->IsAnimSetSet())
        {
            m_uAnimSet = pxSNPMsg->GetAnimSet();
        }
        if (pxSNPMsg->IsExitConditionSet())
        {
            m_iExitCondition = pxSNPMsg->GetExitCondition();
        }
        if (pxSNPMsg->IsMinExitWaitTimeSet())
        {
            m_fMinExitWaitTime = pxSNPMsg->GetMinExitWaitTime();
        }
        if (pxSNPMsg->IsMaxExitWaitTimeSet())
        {
            m_fMaxExitWaitTime = pxSNPMsg->GetMaxExitWaitTime();
        }

        return true;
    }
    else
    {
        return false;
    }
}
