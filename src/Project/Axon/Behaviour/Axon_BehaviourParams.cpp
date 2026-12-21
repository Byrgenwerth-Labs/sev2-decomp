#include "Behaviour/Axon_BehaviourParams.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_HashTable.h"


#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2AttractorEnRoute.h"
#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Node.h"
#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Spline.h"
#include "Behaviour/BehaviourParamsTypes/BT/Axon_BehaviourParams_BT_Base.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_ChooseNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Dbg_Breakpoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_ExitGamescene.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_FollowActor.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Idle.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_LeaveGS2Node.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_LookAt.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_MoveAwayFrom.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_MoveTo.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlayAnim.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlayDialogue.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlayMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlaySoundEvent.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_SetBlackboardVar.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_TeleportTo.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_TurnTo.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseCoverpoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseGS2.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseGuardZone.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Wander.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_AND.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanChooseNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanPathfindBetween.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanPlayMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanSee.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Condition.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_False.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_HasThreat.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_HealthCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LOFCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LookDirectionCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LOSCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_NOT.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_OR.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_OrientationCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_PhysicsCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_PlayingMove.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_ProvidesCoverFrom.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_RangeCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_True.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_WaypointZoneCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_AlwaysFail.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_AlwaysSucceed.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Blackboard.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_Breakpoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_LockNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Loop.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_ModifyPathFind.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_SendMessages.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_SetBlackboardVar.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Speed.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Stopwatch.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Timer.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_TimerFilter.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Continuous.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Parallel.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Priority.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Probability.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Reference.h"
#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Sentinel.h"


























// data: 0x01E6AE28
const Axon_BehaviourParams Axon_BehaviourParams::s_xEmptyParams(0, 0);















// match: 0x017F6C10
// Axon_BehaviourParams::Axon_BehaviourParams
Axon_BehaviourParams::Axon_BehaviourParams(const unsigned int uBehaviourType)
    : m_uPerTreeUniqueID(0u), m_uParamsType(AXON_BP_TYPE_BLANK), m_uBehaviourType(uBehaviourType), m_pxParent(NULL), m_pxChild(NULL), m_pxSibling(NULL), m_bEnabled(true), m_bRequestUpdateOnFinish(false)
{
}















// match: 0x017F6E10
// Axon_BehaviourParams::Axon_BehaviourParams
Axon_BehaviourParams::Axon_BehaviourParams(const unsigned int uParamsType, const unsigned int uBehaviourType)
    : m_uPerTreeUniqueID(0u), m_uParamsType(uParamsType), m_uBehaviourType(uBehaviourType), m_pxParent(NULL), m_pxChild(NULL), m_pxSibling(NULL), m_bEnabled(true), m_bRequestUpdateOnFinish(false)
{
}
// match: 0x017F6EB0
Axon_BehaviourParams::~Axon_BehaviourParams()
{
    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        UnlinkChild(pxChild);
        delete pxChild;
        pxChild = GetChild();
    }
}
// match: 0x017F6FE0
void Axon_BehaviourParams::DoAllocatePerTreeUniqueID(Axon_BehaviourTree *pxBT, Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > &xUniqueIDMappings)
{
    const unsigned int uOldUniqueID = m_uPerTreeUniqueID;
    AllocatePerTreeUniqueID(pxBT);
    if (uOldUniqueID != 0u)
    {
        xUniqueIDMappings.Insert(uOldUniqueID, m_uPerTreeUniqueID);
    }

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        pxChild->DoAllocatePerTreeUniqueID(pxBT, xUniqueIDMappings);
        pxChild = pxChild->GetSibling();
    }




}
// match: 0x017F70E0
void Axon_BehaviourParams::AllocatePerTreeUniqueID(Axon_BehaviourTree *pxBT)
{
    m_uPerTreeUniqueID = pxBT->AllocateNewNodeID();
}
// match: 0x017F7190
Axon_BehaviourParams *Axon_BehaviourParams::DoFindByUniqueID(unsigned int uID)
{







    if (GetPerTreeUniqueID() == uID)
    {



        return this;
    }

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        Axon_BehaviourParams *pxFoundParams = pxChild->DoFindByUniqueID(uID);
        if (pxFoundParams != NULL)
        {



            return pxFoundParams;
        }
        pxChild = pxChild->GetSibling();
    }




    return NULL;
}
// match: 0x017F7280
const Axon_BehaviourParams *Axon_BehaviourParams::DoFindByUniqueID(unsigned int uID) const
{







    if (GetPerTreeUniqueID() == uID)
    {



        return this;
    }

    const Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        const Axon_BehaviourParams *pxFoundParams = pxChild->DoFindByUniqueID(uID);
        if (pxFoundParams != NULL)
        {



            return pxFoundParams;
        }
        pxChild = pxChild->GetSibling();
    }




    return NULL;
}
// match: 0x017F7330
unsigned int Axon_BehaviourParams::GetNumChildren(const bool bOnlyDirectChildren) const
{
    unsigned int uChildren = 0u;

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        ++uChildren;

        if (!bOnlyDirectChildren)
        {
            uChildren += pxChild->GetNumChildren(false);
        }

        pxChild = pxChild->GetSibling();
    }

    return uChildren;
}
// match: 0x017F73E0
bool Axon_BehaviourParams::DoHandleMessage(const Asura_Message *pxMessage)
{
    bool bReturnValue = HandleMessage(pxMessage);

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        bReturnValue |= pxChild->DoHandleMessage(pxMessage);
        pxChild = pxChild->GetSibling();
    }

    return bReturnValue;
}
// match: 0x017F74A0
Axon_BehaviourParams *Axon_BehaviourParams::ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream, bool &bOk)
{



    if (!bOk) { return NULL; }

    unsigned int uTreeChunkVersion;
    xStream >> uTreeChunkVersion;
    if (uTreeChunkVersion == uCURRENT_TREE_CHUNK_VERSION)
    {
        unsigned int uParamType;
        xStream >> uParamType;
        unsigned int uBehaviourType;
        xStream >> uBehaviourType;

        if (uParamType != 0u && uBehaviourType != 0u)
        {

            Axon_BehaviourParams *pxParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
            if (pxParams == NULL)
            {
                bOk = false;
                return NULL;
            }


            unsigned int uNumChildren;
            xStream >> uNumChildren;
            while (uNumChildren-- && bOk)
            {
                Axon_BehaviourParams *pxChild = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);
                if (pxChild != NULL)
                {
                    pxParams->LinkChild(pxChild);
                }
                else
                {
                    bOk = false;
                    return pxParams;
                }
            }

            if (bOk)
            {

                pxParams->ReadFromChunkStream(xStream);
            }

            return pxParams;
        }
        else
        {
            return NULL;
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams::ReadTreeFromChunkStream - unhandled tree chunk version (%u)", uTreeChunkVersion);
        return NULL;
    }
}
// match: 0x017F7760
void Axon_BehaviourParams::WriteTreeToChunkStream(const Axon_BehaviourParams *pxBehaviourParams, Asura_Chunk_Stream &xStream)
{


    xStream << uCURRENT_TREE_CHUNK_VERSION;

    if (pxBehaviourParams != NULL)
    {

        xStream << pxBehaviourParams->GetParamsType();
        xStream << pxBehaviourParams->GetBehaviourType();


        xStream << pxBehaviourParams->GetNumChildren(true);
        Axon_BehaviourParams *pxChild = pxBehaviourParams->GetChild();
        while (pxChild != NULL)
        {
            Axon_BehaviourParams::WriteTreeToChunkStream(pxChild, xStream);
            pxChild = pxChild->GetSibling();
        }


        pxBehaviourParams->WriteToChunkStream(xStream);
    }
    else
    {
        xStream << 0;
        xStream << 0;
    }
}
// match: 0x017F78F0
void Axon_BehaviourParams::CreateTreeFromChunkStream(Asura_Chunk_Stream &xStream, Axon_BehaviourParams *&pxBehaviourParams)
{
    ASURA_ASSERT(pxBehaviourParams == NULL, "Axon_BehaviourParams::CreateTreeFromChunkStream - should not already have parameters");

    int iVersion;
    xStream >> iVersion;

    if (iVersion == 0)
    {
        unsigned int uParamType;
        xStream >> uParamType;
        unsigned int uBehaviourType;
        xStream >> uBehaviourType;

        pxBehaviourParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
        if (pxBehaviourParams != NULL)
        {
            pxBehaviourParams->ReadFromChunkStream(xStream);
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams::CreateTreeFromChunkStream - unhandled master chunk version (%d)", iVersion);
    }
}
// match: 0x017F7B10
Axon_BehaviourParams *Axon_BehaviourParams::ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uParamType;
    xStream >> uParamType;
    unsigned int uBehaviourType;
    xStream >> uBehaviourType;

    if (uParamType != 0u && uBehaviourType != 0u)
    {
        Axon_BehaviourParams *pxParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
        if (pxParams == NULL) { return NULL; }
        pxParams->ReadFromChunkStream(xStream);

        unsigned int uNumChildren;
        xStream >> uNumChildren;
        while (uNumChildren--)
        {
            Axon_BehaviourParams *pxChild = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream);
            pxParams->LinkChild(pxChild);
        }

        return pxParams;
    }
    else
    {
        return NULL;
    }
}
// match: 0x017F7CB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams *Axon_BehaviourParams::Create(const unsigned int uParamType, const unsigned int uBehaviourType) {
    Axon_BehaviourParams *pxBehaviourParams = Project_Create(uParamType, uBehaviourType);
    if (pxBehaviourParams != NULL)
    {
        return pxBehaviourParams;
    }

    switch (uParamType)
    {
        case AXON_BP_TYPE_BLANK: return new Axon_BehaviourParams(uBehaviourType);

        case AXON_BP_TYPE_GS2_NODE: return new Axon_BehaviourParams_GS2Node(uBehaviourType);
        case AXON_BP_TYPE_GS2_SPLINE: return new Axon_BehaviourParams_GS2Spline(uBehaviourType);
        case AXON_BP_TYPE_GS2_ATTRACTOR_ENROUTE: return new Axon_BehaviourParams_GS2AttractorEnRoute(uBehaviourType);

        case AXON_BP_TYPE_BTA_CHOOSE_NODE: return new Axon_BehaviourParams_BTA_ChooseNode(uBehaviourType);
        case AXON_BP_TYPE_BTA_DBG_BREAKPOINT: return new Axon_BehaviourParams_BTA_Dbg_Breakpoint(uBehaviourType);
        case AXON_BP_TYPE_BTA_DBG_OUTPUT_TO_ACTOR: return new Axon_BehaviourParams_BTA_Dbg_OutputToActor(uBehaviourType);
        case AXON_BP_TYPE_BTA_DBG_OUTPUT_TO_LOG: return new Axon_BehaviourParams_BTA_Dbg_OutputToLog(uBehaviourType);
        case AXON_BP_TYPE_BTA_EXIT_GAMESCENE: return new Axon_BehaviourParams_BTA_ExitGamescene(uBehaviourType);
        case AXON_BP_TYPE_BTA_EXPR_SET_VARIABLE: return new Axon_BehaviourParams_BTA_ExprSetVariable(uBehaviourType);
        case AXON_BP_TYPE_BTA_FOLLOW_ACTOR: return new Axon_BehaviourParams_BTA_FollowActor(uBehaviourType);
        case AXON_BP_TYPE_BTA_IDLE: return new Axon_BehaviourParams_BTA_Idle(uBehaviourType);
        case AXON_BP_TYPE_BTA_LEAVE_GS2_NODE: return new Axon_BehaviourParams_BTA_LeaveGS2Node(uBehaviourType);
        case AXON_BP_TYPE_BTA_LOOK_AT: return new Axon_BehaviourParams_BTA_LookAt(uBehaviourType);
        case AXON_BP_TYPE_BTA_MOVE_AWAY_FROM: return new Axon_BehaviourParams_BTA_MoveAwayFrom(uBehaviourType);
        case AXON_BP_TYPE_BTA_MOVE_TO: return new Axon_BehaviourParams_BTA_MoveTo(uBehaviourType);
        case AXON_BP_TYPE_BTA_PLAY_ANIM: return new Axon_BehaviourParams_BTA_PlayAnim(uBehaviourType);

        case AXON_BP_TYPE_BTA_PLAY_DIALOGUE: return new Axon_BehaviourParams_BTA_PlayDialogue(uBehaviourType);

        case AXON_BP_TYPE_BTA_PLAY_MOVE: return new Axon_BehaviourParams_BTA_PlayMove(uBehaviourType);
        case AXON_BP_TYPE_BTA_PLAY_SOUND_EVENT: return new Axon_BehaviourParams_BTA_PlaySoundEvent(uBehaviourType);
        case AXON_BP_TYPE_BTA_SET_VARIABLE: return new Axon_BehaviourParams_BTA_SetVariable(uBehaviourType);
        case AXON_BP_TYPE_BTA_TURN_TO: return new Axon_BehaviourParams_BTA_TurnTo(uBehaviourType);
        case AXON_BP_TYPE_BTA_USE_COVERPOINT: return new Axon_BehaviourParams_BTA_UseCoverpoint(uBehaviourType);
        case AXON_BP_TYPE_BTA_USE_GS2: return new Axon_BehaviourParams_BTA_UseGS2(uBehaviourType);
        case AXON_BP_TYPE_BTA_USE_GUARD_ZONE: return new Axon_BehaviourParams_BTA_UseGuardZone(uBehaviourType);
        case AXON_BP_TYPE_BTA_WANDER: return new Axon_BehaviourParams_BTA_Wander(uBehaviourType);
        case AXON_BP_TYPE_BTA_TELEPORT_TO: return new Axon_BehaviourParams_BTA_TeleportTo(uBehaviourType);

        case AXON_BP_TYPE_BTC_AND: return new Axon_BehaviourParams_BTC_AND(uBehaviourType);
        case AXON_BP_TYPE_BTC_CAN_CHOOSE_NODE: return new Axon_BehaviourParams_BTC_CanChooseNode(uBehaviourType);
        case AXON_BP_TYPE_BTC_CAN_PATHFIND_BETWEEN: return new Axon_BehaviourParams_BTC_CanPathfindBetween(uBehaviourType);
        case AXON_BP_TYPE_BTC_CAN_PLAY_MOVE: return new Axon_BehaviourParams_BTC_CanPlayMove(uBehaviourType);
        case AXON_BP_TYPE_BTC_CAN_SEE: return new Axon_BehaviourParams_BTC_CanSee(uBehaviourType);
        case AXON_BP_TYPE_BTC_CONDITION: return new Axon_BehaviourParams_BTC_Condition(uBehaviourType);
        case AXON_BP_TYPE_BTC_EXPR_CONDITION: return new Axon_BehaviourParams_BTC_ExprCondition(uBehaviourType);
        case AXON_BP_TYPE_BTC_FALSE: return new Axon_BehaviourParams_BTC_False(uBehaviourType);
        case AXON_BP_TYPE_BTC_HAS_THREAT: return new Axon_BehaviourParams_BTC_HasThreat(uBehaviourType);
        case AXON_BP_TYPE_BTC_HEALTH_CHECK: return new Axon_BehaviourParams_BTC_HealthCheck(uBehaviourType);
        case AXON_BP_TYPE_BTC_LOF_CHECK: return new Axon_BehaviourParams_BTC_LOFCheck(uBehaviourType);
        case AXON_BP_TYPE_BTC_LOOK_DIRECTION_CHECK: return new Axon_BehaviourParams_BTC_LookDirectionCheck(uBehaviourType);
        case AXON_BP_TYPE_BTC_LOS_CHECK: return new Axon_BehaviourParams_BTC_LOSCheck(uBehaviourType);
        case AXON_BP_TYPE_BTC_NOT: return new Axon_BehaviourParams_BTC_NOT(uBehaviourType);
        case AXON_BP_TYPE_BTC_OR: return new Axon_BehaviourParams_BTC_OR(uBehaviourType);
        case AXON_BP_TYPE_BTC_ORIENTATION_CHECK: return new Axon_BehaviourParams_BTC_OrientationCheck(uBehaviourType);
        case AXON_BP_TYPE_BTC_PHYSICS_CHECK: return new Axon_BehaviourParams_BTC_PhysicsCheck(uBehaviourType);
        case AXON_BP_TYPE_BTC_PLAYING_MOVE: return new Axon_BehaviourParams_BTC_PlayingMove(uBehaviourType);
        case AXON_BP_TYPE_BTC_PROVIDES_COVER_FROM: return new Axon_BehaviourParams_BTC_ProvidesCoverFrom(uBehaviourType);
        case AXON_BP_TYPE_BTC_RANGE_CHECK: return new Axon_BehaviourParams_BTC_RangeCheck(uBehaviourType);
        case AXON_BP_TYPE_BTC_TRUE: return new Axon_BehaviourParams_BTC_True(uBehaviourType);
        case AXON_BP_TYPE_BTC_WAYPOINT_ZONE_CHECK: return new Axon_BehaviourParams_BTC_WaypointZoneCheck(uBehaviourType);

        case AXON_BP_TYPE_BTD_ALWAYS_FAIL: return new Axon_BehaviourParams_BTD_AlwaysFail(uBehaviourType);
        case AXON_BP_TYPE_BTD_ALWAYS_SUCCEED: return new Axon_BehaviourParams_BTD_AlwaysSucceed(uBehaviourType);
        case AXON_BP_TYPE_BTD_BLACKBOARD: return new Axon_BehaviourParams_BTD_Blackboard(uBehaviourType);
        case AXON_BP_TYPE_BTD_DBG_BREAKPOINT: return new Axon_BehaviourParams_BTD_Dbg_Breakpoint(uBehaviourType);
        case AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_ACTOR: return new Axon_BehaviourParams_BTD_Dbg_OutputToActor(uBehaviourType);
        case AXON_BP_TYPE_BTD_DBG_OUTPUT_TO_LOG: return new Axon_BehaviourParams_BTD_Dbg_OutputToLog(uBehaviourType);
        case AXON_BP_TYPE_BTD_EXPR_SET_VARIABLE: return new Axon_BehaviourParams_BTD_ExprSetVariable(uBehaviourType);
        case AXON_BP_TYPE_BTD_LOCK_NODE: return new Axon_BehaviourParams_BTD_LockNode(uBehaviourType);
        case AXON_BP_TYPE_BTD_LOOP: return new Axon_BehaviourParams_BTD_Loop(uBehaviourType);
        case AXON_BP_TYPE_BTD_MODIFY_PATH_FIND: return new Axon_BehaviourParams_BTD_ModifyPathFind(uBehaviourType);
        case AXON_BP_TYPE_BTD_SEND_MESSAGES: return new Axon_BehaviourParams_BTD_SendMessages(uBehaviourType);
        case AXON_BP_TYPE_BTD_SET_VARIABLE: return new Axon_BehaviourParams_BTD_SetVariable(uBehaviourType);
        case AXON_BP_TYPE_BTD_SPEED: return new Axon_BehaviourParams_BTD_Speed(uBehaviourType);
        case AXON_BP_TYPE_BTD_STOPWATCH: return new Axon_BehaviourParams_BTD_Stopwatch(uBehaviourType);
        case AXON_BP_TYPE_BTD_TIMER: return new Axon_BehaviourParams_BTD_Timer(uBehaviourType);
        case AXON_BP_TYPE_BTD_TIMER_FILTER: return new Axon_BehaviourParams_BTD_TimerFilter(uBehaviourType);

        case AXON_BP_TYPE_BTM_CONTINUOUS: return new Axon_BehaviourParams_BTM_Continuous(uBehaviourType);
        case AXON_BP_TYPE_BTM_PARALLEL: return new Axon_BehaviourParams_BTM_Parallel(uBehaviourType);
        case AXON_BP_TYPE_BTM_PROBABILITY: return new Axon_BehaviourParams_BTM_Probability(uBehaviourType);
        case AXON_BP_TYPE_BTM_REFERENCE: return new Axon_BehaviourParams_BTM_Reference(uBehaviourType);
        case AXON_BP_TYPE_BTM_SENTINEL: return new Axon_BehaviourParams_BTM_Sentinel(uBehaviourType);
        case AXON_BP_TYPE_BTM_SERIAL: return new Axon_BehaviourParams_BTM_Serial(uBehaviourType);

        default:
        {
            ASURA_ASSERT(false, "Axon_BehaviourParams::Create - could not create behaviour parameters");
            return NULL;
        }
    }
}
// match: 0x017F9F00
void Axon_BehaviourParams::LinkChild(Axon_BehaviourParams *pxBehaviourParams)
{
    if (pxBehaviourParams == NULL) { return; }

    pxBehaviourParams->m_pxParent = this;
    if (m_pxChild != NULL)
    {
        m_pxChild->LinkSibling(pxBehaviourParams);
    }
    else
    {
        m_pxChild = pxBehaviourParams;
    }
}
// match: 0x017F9F90
bool Axon_BehaviourParams::UnlinkChild(Axon_BehaviourParams *pxBehaviourParams)
{
    if (pxBehaviourParams == NULL) { return false; }

    pxBehaviourParams->m_pxParent = NULL;
    if (m_pxChild != NULL)
    {
        if (m_pxChild == pxBehaviourParams)
        {
            m_pxChild = m_pxChild->GetSibling();
            pxBehaviourParams->m_pxSibling = NULL;
            return true;
        }
        else
        {
            return m_pxChild->UnlinkSibling(pxBehaviourParams);
        }
    }

    return false;
}
// match: 0x017FA050
void Axon_BehaviourParams::LinkChildBefore(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild)
{
    if (pxNewChild == NULL || pxExistingChild == NULL) { return; }

    Axon_BehaviourParams *pxPrevChild = NULL;
    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != pxExistingChild)
    {
        pxPrevChild = pxChild;
        pxChild = pxChild->GetSibling();
    }

    if (pxPrevChild == NULL)
    {

        pxNewChild->m_pxParent = this;
        pxNewChild->m_pxSibling = GetChild();
        m_pxChild = pxNewChild;
    }
    else
    {
        LinkChildAfter(pxNewChild, pxPrevChild);
    }
}
// match: 0x017FA130
void Axon_BehaviourParams::LinkChildAfter(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild)
{
    if (pxNewChild == NULL || pxExistingChild == NULL) { return; }

    pxNewChild->m_pxParent = this;
    pxNewChild->m_pxSibling = pxExistingChild->m_pxSibling;
    pxExistingChild->m_pxSibling = pxNewChild;
}
// match: 0x017FA1A0
Axon_BehaviourParams *Axon_BehaviourParams::GetParentWithType(const unsigned int uParamsType) const
{
    if (m_pxParent == NULL) { return NULL; }

    if (m_pxParent->GetParamsType() == uParamsType) { return m_pxParent; }
    return m_pxParent->GetParentWithType(uParamsType);
}
// match: 0x017FA230
void Axon_BehaviourParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }



    if (uVersion == 8)
    {
        xStream >> m_uPerTreeUniqueID;
        xStream >> m_bEnabled;
        xStream >> m_bRequestUpdateOnFinish;







        Asura_String xString;
        xStream >> xString;
        xStream >> xString;
        bool bDummy;
        xStream >> bDummy;
        unsigned int uDummy;
        xStream >> uDummy;

    }
    else if (uVersion == 7)
    {
        xStream >> m_uPerTreeUniqueID;
        xStream >> m_bEnabled;







        Asura_String xString;
        xStream >> xString;
        xStream >> xString;
        bool bDummy;
        xStream >> bDummy;
        unsigned int uDummy;
        xStream >> uDummy;

    }
    else if (uVersion == 6)
    {
        xStream >> m_uPerTreeUniqueID;
        xStream >> m_bEnabled;











        Asura_String xString;
        xStream >> xString;
        xStream >> xString;
        bool bDummy;
        xStream >> bDummy;
        unsigned int uDummy;
        xStream >> uDummy;
        xStream >> uDummy;
        int iDummy;
        xStream >> iDummy;

    }
    else if (uVersion == 5)
    {
        xStream >> m_uPerTreeUniqueID;
        xStream >> m_bEnabled;






        Asura_String xString;
        xStream >> xString;
        xStream >> xString;
        bool bDummy;
        xStream >> bDummy;

    }
    else if (uVersion == 4)
    {
        xStream >> m_uPerTreeUniqueID;






        Asura_String xString;
        xStream >> xString;
        xStream >> xString;
        bool bDummy;
        xStream >> bDummy;

    }
    else if (uVersion == 3)
    {
        xStream >> m_uPerTreeUniqueID;





        Asura_String xString;
        bool bDummy;
        xStream >> xString;
        xStream >> bDummy;

    }






























































    else
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams::ReadFromChunkStream - version %u is only supported in tools", uVersion);
    }
}
// match: 0x017FA890
void Axon_BehaviourParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;




    xStream << m_uPerTreeUniqueID;
    xStream << m_bEnabled;
    xStream << m_bRequestUpdateOnFinish;







    Asura_String xString;
    xStream << xString;
    xStream << xString;
    xStream << false;
    xStream << 0u;

}
// match: 0x017FA9B0
void Axon_BehaviourParams::LinkSibling(Axon_BehaviourParams *pxBehaviourParams)
{
    if (m_pxSibling != NULL)
    {
        m_pxSibling->LinkSibling(pxBehaviourParams);
    }
    else
    {
        m_pxSibling = pxBehaviourParams;
    }
}
// match: 0x017FAA30
bool Axon_BehaviourParams::UnlinkSibling(Axon_BehaviourParams *pxBehaviourParams)
{
    if (m_pxSibling != NULL)
    {
        if (m_pxSibling == pxBehaviourParams)
        {
            m_pxSibling = m_pxSibling->GetSibling();
            pxBehaviourParams->m_pxSibling = NULL;
            return true;
        }
        else
        {
            return m_pxSibling->UnlinkSibling(pxBehaviourParams);
        }
    }

    return false;
}
