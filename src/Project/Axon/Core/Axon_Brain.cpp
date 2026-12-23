#include "Core/Axon_Brain.h"
#include "AI/Asura_AI_Navigation.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_ModifyPathFind.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Attractor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Interface.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Node.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Spline.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement_Traversal.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_ChooseNode.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Dbg_Breakpoint.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_ExitGamescene.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_FollowActor.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Idle.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_LeaveGS2Node.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_LookAt.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_MoveAwayFrom.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_MoveTo.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_PlayAnim.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_PlayDialogue.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_PlayMove.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_PlaySoundEvent.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_SetBlackboardVar.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_TeleportTo.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_TurnTo.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_UseCoverpoint.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_UseGS2.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_UseGuardZone.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Wander.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_AND.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_CanChooseNode.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_CanPathfindBetween.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_CanPlayMove.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_CanSee.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Condition.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_False.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_HasThreat.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_HealthCheck.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_LOFCheck.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_LOSCheck.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_LookDirectionCheck.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_NOT.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_OR.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_OrientationCheck.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_PhysicsCheck.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_PlayingMove.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_ProvidesCoverFrom.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_RangeCheck.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_True.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_WaypointZoneCheck.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_AlwaysFail.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_AlwaysSucceed.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Blackboard.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Dbg_Breakpoint.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Dbg_OutputToActor.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Dbg_OutputToLog.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_LockNode.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Loop.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_ModifyPathFind.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_SendMessages.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_SetBlackboardVar.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Speed.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Stopwatch.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Timer.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_TimerFilter.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Continuous.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Parallel.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Priority.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Probability.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Reference.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Sentinel.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Scheduler.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_Brain_OwnerInterface.h"
#include "Core/Axon_HashIDs.h"
#include "Core/Axon_Messages.h"
#include "Core/Axon_System.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_LogFile.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/StaticMessages/BehaviourTrees/Axon_Msg_BT_Set_Behaviour_Tree.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Use_Node.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_Font_System.h"
#include "Visibility/Asura_Visibility_System.h"


// guess: declared in this file: Axon_Brain.obj is the first object that has them, after every header constant
const unsigned int uAXON_BRAIN_PHY_OBJ_TYPE_STACK_INIT_SIZE = 4;
const unsigned int uAXON_BP_PARAM_BEHAVIOURTREE_DEFAULT = 0x08B9412E;

























struct BehaviourData {
    /* 0x0000 */ unsigned int m_uType;
    /* 0x0004 */ unsigned int m_uSize;
    /* 0x0008 */ unsigned int m_uCount;
    /* 0x000C */ Asura_String m_xName;
};





class CmpBDSizeLargeToSmall {
public:
    // match: 0x01885220
    bool operator()(const BehaviourData &xLHS, const BehaviourData &xRHS) const
    {
        return xLHS.m_uSize > xRHS.m_uSize;
    }
};

























// data: 0x01E6B0B4
unsigned int Axon_Brain::s_uCurrentBehaviourID = 0;
// data: 0x01E6B0B8
Asura_ResizingMempool *Axon_Brain::s_pxSmallBehaviourMempool = NULL;
// data: 0x01E6B0BC
Asura_ResizingMempool *Axon_Brain::s_pxMediumBehaviourMempool = NULL;
// data: 0x01E6B0C0
Asura_ResizingMempool *Axon_Brain::s_pxLargeBehaviourMempool = NULL;
// data: 0x01E6B0C4
unsigned int Axon_Brain::s_uSmallAllocationCount = 0;
// data: 0x01E6B0C8
unsigned int Axon_Brain::s_uMediumAllocationCount = 0;
// data: 0x01E6B0CC
unsigned int Axon_Brain::s_uLargeAllocationCount = 0;



// data: 0x01E6B0E4
const Axon_Brain::SetParams Axon_Brain::s_xStandardSetParams(false, 0u);









// data: 0x01E6B0EC
Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > Axon_Brain::s_xBehaviourSizeTable(128u, NULL);
// data: 0x01E6B100
Asura_Collection_HashTable<unsigned int,Asura_String,Asura_Default_Hash<unsigned int> > Axon_Brain::s_xBehaviourNameTable(128u, NULL);




















// match: 0x01875E90
Axon_Brain::Axon_Brain(Axon_Brain_OwnerInterface &xOwnerInterface)
    : m_xOwnerInterface(xOwnerInterface), m_iBehaviourUpdateHandle(ASURA_INVALID_HANDLE), m_pxFirstBehaviour(NULL), m_uBrainFlags(0u), m_uInitialGS2NodeGuid(ASURA_GUID_UNREGISTERED), m_uInitialBTHashID(0u), m_xOwnerPhyObjTypeStack(uAXON_BRAIN_PHY_OBJ_TYPE_STACK_INIT_SIZE, NULL),
      m_uCurrentLookContext(0u), m_uCurrentVelocityContext(0u), m_uCurrentOrientationContext(0u), m_iPendingAnimTmplCmd(NO_TMPL_CMD_PENDING), m_xDebugTextPos(Asura_Maths::ZeroVector2), m_bDebugTextPosOnScreen(false), m_bBreakpointsDisabled(false), m_uNumHeadDebugTextEntries(0u), m_uMessageBufferCount(0u)
{
    m_bTeleportToInitialGS2Node = true;
    m_bShouldSaveBehaviours = true;

    Axon_System::RegisterBrain(this);
}
// match: 0x01876150
Axon_Brain::~Axon_Brain()
{
    ASURA_ASSERT(!m_bCallbacksRegistered, "Axon_Brain::~Axon_Brain - callbacks are still registered - this is highly likely to cause a crash");
    Axon_System::UnregisterBrain(this);
}
// match: 0x018762B0
void Axon_Brain::PostLoadInitialise()
{
    for (Axon_Behaviour *pxTopBehaviour = m_pxFirstBehaviour; pxTopBehaviour != NULL; pxTopBehaviour = pxTopBehaviour->GetStackChild()) {

        pxTopBehaviour->DoPostLoadInitialise();
    }


    if (m_xCurrentAnimTmplData.IsValid()) {

        RestartAnimTemplate();
    }
}
// match: 0x01876350
void Axon_Brain::Shutdown()
{
    ASURA_ASSERT(!m_bUpdatingBehaviours, "Axon_Brain::Shutdown - please do not shutdown whilst behaviours are mid-update");
    ASURA_ASSERT(!m_xMessageQueue.GetNumEntries(), "Axon_Brain::Shutdown - we should not have messages still stored at this point");

    if (IsActive()) {

        m_bActive = false;
        OnDeactivate();
    }

    UnregisterCallbacks();
    DestroyAllBehaviours();
}
// match: 0x018764D0
void Axon_Brain::DoHandleMessage(const Asura_Message *pxMessage)
{
    if (m_uMessageBufferCount > 0) {


        Asura_Message *pxNewMessage = Asura_Network::DuplicateMessage(pxMessage, false);
        m_xMessageQueue.AddToList(pxNewMessage, true);
        return;
    }

    HandleMessage(pxMessage);
}
// match: 0x01876580
void Axon_Brain::DoPerFrameUpdate(const float fTimeslice)
{
    if (m_bPaused || !m_bActive) { return; }


    ASURA_ASSERT(!m_bShouldCallEndUpdate, "Axon_Brain::DoPerFrameUpdate - DoOnEndUpdate not called when required");
    m_bShouldCallEndUpdate = true;


    UpdateHeadDebugText(fTimeslice);


    m_uCurrentLookContext = AXON_POSANDORI_CONTEXT_UNSET;
    m_uCurrentVelocityContext = AXON_POSANDORI_CONTEXT_UNSET;
    m_uCurrentOrientationContext = AXON_POSANDORI_CONTEXT_UNSET;

    bool bCanUpdateBehaviours;
    m_xOwnerInterface.CanUpdateBehaviours(bCanUpdateBehaviours);
    if (!bCanUpdateBehaviours) {

        return;
    }

    SetShouldBufferMessages(true);

    ActivateBehavioursIfNecessary();

    if (m_pxFirstBehaviour != NULL) {

        m_bUpdatingBehaviours = true;

        ASURA_ASSERT(( m_pxFirstBehaviour->GetSibling() == NULL ), "Axon_Brain::DoPerFrameUpdate - the top behaviour should not have siblings");
        m_pxFirstBehaviour->DoPerFrameUpdate(fTimeslice);
        if (m_pxFirstBehaviour->IsFinished()) {


            PopDeactivateAndDestroyTopBehaviour();

            ActivateBehavioursIfNecessary();
        }

        m_bUpdatingBehaviours = false;
    }

    SetShouldBufferMessages(false);
}
// match: 0x01876830
void Axon_Brain::DoOnEndUpdate()
{

    UpdateAnimTmplState();


    m_bShouldCallEndUpdate = false;
}
// match: 0x018768A0
void Axon_Brain::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    InitialiseAtPositionParams(xBlueprint);
    InitialiseTestParams(xBlueprint);
}

// match: 0x01876930
bool Axon_Brain::SetOwnerDebugTextStartPos()
{
    Asura_Vector_3 xDebugTextPos;
    GetPosition(xDebugTextPos, 0);
    m_bDebugTextPosOnScreen = Asura_Camera::ProjectWorldCoordsToScreenSpace(xDebugTextPos, true);
    m_bDebugTextPosOnScreen &= xDebugTextPos.z > 0.0f;
    m_xDebugTextPos.x = xDebugTextPos.x;
    m_xDebugTextPos.y = xDebugTextPos.y;
    return m_bDebugTextPosOnScreen;
}
// match: 0x01876A90
void Axon_Brain::RenderHeadDebugText()
{
    Asura_Vector_3 xBasePosition;
    GetPosition(xBasePosition, 0);

    Asura_Vector_3 xEyesPosition;
    GetPosition(xEyesPosition, uASURA_HASHID_MARKER_EYES);
    xEyesPosition.y -= 1.0f;

    if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xEyesPosition, true) && xEyesPosition.z > 0.0f) {

        unsigned int u = m_uNumHeadDebugTextEntries;
        while (u--) {

            if ((xBasePosition - *Asura_Camera::GetPosition()).MagnitudeSquared() <= m_axHeadDebugText[u].m_fRangeSq) {



                Asura_Font_System::Print(xEyesPosition.x, xEyesPosition.y, 1.0f, m_axHeadDebugText[u].m_uColour, ASURA_TEXTFORMAT_FORMATSTRING | ASURA_TEXTFORMAT_CENTREJUSTIFIED, "%s", m_axHeadDebugText[u].m_xText.GetString());
                xEyesPosition.y -= Asura_Font_System::GetFontHeight();
            }
        }
    }
}
// match: 0x01876CD0
void Axon_Brain::RenderFootDebugText()
{
    if (m_bDebugTextPosOnScreen) {


        Asura_Font_System::Print(m_xDebugTextPos.x, m_xDebugTextPos.y, 0.5f, 0xFFFFFFFF, ASURA_TEXTFORMAT_FORMATSTRING | ASURA_TEXTFORMAT_LEFTJUSTIFIED, "Guid: %u", GetOwnerGuid());
        m_xDebugTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

        if (m_pxFirstBehaviour != NULL) {


            const unsigned int uNumActiveBehaviours = Axon_Behaviour::DoGetNumActiveBehaviours(*m_pxFirstBehaviour);


            if (uNumActiveBehaviours > 15) {


                Asura_Font_System::Print(m_xDebugTextPos.x, m_xDebugTextPos.y, 0.5f, 0xFFFFFFFF, ASURA_TEXTFORMAT_LEFTJUSTIFIED, "...");
                m_xDebugTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;



            }
            unsigned int uCurrentBehaviourIndex = uNumActiveBehaviours;
            float fTextOffsetX = 0.0f;
            float fMinTextXOffset = LargeFloat;





            Axon_Behaviour::DoGetMinTextXOffset(*m_pxFirstBehaviour, fTextOffsetX, fMinTextXOffset, uCurrentBehaviourIndex, 15);

            m_xDebugTextPos.x -= fMinTextXOffset;


            uCurrentBehaviourIndex = uNumActiveBehaviours;



            m_pxFirstBehaviour->DoRenderDebugInfo(m_xDebugTextPos, uCurrentBehaviourIndex, 15);


            m_xDebugTextPos.x += fMinTextXOffset;
        }
    }
}
// match: 0x01876F80
void Axon_Brain::DoRenderDebugInfo()
{
    Asura_Font_System::SetFontToDefault();

    if (Axon_System::GetOutputLevel() < 1) {


        RenderHeadDebugText();
    }


    SetOwnerDebugTextStartPos();

    if (Axon_System::GetOutputLevel() < 1) {


        RenderFootDebugText();
    }
}
// match: 0x01877050
void Axon_Brain::IncrementDebugTextPos()
{
    m_xDebugTextPos.y += Asura_Font_System::GetFontHeight();
}
// match: 0x018770C0
void Axon_Brain::AddHeadDebugText(const Asura_String &xText, const float fLifetime, const float fRange, unsigned int uColour, unsigned int uID)
{

    for (unsigned int u = 0; u < m_uNumHeadDebugTextEntries; u++) {


        if (m_axHeadDebugText[u].m_xText == xText || (uID != 0 && uID == m_axHeadDebugText[u].m_uID)) {

            m_axHeadDebugText[u].m_xText = xText;
            m_axHeadDebugText[u].m_fLifetime = Asura_Maths::Max(m_axHeadDebugText[u].m_fLifetime, fLifetime);
            m_axHeadDebugText[u].m_fRangeSq = Asura_Maths::Max(m_axHeadDebugText[u].m_fRangeSq, fRange * fRange);
            m_axHeadDebugText[u].m_uColour = uColour;
            return;
        }
    }


    if (m_uNumHeadDebugTextEntries < uMAX_HEAD_DEBUG_TEXT_ENTRIES) {

        m_axHeadDebugText[m_uNumHeadDebugTextEntries].m_fLifetime = fLifetime;
        m_axHeadDebugText[m_uNumHeadDebugTextEntries].m_fRangeSq = fRange * fRange;
        m_axHeadDebugText[m_uNumHeadDebugTextEntries].m_xText = xText;
        m_axHeadDebugText[m_uNumHeadDebugTextEntries].m_uColour = uColour;
        m_axHeadDebugText[m_uNumHeadDebugTextEntries].m_uID = uID;
        m_uNumHeadDebugTextEntries++;
    }
}
// match: 0x018773B0
void Axon_Brain::PrintAllocationData()
{
    ASURA_OUTPUT_TO_DEBUGGER("Axon Allocations:\n");

    Asura_CommandConsole::Printf("Axon Allocations:");

    if (s_pxSmallBehaviourMempool) {


        ASURA_OUTPUT_TO_DEBUGGER("Small behaviours: %u (=%u bytes)\n", s_uSmallAllocationCount, s_pxSmallBehaviourMempool->GetSizeOfElement() * s_uSmallAllocationCount);


        Asura_CommandConsole::Printf("Small behaviours: %u (=%u bytes)", s_uSmallAllocationCount, s_pxSmallBehaviourMempool->GetSizeOfElement() * s_uSmallAllocationCount);

        OutputBehaviourMempoolContents(*s_pxSmallBehaviourMempool);
    }
    if (s_pxMediumBehaviourMempool) {


        ASURA_OUTPUT_TO_DEBUGGER("Medium behaviours: %u (=%u bytes)\n", s_uMediumAllocationCount, s_pxMediumBehaviourMempool->GetSizeOfElement() * s_uMediumAllocationCount);


        Asura_CommandConsole::Printf("Medium behaviours: %u (=%u bytes)", s_uMediumAllocationCount, s_pxMediumBehaviourMempool->GetSizeOfElement() * s_uMediumAllocationCount);

        OutputBehaviourMempoolContents(*s_pxMediumBehaviourMempool);
    }
    if (s_pxLargeBehaviourMempool) {


        ASURA_OUTPUT_TO_DEBUGGER("Large behaviours: %u (=%u bytes)\n", s_uLargeAllocationCount, s_pxLargeBehaviourMempool->GetSizeOfElement() * s_uLargeAllocationCount);


        Asura_CommandConsole::Printf("Large behaviours: %u (=%u bytes)", s_uLargeAllocationCount, s_pxLargeBehaviourMempool->GetSizeOfElement() * s_uLargeAllocationCount);

        OutputBehaviourMempoolContents(*s_pxLargeBehaviourMempool);
    }
}
// match: 0x01877590
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_Brain::PrintBehaviourSizes() {
    Asura_Collection_LinkedList<BehaviourData> xBehavioursBySize;

    if (Axon_System::GetBrains().GetSize()) {


        ASURA_OUTPUT_TO_DEBUGGER("Axon Behaviour Sizes (core and any currently existing brains) (type, name, size):\n");

        Asura_CommandConsole::Printf("Axon Behaviour Sizes (core and any currently existing brains) (type, name, size):");


        Asura_Collection_HashTable<unsigned int,BehaviourData,Asura_Default_Hash<unsigned int> > xBehaviourDataTable(256, NULL);
        for (unsigned int uBehaviourType = 0; uBehaviourType < 100000; uBehaviourType++) {

            BehaviourData xBD;
            xBD.m_uType = uBehaviourType;

            for (Axon_System::BrainCollection::ConstIterator xIter = Axon_System::GetBrains().GetBegin();
                 xIter.IsIterating();
                 xIter.Next()) {

                const Axon_Brain *pxBrain = xIter.GetData();

                xBD.m_uSize = pxBrain->GetBehaviourSize(xBD.m_uType);
                if (xBD.m_uSize > 0) {

                    xBD.m_xName = pxBrain->GetBehaviourName(xBD.m_uType);

                    BehaviourData *pxExistingBD = xBehaviourDataTable.Find(xBD.m_uType);
                    if (pxExistingBD) {


                        if (xBD.m_uSize > pxExistingBD->m_uSize) {

                            pxExistingBD->m_uSize = xBD.m_uSize;

                            pxExistingBD->m_xName = xBD.m_xName;
                        }

                    } else {


                        xBehaviourDataTable.Insert(xBD.m_uType, xBD);
                    }

                    break;
                }
            }
        }


        for (Asura_Collection_HashTable<unsigned int,BehaviourData,Asura_Default_Hash<unsigned int> >::ConstIterator xIter = xBehaviourDataTable.GetBegin();
             xIter.IsIterating();
             xIter.Next()) {

            const BehaviourData &xBD = xIter.GetData();






            Asura_Collection_LinkedList<BehaviourData>::Iterator xInsertIter = Asura_CollectionHelper_Algorithms::LowerBound(xBehavioursBySize.GetBegin(), xBehavioursBySize.GetEnd(), xBD, CmpBDSizeLargeToSmall());
            xBehavioursBySize.Insert(xInsertIter, xBD);
        }
    }
    else {

        ASURA_OUTPUT_TO_DEBUGGER("Axon Behaviour Sizes (core only) (type, name, size):\n");

        Asura_CommandConsole::Printf("Axon Behaviour Sizes (core only) (type, name, size):");



        for (Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> >::ConstIterator xIter = s_xBehaviourSizeTable.GetBegin();
             xIter.IsIterating();
             xIter.Next()) {

            BehaviourData xBD;
            xBD.m_uType = xIter.GetKey();
            xBD.m_uSize = xIter.GetData();
            const Asura_String *pxName = s_xBehaviourNameTable.Find(xIter.GetKey());
            xBD.m_xName = pxName ? *pxName : "*unknown*";






            Asura_Collection_LinkedList<BehaviourData>::Iterator xInsertIter = Asura_CollectionHelper_Algorithms::LowerBound(xBehavioursBySize.GetBegin(), xBehavioursBySize.GetEnd(), xBD, CmpBDSizeLargeToSmall());
            xBehavioursBySize.Insert(xInsertIter, xBD);
        }
    }

    for (Asura_Collection_LinkedList<BehaviourData>::ConstIterator xIter = xBehavioursBySize.GetBegin();
         xIter.IsIterating();
         xIter.Next()) {


        ASURA_OUTPUT_TO_DEBUGGER("%u, %s, %u\n", xIter.GetData().m_uType, xIter.GetData().m_xName.GetString(), xIter.GetData().m_uSize);


        Asura_CommandConsole::Printf("%u, %s, %u", xIter.GetData().m_uType, xIter.GetData().m_xName.GetString(), xIter.GetData().m_uSize);

    }
}

// match: 0x01877DC0
void Axon_Brain::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    DestroyAllBehaviours();


    unsigned int uVersion;  xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Brain::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    if (uVersion == uCURRENT_CHUNK_VERSION) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBrainFlagsWrapper(m_uBrainFlags);
        xStream >> xBrainFlagsWrapper;


        m_ucGS2ActorCount = 0;

        xStream >> m_uInitialGS2NodeGuid;
        xStream >> m_uInitialBTHashID;


        unsigned int uNumPhyObjTypes;  xStream >> uNumPhyObjTypes;
        EnsurePhyObjTypeStackHasCapacity(uNumPhyObjTypes, false);
        for (unsigned int u = 0; u < uNumPhyObjTypes; u++) {


            int iPhyObjType;  xStream >> iPhyObjType;
            m_xOwnerPhyObjTypeStack.PushBack(iPhyObjType);
        }


        int iNumTopBehaviours;  xStream >> iNumTopBehaviours;
        for (int iStackIndex = 0; iStackIndex < iNumTopBehaviours; iStackIndex++) {

            bool bOk = true;
            Axon_Behaviour *pxTopBehaviour = Axon_Behaviour::ReadTreeFromChunkStream(this, xStream, bOk);
            if (bOk) {

                AddToBottomOfStack(pxTopBehaviour);

            } else if (pxTopBehaviour != NULL) {

                DestroyBehaviour(pxTopBehaviour);
            }
        }

        xStream >> m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID;
        if (m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID != -1) {


            float fAnimTmplDuration;  xStream >> fAnimTmplDuration;
            m_xCurrentAnimTmplData.m_fStartTimer = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - fAnimTmplDuration;
            xStream >> m_xCurrentAnimTmplData.m_xPosition;
            xStream >> m_xCurrentAnimTmplData.m_xOrientQ;

            Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xAnimTmplFlagsWrapper(m_xCurrentAnimTmplData.m_uFlags);
            xStream >> xAnimTmplFlagsWrapper;




            m_xCurrentAnimTmplData.m_bOwnerIsExtControl = false;
        }
    }
    else if (uVersion == 15) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBrainFlagsWrapper(m_uBrainFlags);
        xStream >> xBrainFlagsWrapper;



        m_bShouldSaveBehaviours = true;
        m_ucGS2ActorCount = 0;

        xStream >> m_uInitialGS2NodeGuid;
        xStream >> m_uInitialBTHashID;


        unsigned int uNumPhyObjTypes;  xStream >> uNumPhyObjTypes;
        EnsurePhyObjTypeStackHasCapacity(uNumPhyObjTypes, false);
        for (unsigned int u = 0; u < uNumPhyObjTypes; u++) {


            int iPhyObjType;  xStream >> iPhyObjType;
            m_xOwnerPhyObjTypeStack.PushBack(iPhyObjType);
        }


        int iNumTopBehaviours;  xStream >> iNumTopBehaviours;
        for (int iStackIndex = 0; iStackIndex < iNumTopBehaviours; iStackIndex++) {

            bool bOk = true;
            Axon_Behaviour *pxTopBehaviour = Axon_Behaviour::ReadTreeFromChunkStream(this, xStream, bOk);
            if (bOk) {

                AddToBottomOfStack(pxTopBehaviour);

            } else if (pxTopBehaviour != NULL) {

                DestroyBehaviour(pxTopBehaviour);
            }
        }

        xStream >> m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID;
        if (m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID != -1) {


            float fAnimTmplDuration;  xStream >> fAnimTmplDuration;
            m_xCurrentAnimTmplData.m_fStartTimer = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - fAnimTmplDuration;
            xStream >> m_xCurrentAnimTmplData.m_xPosition;
            xStream >> m_xCurrentAnimTmplData.m_xOrientQ;

            Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xAnimTmplFlagsWrapper(m_xCurrentAnimTmplData.m_uFlags);
            xStream >> xAnimTmplFlagsWrapper;




            m_xCurrentAnimTmplData.m_bOwnerIsExtControl = false;
        }
    }
    else if (uVersion == 14) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBrainFlagsWrapper(m_uBrainFlags);
        xStream >> xBrainFlagsWrapper;
        m_bTeleportToInitialGS2Node = true;


        m_bShouldSaveBehaviours = true;
        m_ucGS2ActorCount = 0;

        xStream >> m_uInitialGS2NodeGuid;
        xStream >> m_uInitialBTHashID;


        unsigned int uNumPhyObjTypes;  xStream >> uNumPhyObjTypes;
        EnsurePhyObjTypeStackHasCapacity(uNumPhyObjTypes, false);
        for (unsigned int u = 0; u < uNumPhyObjTypes; u++) {


            int iPhyObjType;  xStream >> iPhyObjType;
            m_xOwnerPhyObjTypeStack.PushBack(iPhyObjType);
        }


        int iNumTopBehaviours;  xStream >> iNumTopBehaviours;
        for (int iStackIndex = 0; iStackIndex < iNumTopBehaviours; iStackIndex++) {

            bool bOk = true;
            Axon_Behaviour *pxTopBehaviour = Axon_Behaviour::ReadTreeFromChunkStream(this, xStream, bOk);
            if (bOk) {

                AddToBottomOfStack(pxTopBehaviour);

            } else if (pxTopBehaviour != NULL) {

                DestroyBehaviour(pxTopBehaviour);
            }
        }

        xStream >> m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID;
        if (m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID != -1) {


            float fAnimTmplDuration;  xStream >> fAnimTmplDuration;
            m_xCurrentAnimTmplData.m_fStartTimer = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - fAnimTmplDuration;
            xStream >> m_xCurrentAnimTmplData.m_xPosition;
            xStream >> m_xCurrentAnimTmplData.m_xOrientQ;

            Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xAnimTmplFlagsWrapper(m_xCurrentAnimTmplData.m_uFlags);
            xStream >> xAnimTmplFlagsWrapper;




            m_xCurrentAnimTmplData.m_bOwnerIsExtControl = false;
        }
    }
    else if (uVersion == 13) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfieldWrapper(m_uBrainFlags);
        xStream >> xBitfieldWrapper;
        m_bTeleportToInitialGS2Node = true;


        m_bShouldSaveBehaviours = true;
        m_ucGS2ActorCount = 0;

        xStream >> m_uInitialGS2NodeGuid;
        xStream >> m_uInitialBTHashID;


        unsigned int uNumPhyObjTypes;  xStream >> uNumPhyObjTypes;
        EnsurePhyObjTypeStackHasCapacity(uNumPhyObjTypes, false);
        for (unsigned int u = 0; u < uNumPhyObjTypes; u++) {


            int iPhyObjType;  xStream >> iPhyObjType;
            m_xOwnerPhyObjTypeStack.PushBack(iPhyObjType);
        }


        int iNumTopBehaviours;  xStream >> iNumTopBehaviours;
        for (int iStackIndex = 0; iStackIndex < iNumTopBehaviours; iStackIndex++) {

            bool bOk = true;
            Axon_Behaviour *pxTopBehaviour = Axon_Behaviour::ReadTreeFromChunkStream(this, xStream, bOk);
            if (bOk) {

                AddToBottomOfStack(pxTopBehaviour);

            } else if (pxTopBehaviour != NULL) {

                DestroyBehaviour(pxTopBehaviour);
            }
        }

        xStream >> m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID;

        float fAnimTmplDuration;  xStream >> fAnimTmplDuration;
        m_xCurrentAnimTmplData.m_fStartTimer = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - fAnimTmplDuration;

    } else if (uVersion == 12) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfieldWrapper(m_uBrainFlags);
        xStream >> xBitfieldWrapper;
        m_bTeleportToInitialGS2Node = true;


        m_bShouldSaveBehaviours = true;
        m_ucGS2ActorCount = 0;

        xStream >> m_uInitialGS2NodeGuid;
        xStream >> m_uInitialBTHashID;


        unsigned int uNumPhyObjTypes;  xStream >> uNumPhyObjTypes;
        EnsurePhyObjTypeStackHasCapacity(uNumPhyObjTypes, false);
        for (unsigned int u = 0; u < uNumPhyObjTypes; u++) {


            int iPhyObjType;  xStream >> iPhyObjType;
            m_xOwnerPhyObjTypeStack.PushBack(iPhyObjType);
        }


        int iNumTopBehaviours;  xStream >> iNumTopBehaviours;
        for (int iStackIndex = 0; iStackIndex < iNumTopBehaviours; iStackIndex++) {

            bool bOk = true;
            Axon_Behaviour *pxTopBehaviour = Axon_Behaviour::ReadTreeFromChunkStream(this, xStream, bOk);
            if (bOk) {

                AddToBottomOfStack(pxTopBehaviour);

            } else if (pxTopBehaviour != NULL) {

                DestroyBehaviour(pxTopBehaviour);
            }
        }

        xStream >> m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID;

        float fAnimTmplDuration;  xStream >> fAnimTmplDuration;
        m_xCurrentAnimTmplData.m_fStartTimer = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - fAnimTmplDuration;
        xStream >> m_iPendingAnimTmplCmd;
        xStream >> m_xPendingAnimTmplData.m_uAnimTemplateSequenceID;




























































































































































    }
    else {

        ASURA_ASSERTF(false, "Axon_Brain::ReadFromChunkStream - old chunk version (%u), may only be handled in tools", uVersion);
    }

    if (m_bCallbacksRegistered) {

        RegisterCallbacks();
    }
}
// match: 0x01878FF0
void Axon_Brain::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBrainFlagsWrapper(m_uBrainFlags);
    xBrainFlagsWrapper.Add(m_bUpdatingBehaviours, 1);
    xBrainFlagsWrapper.Add(m_bPaused, 1);
    xBrainFlagsWrapper.Add(m_bActive, 1);
    xBrainFlagsWrapper.Add(m_bCallbacksRegistered, 1);
    xBrainFlagsWrapper.Add(m_bTeleportToInitialGS2Node, 1);
    xBrainFlagsWrapper.Add(m_bShouldCallEndUpdate, 1);
    xBrainFlagsWrapper.Add(m_bShouldSaveBehaviours, 1);
    xBrainFlagsWrapper.Add(m_bPadding1, 1);
    xBrainFlagsWrapper.Add(m_ucGS2ActorCount, 8);
    xStream << xBrainFlagsWrapper;

    xStream << m_uInitialGS2NodeGuid;
    xStream << m_uInitialBTHashID;

    xStream << m_xOwnerPhyObjTypeStack.GetSize();
    for (Asura_Collection_Vector<int>::ConstIterator xIter = m_xOwnerPhyObjTypeStack.BeginIteration(); xIter.IsIterating(); xIter.Next()) {

        xStream << xIter.GetData();
    }


    int iNumTopBehaviours = 0;
    if (m_bShouldSaveBehaviours) {

        for (Axon_Behaviour *pxTopBehaviour = m_pxFirstBehaviour; pxTopBehaviour != NULL; pxTopBehaviour = pxTopBehaviour->GetStackChild()) {

            iNumTopBehaviours++;
        }
    }
    xStream << iNumTopBehaviours;

    if (m_bShouldSaveBehaviours) {


        for (Axon_Behaviour *pxTopBehaviour = m_pxFirstBehaviour; pxTopBehaviour != NULL; pxTopBehaviour = pxTopBehaviour->GetStackChild()) {

            Axon_Behaviour::WriteTreeToChunkStream(pxTopBehaviour, xStream);
        }
    }

    xStream << m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID;
    if (m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID != -1) {

        const float fAnimTmplDuration = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - m_xCurrentAnimTmplData.m_fStartTimer;
        xStream << fAnimTmplDuration;
        xStream << m_xCurrentAnimTmplData.m_xPosition;
        xStream << m_xCurrentAnimTmplData.m_xOrientQ;

        Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xAnimTmplFlagsWrapper(m_xCurrentAnimTmplData.m_uFlags);
        xAnimTmplFlagsWrapper.Add(m_xCurrentAnimTmplData.m_bIsStartNotDestPosOri, 1);
        xAnimTmplFlagsWrapper.Add(m_xCurrentAnimTmplData.m_bNeedsMvmntTranslation, 1);
        xAnimTmplFlagsWrapper.Add(m_xCurrentAnimTmplData.m_bOwnerIsExtControl, 1);
        xStream << xAnimTmplFlagsWrapper;
    }
}
// match: 0x01879400
void Axon_Brain::CreateInitialBehaviours()
{



    CreateAndPushBehaviourTree(GetInitialBTHashID(), false);

    const unsigned int uInitialGS2NodeGuid = GetInitialGS2NodeGuid();
    if (uInitialGS2NodeGuid != ASURA_GUID_UNREGISTERED) {



        Axon_Behaviour_GS2Actor *pxGS2Behaviour = static_cast<Axon_Behaviour_GS2Actor *>(CreateAndPushBehaviour(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, false));
        if (pxGS2Behaviour) {

            pxGS2Behaviour->SetInitialNodeGuid(uInitialGS2NodeGuid);
            pxGS2Behaviour->SetTeleportToInitialNode(m_bTeleportToInitialGS2Node);
            SetInitialGS2NodeGuid(ASURA_GUID_UNREGISTERED);
        }
    }
}
// match: 0x018795C0
Axon_Behaviour *Axon_Brain::CreateBehaviour(const unsigned int uBehaviourType)
{

    const unsigned int uBehaviourSize = GetBehaviourSize(uBehaviourType);
    if (uBehaviourSize == 0) {

        ASURA_ASSERTF(false, "Axon_Brain::CreateBehaviour - unable to find size of behaviour %u", uBehaviourType);
        return NULL;
    }


    void *pMemory = NULL;
    if (uBehaviourSize <= 88) {

        pMemory = s_pxSmallBehaviourMempool->Allocate();

        s_uSmallAllocationCount++;
    }

    else if (uBehaviourSize <= 128) {

        pMemory = s_pxMediumBehaviourMempool->Allocate();

        s_uMediumAllocationCount++;

    }
    else if (uBehaviourSize <= 1024) {

        pMemory = s_pxLargeBehaviourMempool->Allocate();

        s_uLargeAllocationCount++;
    }

    if (pMemory == NULL) {

        ASURA_ASSERT(false, "Axon_Brain::CreateBehaviour - failed to allocate memory");
        return NULL;
    }


    Axon_Behaviour *pxBehaviour = CreateBehaviourHere(uBehaviourType, pMemory);
    if (pxBehaviour) {

        return pxBehaviour;
    }
    else {

        ASURA_ASSERT(false, "Axon_Brain::CreateBehaviour - failed to create behaviour");


        if (uBehaviourSize <= 88) {

            s_pxSmallBehaviourMempool->Deallocate(pMemory);

            s_uSmallAllocationCount--;


        } else if (uBehaviourSize <= 128) {

            s_pxMediumBehaviourMempool->Deallocate(pMemory);

            s_uMediumAllocationCount--;

        }
        else {

            s_pxLargeBehaviourMempool->Deallocate(pMemory);

            s_uLargeAllocationCount--;
        }


        return NULL;
    }
}
// match: 0x018798F0
void Axon_Brain::DestroyBehaviour(Axon_Behaviour *&pxBehaviour)
{
    if (pxBehaviour == NULL) {

        return;
    }

    const unsigned int uBehaviourSize = GetBehaviourSize(pxBehaviour->GetType());

    pxBehaviour->~Axon_Behaviour();

    if (uBehaviourSize <= 88) {

        s_pxSmallBehaviourMempool->Deallocate(pxBehaviour);

        s_uSmallAllocationCount--;


    } else if (uBehaviourSize <= 128) {

        s_pxMediumBehaviourMempool->Deallocate(pxBehaviour);

        s_uMediumAllocationCount--;

    }
    else {

        s_pxLargeBehaviourMempool->Deallocate(pxBehaviour);

        s_uLargeAllocationCount--;
    }

    pxBehaviour = NULL;
}
// match: 0x01879A30
Axon_Behaviour *Axon_Brain::CreateAndInitialiseBehaviourTree(const Axon_BehaviourParams *pxParams, const unsigned int uBTHashID, bool &bOk)
{



    if (pxParams == NULL || !pxParams->IsEnabled() || !bOk) {

        return NULL;
    }













    Axon_Behaviour *pxBehaviour = CreateBehaviour(pxParams->GetBehaviourType());
    if (pxBehaviour == NULL) {

        bOk = false;
        return NULL;
    }


    const Axon_BehaviourParams *pxChildParams = pxParams->GetChild();
    while (pxChildParams != NULL) {

        Axon_Behaviour *pxChildBehaviour = CreateAndInitialiseBehaviourTree(pxChildParams, uBTHashID, bOk);
        if (pxChildBehaviour) {

            pxBehaviour->LinkChild(pxChildBehaviour);
        }
        if (!bOk) {

            return pxBehaviour;
        }

        pxChildParams = pxChildParams->GetSibling();
    }


    pxBehaviour->SetBTHashID(uBTHashID);
    pxBehaviour->HandleParams(pxParams);

    return pxBehaviour;
}
// match: 0x01879B90
Asura_Blackboard *Axon_Brain::GetBlackboardDown(const unsigned int uBlackboardTemplateHashID) const
{

    Asura_Blackboard *pxBlackboard = GetBlackboard(uBlackboardTemplateHashID);
    if (pxBlackboard) {

        return pxBlackboard;
    }

    Axon_Behaviour *pxBehaviour = m_pxFirstBehaviour;
    while (pxBehaviour != NULL) {

        pxBlackboard = pxBehaviour->DoGetBlackboardDown(uBlackboardTemplateHashID);
        if (pxBlackboard) {

            return pxBlackboard;
        }
        pxBehaviour = pxBehaviour->GetStackChild();
    }

    return NULL;
}
// match: 0x01879C50
bool Axon_Brain::GetBlueprintParam(const Asura_Blueprint_Param_Reference &xBlueprintParamRef, Asura_Parameter &xBPParam) const
{
    Asura_Blueprint_Reference xOwnerBPRef;
    m_xOwnerInterface.GetBlueprintRef(xOwnerBPRef);

    Asura_Value xBPValue;
    bool bGotValue = false;

    if (xBlueprintParamRef.m_uBPTypeHashID == xOwnerBPRef.m_uBPTypeHashID) {




        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xOwnerBPRef.m_uBPTypeHashID, xOwnerBPRef.m_uBPHashID);
        if (pxBlueprint) {

            const Asura_Parameter *pxBPParam = pxBlueprint->GetParameterByHashID(xBlueprintParamRef.m_uBPParamHashID, true);
            if (pxBPParam) {

                xBPParam = *pxBPParam;
                bGotValue = true;
            }
        }
    }



    if (!bGotValue) {




        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xBlueprintParamRef.m_uBPTypeHashID, xBlueprintParamRef.m_uBPHashID);
        if (pxBlueprint) {

            const Asura_Parameter *pxBPParam = pxBlueprint->GetParameterByHashID(xBlueprintParamRef.m_uBPParamHashID, true);
            if (pxBPParam) {

                xBPParam = *pxBPParam;
                bGotValue = true;
            }
        }
    }

    return bGotValue;
}
// match: 0x01879E20
bool Axon_Brain::GetBlueprintParamValue(const Asura_Blueprint_Param_Reference &xBlueprintParamRef, Asura_Any_Type &xAnyType) const
{
    Asura_Blueprint_Reference xOwnerBPRef;
    m_xOwnerInterface.GetBlueprintRef(xOwnerBPRef);

    Asura_Value xBPValue;
    bool bGotValue = false;

    if (xBlueprintParamRef.m_uBPTypeHashID == xOwnerBPRef.m_uBPTypeHashID) {



        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xOwnerBPRef.m_uBPTypeHashID, xOwnerBPRef.m_uBPHashID);
        bGotValue = pxBlueprint ? pxBlueprint->GetParameterValueByHashID(xBlueprintParamRef.m_uBPParamHashID, xBPValue) : false;
    }



    if (!bGotValue) {



        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xBlueprintParamRef.m_uBPTypeHashID, xBlueprintParamRef.m_uBPHashID);
        bGotValue = pxBlueprint ? pxBlueprint->GetParameterValueByHashID(xBlueprintParamRef.m_uBPParamHashID, xBPValue) : false;
    }

    return bGotValue && xBPValue.ConvertToAnyType(xAnyType);
}
// match: 0x0187A030
void Axon_Brain::GetPosition(Asura_Vector_3 &xPosition, const unsigned int uMarkerHashID) const
{
    m_xOwnerInterface.GetPosition(xPosition, uMarkerHashID);
}
// match: 0x0187A0B0
bool Axon_Brain::SetPosition(const Asura_Vector_3 &xPosition, bool bShouldIgnoreCollisions)
{
    return m_xOwnerInterface.SetPosition(xPosition, bShouldIgnoreCollisions);
}
// match: 0x0187A130
void Axon_Brain::GetVelocity(Asura_Vector_3 &xLinVelocity) const
{
    m_xOwnerInterface.GetVelocity(xLinVelocity);
}
// match: 0x0187A1A0
void Axon_Brain::SetVelocity(const Asura_Vector_3 &xLinVelocity, const Axon_Brain::SetParams &xSetParams)
{
    if (xSetParams.m_bForce || IsPosAndOriContextHigherPriority(m_uCurrentOrientationContext, xSetParams.m_uContext)) {

        m_uCurrentVelocityContext = xSetParams.m_uContext;
        m_xOwnerInterface.SetVelocity(xLinVelocity, Asura_Maths::ZeroVector3);
    }
}
// match: 0x0187A270
void Axon_Brain::GetOrientation(Asura_Matrix_3x3 &xOrientation) const
{
    m_xOwnerInterface.GetOrientation(xOrientation);
}
// match: 0x0187A2E0
void Axon_Brain::SetOrientation(const Asura_Matrix_3x3 &xOrientation, const Axon_Brain::SetParams &xSetParams)
{
    if (xSetParams.m_bForce || IsPosAndOriContextHigherPriority(m_uCurrentOrientationContext, xSetParams.m_uContext)) {

        m_uCurrentOrientationContext = xSetParams.m_uContext;
        m_xOwnerInterface.SetOrientation(xOrientation);
    }
}
// match: 0x0187A3B0
void Axon_Brain::SetOrientation(const Asura_Vector_3 &xForwardDirection, const Axon_Brain::SetParams &xSetParams)
{
    if (xSetParams.m_bForce || IsPosAndOriContextHigherPriority(m_uCurrentOrientationContext, xSetParams.m_uContext)) {

        m_uCurrentOrientationContext = xSetParams.m_uContext;

        Asura_Matrix_3x3 xOrientM;
        m_xOwnerInterface.GetOrientation(xOrientM);
        Asura_Vector_3 xNormal = -xOrientM.GetColumn1();
        Asura_Maths::OrientationFromNormal(xOrientM, xNormal, xForwardDirection);
        m_xOwnerInterface.SetOrientation(xOrientM);
    }
}
// match: 0x0187A540
bool Axon_Brain::IsPosAndOriContextHigherPriority(unsigned int uCurrentContext, unsigned int uRequestedContext)
{
    switch (uCurrentContext) {

        case AXON_POSANDORI_CONTEXT_TURN_TO:
        case AXON_POSANDORI_CONTEXT_LOOK_AT:


            return uRequestedContext == AXON_POSANDORI_CONTEXT_TURN_TO || uRequestedContext == AXON_POSANDORI_CONTEXT_LOOK_AT;



        case AXON_POSANDORI_CONTEXT_GS2:



            return uRequestedContext == AXON_POSANDORI_CONTEXT_TURN_TO || uRequestedContext == AXON_POSANDORI_CONTEXT_LOOK_AT || uRequestedContext == AXON_POSANDORI_CONTEXT_GS2;



        case AXON_POSANDORI_CONTEXT_USE_COVERPOINT:
        case AXON_POSANDORI_CONTEXT_FOLLOW_ACTOR:


            return uRequestedContext != AXON_POSANDORI_CONTEXT_UNSET && uRequestedContext != AXON_POSANDORI_CONTEXT_MOVEMENT;

        case AXON_POSANDORI_CONTEXT_MOVEMENT:


            return uRequestedContext != AXON_POSANDORI_CONTEXT_UNSET;


        default:


            return true;
    }

}
// match: 0x0187A690
void Axon_Brain::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients)
{
    m_xOwnerInterface.TeleportTo(xPosition, xOrientation, bInformClients);
}
// match: 0x0187A710
void Axon_Brain::PushOwnerPhysicsObjectType(const int iType)
{

    int iPhyObjType;  m_xOwnerInterface.GetPhysicsObjectType(iPhyObjType);

    EnsurePhyObjTypeStackHasCapacity(m_xOwnerPhyObjTypeStack.GetSize() + 1, true);
    m_xOwnerPhyObjTypeStack.PushBack(iPhyObjType);


    SetOwnerPhysicsObjectType(iType);
}
// match: 0x0187A820
void Axon_Brain::PopOwnerPhysicsObjectType()
{
    const int *piBack = m_xOwnerPhyObjTypeStack.GetBack();
    if (piBack) {

        SetOwnerPhysicsObjectType(*piBack);
        m_xOwnerPhyObjTypeStack.PopBack();
    }
}
// match: 0x0187A8C0
void Axon_Brain::EnableOwnerPhysicsCollisions(const bool bEnable)
{
    m_xOwnerInterface.EnablePhysicsCollisions(bEnable);
}
// match: 0x0187A930
bool Axon_Brain::ShouldReactToEnvironmentCollisions() const
{
    return m_xOwnerInterface.ShouldReactToEnvironmentCollisions();
}
// match: 0x0187A9A0
void Axon_Brain::SetShouldReactToEnvironmentCollisions(bool bIgnore)
{
    m_xOwnerInterface.SetShouldReactToEnvironmentCollisions(bIgnore);
}
// match: 0x0187AA10
bool Axon_Brain::ShouldReactToObjectCollisions() const
{
    return m_xOwnerInterface.ShouldReactToObjectCollisions();
}
// match: 0x0187AA80
void Axon_Brain::SetShouldReactToObjectCollisions(bool bIgnore)
{
    m_xOwnerInterface.SetShouldReactToObjectCollisions(bIgnore);
}
// match: 0x0187AAF0
bool Axon_Brain::GetAnimVelocity(Asura_Vector_3 &xLinVelocity) const
{
    return m_xOwnerInterface.GetAnimLinearVelocity(xLinVelocity);
}
// match: 0x0187AB60
bool Axon_Brain::GetAnimAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const
{
    return m_xOwnerInterface.GetAnimAngularVelocity(xAxis, fAngle);
}
// match: 0x0187ABE0
bool Axon_Brain::GetAnimMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const
{
    return m_xOwnerInterface.GetAnimMovementOffset(xPosition, xOrientQ);
}
// match: 0x0187AC60
bool Axon_Brain::GetBoundingBox(Asura_Bounding_Box &xBB) const
{
    return m_xOwnerInterface.GetBoundingBox(xBB);
}
// match: 0x0187ACD0
bool Axon_Brain::GetPhysicsObjectData(Axon_PhysicsObjectData &xData) const
{
    return m_xOwnerInterface.GetPhysicsObjectData(xData);
}

// match: 0x0187AD40
float Axon_Brain::GetLookAheadDistance() const
{
    Asura_Vector_3 xAnimVelocity;
    if (GetAnimVelocity(xAnimVelocity)) {

        static float s_fMinLookAheadDistance = 2.0f;
        static float s_fMaxLookAheadDistance = 4.0f;
        static float s_fMaxCharSpeed = 10.0f;

        const float fSpeed = xAnimVelocity.Magnitude();
        const float fLookAheadDistance = (fSpeed / s_fMaxCharSpeed) * s_fMaxLookAheadDistance;
        return Asura_Maths::ClampToRange(fLookAheadDistance, s_fMinLookAheadDistance, s_fMaxLookAheadDistance);
    }
    else {

        return 2.0f;
    }
}
// match: 0x0187AF90
float Axon_Brain::GetAnimTemplateDuration(const unsigned int uTemplateUniqueID) const
{
    const Axon_Gamescene_AnimTemplate *pxTemplate = Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(uTemplateUniqueID);
    if (pxTemplate) {

        Asura_MetaTag_Query xOwnerMetaTagContext;
        m_xOwnerInterface.FetchCurrentMetaTagContext(xOwnerMetaTagContext);
        return pxTemplate->GetDuration(xOwnerMetaTagContext);
    }
    else {

        return 0.0f;
    }
}



// match: 0x0187B090
void Axon_Brain::PlayAnimTemplate(const unsigned int uTemplateUniqueID, const bool bNeedsMovementTranslation, const Asura_Vector_3 &xEndPos, const Asura_Matrix_3x3 &xEndOrientM)
{


    if (m_bUpdatingBehaviours) {

        m_iPendingAnimTmplCmd = PLAY_ANIM_TMPL;
        m_xPendingAnimTmplData.m_uAnimTemplateSequenceID = uTemplateUniqueID;
        m_xPendingAnimTmplData.m_bNeedsMvmntTranslation = bNeedsMovementTranslation;
        m_xPendingAnimTmplData.m_xPosition = xEndPos;
        m_xPendingAnimTmplData.m_xOrientQ.FromMatrix(xEndOrientM);
    }
    else {

        const Axon_Gamescene_AnimTemplate *pxAnimTemplate = Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(uTemplateUniqueID);
        if (pxAnimTemplate) {

            Asura_Quat xEndOrientQ(xEndOrientM);
            StartAnimTemplate(pxAnimTemplate, xEndPos, xEndOrientQ, bNeedsMovementTranslation);
        }
        else {

            StopAnimTemplate();
        }
        m_iPendingAnimTmplCmd = NO_TMPL_CMD_PENDING;
    }
}
// match: 0x0187B200
bool Axon_Brain::AnimTemplateIsFinished(const unsigned int uTemplateUniqueID)
{
    if (m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID == uTemplateUniqueID) {


        const Axon_Gamescene_AnimTemplate *pxTemplate = Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID);
        if (pxTemplate) {

            const float fAnimTemplateTime = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - m_xCurrentAnimTmplData.m_fStartTimer;

            Asura_MetaTag_Query xOwnerMetaTagContext;
            m_xOwnerInterface.FetchCurrentMetaTagContext(xOwnerMetaTagContext);
            return fAnimTemplateTime > pxTemplate->GetDuration(xOwnerMetaTagContext);
        }
        else {

            return true;
        }
    }
    else if (m_iPendingAnimTmplCmd == PLAY_ANIM_TMPL && m_xPendingAnimTmplData.m_uAnimTemplateSequenceID == uTemplateUniqueID) {

        return false;
    }
    else {






        return true;
    }
}
// match: 0x0187B380
float Axon_Brain::GetCurrentAnimTemplateRemainingTime() const
{
    if (m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID != -1) {

        const float fTemplateDuration = GetAnimTemplateDuration(m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID);
        return fTemplateDuration - (Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - m_xCurrentAnimTmplData.m_fStartTimer);
    }
    else if (m_iPendingAnimTmplCmd == PLAY_ANIM_TMPL) {

        return GetAnimTemplateDuration(m_xPendingAnimTmplData.m_uAnimTemplateSequenceID);
    }
    else {

        return 0.0f;
    }
}
// match: 0x0187B430
bool Axon_Brain::GetCurrentAnimTemplateMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const
{
    if (m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID != -1) {


        const Axon_Gamescene_AnimTemplate *pxTemplate = Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID);
        if (pxTemplate) {


            Asura_MetaTag_Query xOwnerMetaTagContext;
            m_xOwnerInterface.FetchCurrentMetaTagContext(xOwnerMetaTagContext);
            Asura_Matrix_3x3 xOrientM;




            const bool bOk = pxTemplate->GetMovementOffset(Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence() - m_xCurrentAnimTmplData.m_fStartTimer, xOwnerMetaTagContext, xPosition, xOrientM);
            xOrientQ.FromMatrix(xOrientM);
            return bOk;
        }
        else {

            return false;
        }
    }
    else {

        xPosition = Asura_Maths::ZeroVector3;
        xOrientQ = Asura_Maths::IdentityQuat;
        return true;
    }
}
// match: 0x0187B600
void Axon_Brain::StopCurrentAnimTemplate()
{


    if (m_bUpdatingBehaviours) {

        m_iPendingAnimTmplCmd = STOP_ANIM_TMPL;
    }
    else {

        StopAnimTemplate();
        m_iPendingAnimTmplCmd = NO_TMPL_CMD_PENDING;
    }
}
// match: 0x0187B680
void Axon_Brain::PlayDialogueEvent(const unsigned int uEventHashID) const
{
    m_xOwnerInterface.PlayDialogueEvent(uEventHashID);
}
// match: 0x0187B6F0
bool Axon_Brain::IsPlayingDialogueEvent(const unsigned int uEventHashID) const
{
    return m_xOwnerInterface.IsPlayingDialogueEvent(uEventHashID);
}
// match: 0x0187B760
void Axon_Brain::PlaySoundEvent(const unsigned int uEventHashID) const
{
    m_xOwnerInterface.PlaySoundEvent(uEventHashID);
}
// match: 0x0187B7D0
bool Axon_Brain::IsPlayingSoundEvent(const unsigned int uEventHashID) const
{
    return m_xOwnerInterface.IsPlayingSoundEvent(uEventHashID);
}
// match: 0x0187B840
unsigned int Axon_Brain::GetOwnerGuid() const
{

    unsigned int uGuid;  m_xOwnerInterface.GetGuid(uGuid);
    return uGuid;
}

// match: 0x0187B8F0
void Axon_Brain::GetOwnerName(Asura_String &xName) const
{
    m_xOwnerInterface.GetName(xName);
}

// match: 0x0187B960
void Axon_Brain::RequestBehaviourUpdate()
{
    if (m_iBehaviourUpdateHandle != ASURA_INVALID_HANDLE) {

        Axon_System::GetBehaviourUpdateScheduler().RequestUpdateCallback(m_iBehaviourUpdateHandle);
    }
}
// match: 0x0187B9D0
unsigned int Axon_Brain::GetInitialBTHashID() const
{
    unsigned int uInitialBTHashID = m_uInitialBTHashID;


    if (uInitialBTHashID == 0) {

        Asura_Blueprint_Reference xOwnerBPRef;
        m_xOwnerInterface.GetBlueprintRef(xOwnerBPRef);


        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xOwnerBPRef.m_uBPTypeHashID, xOwnerBPRef.m_uBPHashID);
        if (pxBlueprint) {

            uInitialBTHashID = pxBlueprint->GetParameterAsHash(uAXON_BP_PARAM_BEHAVIOURTREE_DEFAULT, uInitialBTHashID);
        }
    }

    return uInitialBTHashID;
}
// match: 0x0187BAE0
bool Axon_Brain::IsOnGamescene() const
{
    return m_ucGS2ActorCount > 0;
}
// match: 0x0187BB40
bool Axon_Brain::IsOnThisGS2Object(const unsigned int uGS2ObjectGuid) const
{
    if (!IsOnGamescene()) { return false; }

    const Axon_Behaviour *pxBehaviour = m_pxFirstBehaviour;
    while (pxBehaviour != NULL) {
        const Axon_Behaviour_GS2Actor *pxGS2Behaviour;

        if (pxBehaviour->GetType() == AXON_BEHAVIOUR_TYPE_GS2_ACTOR) {

            pxGS2Behaviour = static_cast<const Axon_Behaviour_GS2Actor *>(pxBehaviour);
        }
        else {





            pxGS2Behaviour = static_cast<const Axon_Behaviour_GS2Actor *>(Axon_Behaviour::GetChildWithType(pxBehaviour, AXON_BEHAVIOUR_TYPE_GS2_ACTOR, true));
        }

        if (pxGS2Behaviour && pxGS2Behaviour->GetCurrentEntityGuid() == uGS2ObjectGuid) {

            return true;
        }

        pxBehaviour = pxBehaviour->GetStackChild();
    }

    return false;
}

// match: 0x0187BC30
void Axon_Brain::InitialiseStatic() {
    s_pxSmallBehaviourMempool = new Asura_ResizingMempool(150, 88, __FILE__, __LINE__);
    s_pxMediumBehaviourMempool = new Asura_ResizingMempool(64, 128, __FILE__, __LINE__);
    s_pxLargeBehaviourMempool = new Asura_ResizingMempool(8, 1024, __FILE__, __LINE__);







    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE, sizeof(Axon_Behaviour_BTA_ChooseNode));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE, "Axon_Behaviour_BTA_ChooseNode");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_DBG_BREAKPOINT, sizeof(Axon_Behaviour_BTA_Dbg_Breakpoint));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_DBG_BREAKPOINT, "Axon_Behaviour_BTA_Dbg_Breakpoint");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_ACTOR, sizeof(Axon_Behaviour_BTA_Dbg_OutputToActor));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_ACTOR, "Axon_Behaviour_BTA_Dbg_OutputToActor");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_LOG, sizeof(Axon_Behaviour_BTA_Dbg_OutputToLog));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_LOG, "Axon_Behaviour_BTA_Dbg_OutputToLog");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE, sizeof(Axon_Behaviour_BTA_ExitGamescene));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE, "Axon_Behaviour_BTA_ExitGamescene");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_EXPR_SET_VARIABLE, sizeof(Axon_Behaviour_BTA_ExprSetVariable));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_EXPR_SET_VARIABLE, "Axon_Behaviour_BTA_ExprSetVariable");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_FOLLOW_ACTOR, sizeof(Axon_Behaviour_BTA_FollowActor));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_FOLLOW_ACTOR, "Axon_Behaviour_BTA_FollowActor");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_IDLE, sizeof(Axon_Behaviour_BTA_Idle));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_IDLE, "Axon_Behaviour_BTA_Idle");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE, sizeof(Axon_Behaviour_BTA_LeaveGS2Node));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE, "Axon_Behaviour_BTA_LeaveGS2Node");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT, sizeof(Axon_Behaviour_BTA_LookAt));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT, "Axon_Behaviour_BTA_LookAt");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM, sizeof(Axon_Behaviour_BTA_MoveAwayFrom));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM, "Axon_Behaviour_BTA_MoveAwayFrom");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_MOVE_TO, sizeof(Axon_Behaviour_BTA_MoveTo));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_MOVE_TO, "Axon_Behaviour_BTA_MoveTo");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_ANIM, sizeof(Axon_Behaviour_BTA_PlayAnim));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_ANIM, "Axon_Behaviour_BTA_PlayAnim");

    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE, sizeof(Axon_Behaviour_BTA_PlayDialogue));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE, "Axon_Behaviour_BTA_PlayDialogue");

    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE, sizeof(Axon_Behaviour_BTA_PlayMove));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE, "Axon_Behaviour_BTA_PlayMove");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_SOUND_EVENT, sizeof(Axon_Behaviour_BTA_PlaySoundEvent));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_PLAY_SOUND_EVENT, "Axon_Behaviour_BTA_PlaySoundEvent");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_SET_VARIABLE, sizeof(Axon_Behaviour_BTA_SetVariable));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_SET_VARIABLE, "Axon_Behaviour_BTA_SetVariable");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_TURN_TO, sizeof(Axon_Behaviour_BTA_TurnTo));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_TURN_TO, "Axon_Behaviour_BTA_TurnTo");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_USE_COVERPOINT, sizeof(Axon_Behaviour_BTA_UseCoverpoint));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_USE_COVERPOINT, "Axon_Behaviour_BTA_UseCoverpoint");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_USE_GUARD_ZONE, sizeof(Axon_Behaviour_BTA_UseGuardZone));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_USE_GUARD_ZONE, "Axon_Behaviour_BTA_UseGuardZone");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_USE_GS2, sizeof(Axon_Behaviour_BTA_UseGS2));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_USE_GS2, "Axon_Behaviour_BTA_UseGS2");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_WANDER, sizeof(Axon_Behaviour_BTA_Wander));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_WANDER, "Axon_Behaviour_BTA_Wander");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_TELEPORT_TO, sizeof(Axon_Behaviour_BTA_TeleportTo));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTA_TELEPORT_TO, "Axon_Behaviour_BTA_TeleportTo");

    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_AND, sizeof(Axon_Behaviour_BTC_AND));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_AND, "Axon_Behaviour_BTC_AND");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_NODE, sizeof(Axon_Behaviour_BTC_CanChooseNode));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_NODE, "Axon_Behaviour_BTC_CanChooseNode");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_PATHFIND_BETWEEN, sizeof(Axon_Behaviour_BTC_CanPathfindBetween));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_PATHFIND_BETWEEN, "Axon_Behaviour_BTC_CanPathfindBetween");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_PLAY_MOVE, sizeof(Axon_Behaviour_BTC_CanPlayMove));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_PLAY_MOVE, "Axon_Behaviour_BTC_CanPlayMove");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_SEE, sizeof(Axon_Behaviour_BTC_CanSee));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CAN_SEE, "Axon_Behaviour_BTC_CanSee");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CONDITION, sizeof(Axon_Behaviour_BTC_Condition));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_CONDITION, "Axon_Behaviour_BTC_Condition");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_EXPR_CONDITION, sizeof(Axon_Behaviour_BTC_ExprCondition));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_EXPR_CONDITION, "Axon_Behaviour_BTC_ExprCondition");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_FALSE, sizeof(Axon_Behaviour_BTC_False));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_FALSE, "Axon_Behaviour_BTC_False");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT, sizeof(Axon_Behaviour_BTC_HasThreat));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT, "Axon_Behaviour_BTC_HasThreat");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_HEALTH_CHECK, sizeof(Axon_Behaviour_BTC_HealthCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_HEALTH_CHECK, "Axon_Behaviour_BTC_HealthCheck");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_LOF_CHECK, sizeof(Axon_Behaviour_BTC_LOFCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_LOF_CHECK, "Axon_Behaviour_BTC_LOFCheck");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_LOOK_DIRECTION_CHECK, sizeof(Axon_Behaviour_BTC_LookDirectionCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_LOOK_DIRECTION_CHECK, "Axon_Behaviour_BTC_LookDirectionCheck");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK, sizeof(Axon_Behaviour_BTC_LOSCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK, "Axon_Behaviour_BTC_LOSCheck");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_NOT, sizeof(Axon_Behaviour_BTC_NOT));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_NOT, "Axon_Behaviour_BTC_NOT");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_OR, sizeof(Axon_Behaviour_BTC_OR));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_OR, "Axon_Behaviour_BTC_OR");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_ORIENTATION_CHECK, sizeof(Axon_Behaviour_BTC_OrientationCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_ORIENTATION_CHECK, "Axon_Behaviour_BTC_OrientationCheck");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK, sizeof(Axon_Behaviour_BTC_PhysicsCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK, "Axon_Behaviour_BTC_PhysicsCheck");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_PLAYING_MOVE, sizeof(Axon_Behaviour_BTC_PlayingMove));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_PLAYING_MOVE, "Axon_Behaviour_BTC_PlayingMove");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_PROVIDES_COVER_FROM, sizeof(Axon_Behaviour_BTC_ProvidesCoverFrom));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_PROVIDES_COVER_FROM, "Axon_Behaviour_BTC_ProvidesCoverFrom");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK, sizeof(Axon_Behaviour_BTC_RangeCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK, "Axon_Behaviour_BTC_RangeCheck");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_TRUE, sizeof(Axon_Behaviour_BTC_True));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_TRUE, "Axon_Behaviour_BTC_True");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_WAYPOINT_ZONE_CHECK, sizeof(Axon_Behaviour_BTC_WaypointZoneCheck));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTC_WAYPOINT_ZONE_CHECK, "Axon_Behaviour_BTC_WaypointZoneCheck");

    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_FAIL, sizeof(Axon_Behaviour_BTD_AlwaysFail));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_FAIL, "Axon_Behaviour_BTD_AlwaysFail");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_SUCCEED, sizeof(Axon_Behaviour_BTD_AlwaysSucceed));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_SUCCEED, "Axon_Behaviour_BTD_AlwaysSucceed");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_BLACKBOARD, sizeof(Axon_Behaviour_BTD_Blackboard));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_BLACKBOARD, "Axon_Behaviour_BTD_Blackboard");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_DBG_BREAKPOINT, sizeof(Axon_Behaviour_BTD_Dbg_Breakpoint));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_DBG_BREAKPOINT, "Axon_Behaviour_BTD_Dbg_Breakpoint");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_ACTOR, sizeof(Axon_Behaviour_BTD_Dbg_OutputToActor));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_ACTOR, "Axon_Behaviour_BTD_Dbg_OutputToActor");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_LOG, sizeof(Axon_Behaviour_BTD_Dbg_OutputToLog));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_LOG, "Axon_Behaviour_BTD_Dbg_OutputToLog");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_EXPR_SET_VARIABLE, sizeof(Axon_Behaviour_BTD_ExprSetVariable));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_EXPR_SET_VARIABLE, "Axon_Behaviour_BTD_ExprSetVariable");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_LOCK_NODE, sizeof(Axon_Behaviour_BTD_LockNode));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_LOCK_NODE, "Axon_Behaviour_BTD_LockNode");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_LOOP, sizeof(Axon_Behaviour_BTD_Loop));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_LOOP, "Axon_Behaviour_BTD_Loop");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_MODIFY_PATH_FIND, sizeof(Axon_Behaviour_BTD_ModifyPathFind));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_MODIFY_PATH_FIND, "Axon_Behaviour_BTD_ModifyPathFind");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_SEND_MESSAGES, sizeof(Axon_Behaviour_BTD_SendMessages));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_SEND_MESSAGES, "Axon_Behaviour_BTD_SendMessages");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_SET_VARIABLE, sizeof(Axon_Behaviour_BTD_SetVariable));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_SET_VARIABLE, "Axon_Behaviour_BTD_SetVariable");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_SPEED, sizeof(Axon_Behaviour_BTD_Speed));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_SPEED, "Axon_Behaviour_BTD_Speed");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_STOPWATCH, sizeof(Axon_Behaviour_BTD_Stopwatch));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_STOPWATCH, "Axon_Behaviour_BTD_Stopwatch");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_TIMER, sizeof(Axon_Behaviour_BTD_Timer));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_TIMER, "Axon_Behaviour_BTD_Timer");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_TIMER_FILTER, sizeof(Axon_Behaviour_BTD_TimerFilter));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTD_TIMER_FILTER, "Axon_Behaviour_BTD_TimerFilter");

    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_CONTINUOUS, sizeof(Axon_Behaviour_BTM_Continuous));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_CONTINUOUS, "Axon_Behaviour_BTM_Continuous");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_PARALLEL, sizeof(Axon_Behaviour_BTM_Parallel));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_PARALLEL, "Axon_Behaviour_BTM_Parallel");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_PROBABILITY, sizeof(Axon_Behaviour_BTM_Probability));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_PROBABILITY, "Axon_Behaviour_BTM_Probability");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_REFERENCE, sizeof(Axon_Behaviour_BTM_Reference));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_REFERENCE, "Axon_Behaviour_BTM_Reference");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_SENTINEL, sizeof(Axon_Behaviour_BTM_Sentinel));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_SENTINEL, "Axon_Behaviour_BTM_Sentinel");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_SERIAL, sizeof(Axon_Behaviour_BTM_Serial));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_BTM_SERIAL, "Axon_Behaviour_BTM_Serial");

    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, sizeof(Axon_Behaviour_GS2Actor));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, "Axon_Behaviour_GS2Actor");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_ATTRACTOR_EN_ROUTE, sizeof(Axon_Behaviour_GS2AttractorEnRoute));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_ATTRACTOR_EN_ROUTE, "Axon_Behaviour_GS2AttractorEnRoute");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_NODE, sizeof(Axon_Behaviour_GS2Node));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_NODE, "Axon_Behaviour_GS2Node");
    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_SPLINE, sizeof(Axon_Behaviour_GS2Spline));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_GS2_SPLINE, "Axon_Behaviour_GS2Spline");

    s_xBehaviourSizeTable.Insert(AXON_BEHAVIOUR_TYPE_MOVEMENT, sizeof(Axon_Behaviour_Movement_Traversal<Axon_LinkTraverser_Standard, Axon_LinkTraverser_GS2>));  s_xBehaviourNameTable.Insert(AXON_BEHAVIOUR_TYPE_MOVEMENT, "Axon_Behaviour_Movement_Traversal<>");

}
// match: 0x0187D460
void Axon_Brain::ShutdownStatic()
{

    s_xBehaviourSizeTable.Clear();

    s_xBehaviourNameTable.Clear();



    if (s_pxLargeBehaviourMempool) {

        if (!s_pxLargeBehaviourMempool->IsEmpty()) {

            ASURA_ASSERT(false, "Axon_Brain::ShutdownStatic - there are still large behaviours allocated - see console output");

            OutputBehaviourMempoolContents(*s_pxLargeBehaviourMempool);
        }


        delete s_pxLargeBehaviourMempool;
        s_pxLargeBehaviourMempool = NULL;
    }
    if (s_pxMediumBehaviourMempool) {

        if (!s_pxMediumBehaviourMempool->IsEmpty()) {

            ASURA_ASSERT(false, "Axon_Brain::ShutdownStatic - there are still medium behaviours allocated - see console output");

            OutputBehaviourMempoolContents(*s_pxMediumBehaviourMempool);
        }


        delete s_pxMediumBehaviourMempool;
        s_pxMediumBehaviourMempool = NULL;
    }
    if (s_pxSmallBehaviourMempool) {

        if (!s_pxSmallBehaviourMempool->IsEmpty()) {

            ASURA_ASSERT(false, "Axon_Brain::ShutdownStatic - there are still small behaviours allocated - see console output");

            OutputBehaviourMempoolContents(*s_pxSmallBehaviourMempool);
        }


        delete s_pxSmallBehaviourMempool;
        s_pxSmallBehaviourMempool = NULL;
    }
}




















































// match: 0x0187D7A0
void Axon_Brain::OnActivate()
{
    CreateInitialBehaviours();
    RegisterCallbacks();
}
// match: 0x0187D820
void Axon_Brain::OnDeactivate()
{
    UnregisterCallbacks();
    DestroyAllBehaviours();
}
// match: 0x0187D890
void Axon_Brain::OnPause()
{
    if (m_pxFirstBehaviour) {

        m_pxFirstBehaviour->DoPause();
    }
    UnregisterCallbacks();
}
// match: 0x0187D930
void Axon_Brain::OnUnpause()
{
    RegisterCallbacks();
    if (m_pxFirstBehaviour) {

        m_pxFirstBehaviour->DoUnpause();
    }
}
// match: 0x0187D9B0
void Axon_Brain::RegisterCallbacks()
{
    if (m_iBehaviourUpdateHandle == ASURA_INVALID_HANDLE) {

        Asura_Scheduler &xBehaviourUpdateScheduler = Axon_System::GetBehaviourUpdateScheduler();
        Asura_Callback_MemberFunction_1Arg<void,float,Axon_Brain> xBehaviourUpdateCallback(this, &Axon_Brain::DoBehaviourUpdate);
        m_iBehaviourUpdateHandle = xBehaviourUpdateScheduler.RegisterCallback(0.1f, &xBehaviourUpdateCallback);
    }
    m_bCallbacksRegistered = true;
}
// match: 0x0187DB70
void Axon_Brain::UnregisterCallbacks()
{
    m_bCallbacksRegistered = false;
    if (m_iBehaviourUpdateHandle != ASURA_INVALID_HANDLE) {

        Axon_System::GetBehaviourUpdateScheduler().UnregisterCallback(m_iBehaviourUpdateHandle);
        m_iBehaviourUpdateHandle = ASURA_INVALID_HANDLE;
    }
}
// match: 0x0187DC00
bool Axon_Brain::HandleMessage(const Asura_Message *pxMessage)
{




    bool bHandledMessage = false;
    bool bPassToBehaviours = false;

    switch (pxMessage->GetMsgID()) {

        case ASURA_MSG_ACTIVATE:

            if (!m_bActive) {


                OnActivate();
                m_bActive = true;
            }

            bHandledMessage = true;
            break;


        case ASURA_MSG_DEACTIVATE:

            if (m_bActive) {


                m_bActive = false;
                OnDeactivate();
            }

            bHandledMessage = true;
            break;


        case ASURA_MSG_AXON_SET_PAUSED:

            if (m_bActive) {

                const Axon_Msg_Set_Paused *pxSetPausedData = static_cast<const Axon_Msg_Set_Paused *>(pxMessage->GetData());
                if (pxSetPausedData) {

                    if (pxSetPausedData->m_bPause != static_cast<bool>(m_bPaused)) {

                        if (pxSetPausedData->m_bPause) {


                            OnPause();
                        }
                        else {


                            OnUnpause();
                        }

                        m_bPaused = pxSetPausedData->m_bPause;
                    }
                }
            }


            bHandledMessage = true;
            break;


        case ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE:


            if (IsActive()) {

                if (IsOnGamescene()) {




                    bHandledMessage = true;
                }
                else {

                    CreateAndPushBehaviour(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, true);
                    bPassToBehaviours = true;
                }
            }
            else {




                bHandledMessage = true;
            }

            break;


        case ASURA_MSG_AXON_GS2_USE_NODE:

            if (IsActive()) {

                const Axon_Msg_GS2_Use_Node *pxUNMsg = static_cast<const Axon_Msg_GS2_Use_Node *>(pxMessage->GetData());
                if (pxUNMsg->GetMustCreateNewGS2Behaviour() || !IsOnGamescene()) {

                    CreateAndPushBehaviour(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, true);
                }

                bPassToBehaviours = true;
            }
            else {




                bHandledMessage = true;
            }

            break;


        case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
        case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
        case ASURA_MSG_AXON_GS2_TAKE_LINK:
        case ASURA_MSG_AXON_GS2_LEAVE_NODE:
        case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
        case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
        case ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL:

            if (IsOnGamescene()) {

                bPassToBehaviours = true;
            }
            else {




                bHandledMessage = true;
            }

            break;


        case ASURA_MSG_AXON_SET_BEHAVIOUR_TREE:

            if (IsOnGamescene()) {

                bPassToBehaviours = true;
            }
            else if (IsActive()) {


                const Axon_Msg_BT_Set_Behaviour_Tree *const pxMsgData = static_cast<const Axon_Msg_BT_Set_Behaviour_Tree *>(pxMessage->GetData());
                if (pxMsgData) {

                    if (pxMsgData->IsActionAdd()) {

                        CreateAndPushBehaviourTree(pxMsgData->GetBTHashID(), true);
                    }
                    else if (pxMsgData->IsActionReplace()) {

                        DestroyAllBehaviours();
                        CreateAndPushBehaviourTree(pxMsgData->GetBTHashID(), true);
                    }
                }
                bHandledMessage = true;
            }

            break;


        default:


            bPassToBehaviours = true;
            break;
    }


    if (bPassToBehaviours && m_pxFirstBehaviour) {

        bHandledMessage |= m_pxFirstBehaviour->DoHandleMessage(pxMessage);
    }

    return bHandledMessage;
}
// match: 0x0187E230
void Axon_Brain::ActivateBehavioursIfNecessary()
{


    const bool bShouldActivateBehaviours = m_pxFirstBehaviour != NULL && (!m_pxFirstBehaviour->HasActivateBeenCalled() || m_pxFirstBehaviour->IsPaused());

    if (bShouldActivateBehaviours) {


        if (m_pxFirstBehaviour->HasActivateBeenCalled()) {

            m_pxFirstBehaviour->DoUnpause();


            if (m_pxFirstBehaviour->IsFinished()) {

                PopDeactivateAndDestroyTopBehaviour();
                ActivateBehavioursIfNecessary();
            }
        }
        else {




            if (!m_pxFirstBehaviour->Activate() || m_pxFirstBehaviour->IsFinished()) {

                PopDeactivateAndDestroyTopBehaviour();
                ActivateBehavioursIfNecessary();
            }
        }
    }
}
// match: 0x0187E390
void Axon_Brain::UpdateBehaviours(const float fTimeslice)
{
    if (m_bPaused || !m_bActive) { return; }


    bool bCanUpdateBehaviours;  m_xOwnerInterface.CanUpdateBehaviours(bCanUpdateBehaviours);
    if (!bCanUpdateBehaviours) {

        return;
    }

    SetShouldBufferMessages(true);

    ActivateBehavioursIfNecessary();

    if (m_pxFirstBehaviour != NULL) {

        m_bUpdatingBehaviours = true;

        ASURA_ASSERT(( m_pxFirstBehaviour->GetSibling() == NULL ), "Axon_Brain::UpdateBehaviours - the top behaviour should not have siblings");
        m_pxFirstBehaviour->DoUpdate(fTimeslice);
        if (m_pxFirstBehaviour->IsFinished()) {


            PopDeactivateAndDestroyTopBehaviour();

            ActivateBehavioursIfNecessary();
        }

        m_bUpdatingBehaviours = false;
    }

    SetShouldBufferMessages(false);
}
// match: 0x0187E5A0
void Axon_Brain::UpdateAnimTmplState()
{
    switch (m_iPendingAnimTmplCmd) {

        case PLAY_ANIM_TMPL: {


            const Axon_Gamescene_AnimTemplate *pxAnimTemplate = Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(m_xPendingAnimTmplData.m_uAnimTemplateSequenceID);
            if (pxAnimTemplate) {





                StartAnimTemplate(pxAnimTemplate, m_xPendingAnimTmplData.m_xPosition, m_xPendingAnimTmplData.m_xOrientQ, m_xPendingAnimTmplData.m_bNeedsMvmntTranslation);
            }
            else {

                StopAnimTemplate();
            }

            m_iPendingAnimTmplCmd = NO_TMPL_CMD_PENDING;
            break;
        }

        case STOP_ANIM_TMPL:

            StopAnimTemplate();

            m_iPendingAnimTmplCmd = NO_TMPL_CMD_PENDING;
            break;
    }





}



// match: 0x0187E6A0
void Axon_Brain::StartAnimTemplate(const Axon_Gamescene_AnimTemplate *pxAnimTemplate, const Asura_Vector_3 &xEndPos, const Asura_Quat &xEndOrientQ, const bool bUseClientMovement)
{
    m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID = pxAnimTemplate->GetUniqueID();
    m_xCurrentAnimTmplData.m_fStartTimer = Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence();
    m_xCurrentAnimTmplData.m_bNeedsMvmntTranslation = bUseClientMovement;

    Asura_Vector_3 xCurrentPosition;
    GetPosition(xCurrentPosition, 0);
    Asura_Matrix_3x3 xCurrentOrientM;
    GetOrientation(xCurrentOrientM);


    if (xEndPos.x == LargeFloat) {

        Asura_MetaTag_Query xOwnerMetaTagContext;
        m_xOwnerInterface.FetchCurrentMetaTagContext(xOwnerMetaTagContext);
        Asura_Vector_3 xPosOffset;
        Asura_Matrix_3x3 xOriOffsetM;
        if (pxAnimTemplate->GetMovementOffset(LargeFloat, xOwnerMetaTagContext, xPosOffset, xOriOffsetM)) {

            m_xCurrentAnimTmplData.m_xPosition = xCurrentPosition + xPosOffset * xCurrentOrientM;
            m_xCurrentAnimTmplData.m_xOrientQ.FromMatrix(xCurrentOrientM * xOriOffsetM);
            m_xCurrentAnimTmplData.m_bIsStartNotDestPosOri = false;
        }
        else {


            m_xCurrentAnimTmplData.m_xPosition = xCurrentPosition;
            m_xCurrentAnimTmplData.m_xOrientQ.FromMatrix(xCurrentOrientM);
            m_xCurrentAnimTmplData.m_bIsStartNotDestPosOri = true;
        }
    }
    else {

        m_xCurrentAnimTmplData.m_xPosition = xEndPos;
        m_xCurrentAnimTmplData.m_xOrientQ = xEndOrientQ;
        m_xCurrentAnimTmplData.m_bIsStartNotDestPosOri = false;
    }


    int iPhysicsObjectType;  m_xOwnerInterface.GetPhysicsObjectType(iPhysicsObjectType);
    m_xCurrentAnimTmplData.m_bOwnerIsExtControl = (iPhysicsObjectType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);

    SendAnimationSequenceData(m_xCurrentAnimTmplData);
}
// match: 0x0187EA90
void Axon_Brain::StopAnimTemplate()
{
    m_xCurrentAnimTmplData.m_uAnimTemplateSequenceID = static_cast<unsigned int>(-1);
    m_xCurrentAnimTmplData.SetInvalid();
    SendAnimationSequenceData(m_xCurrentAnimTmplData);
}
// match: 0x0187EB10
void Axon_Brain::RestartAnimTemplate()
{


    int iPhysicsObjectType;  m_xOwnerInterface.GetPhysicsObjectType(iPhysicsObjectType);
    m_xCurrentAnimTmplData.m_bOwnerIsExtControl = (iPhysicsObjectType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);

    SendAnimationSequenceData(m_xCurrentAnimTmplData);
}
// match: 0x0187EC00
void Axon_Brain::SendAnimationSequenceData(const Axon_Gamescene_AnimSequenceData &xSequenceData) const
{

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA, sizeof(Axon_Gamescene_AnimSequenceData), 0, &xSequenceData);
    if (pxMessage) {

        pxMessage->SetFromGuid(GetOwnerGuid());
        pxMessage->SetToGuid(GetOwnerGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x0187ECB0
unsigned int Axon_Brain::GetBehaviourSize(const unsigned int uBehaviourType) const
{
    const unsigned int *puSize = s_xBehaviourSizeTable.Find(uBehaviourType);
    return puSize ? *puSize : 0;
}

// match: 0x0187ED40
Asura_String Axon_Brain::GetBehaviourName(const unsigned int uBehaviourType) const
{
    const Asura_String *pxName = s_xBehaviourNameTable.Find(uBehaviourType);
    return pxName ? *pxName : "*unknown*";
}
#include "Core/Asura_MemoryManagement_DebugOff.h"

// match: 0x0187EE30
Axon_Behaviour *Axon_Brain::CreateBehaviourHere(const unsigned int uBehaviourType, void *pMemory)
{
    Axon_Behaviour *pxBehaviour = NULL;


    switch (uBehaviourType) {

        case AXON_BEHAVIOUR_TYPE_BTA_CHOOSE_NODE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_ChooseNode(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_DBG_BREAKPOINT: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_Dbg_Breakpoint(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_ACTOR: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_Dbg_OutputToActor(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_DBG_OUTPUT_TO_LOG: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_Dbg_OutputToLog(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_EXIT_GAMESCENE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_ExitGamescene(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_EXPR_SET_VARIABLE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_ExprSetVariable(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_FOLLOW_ACTOR: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_FollowActor(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_IDLE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_Idle(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_LEAVE_GS2_NODE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_LeaveGS2Node(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_LookAt(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_MoveAwayFrom(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_MOVE_TO: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_MoveTo(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_PLAY_ANIM: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_PlayAnim(*this); break;

        case AXON_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_PlayDialogue(*this); break;

        case AXON_BEHAVIOUR_TYPE_BTA_PLAY_MOVE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_PlayMove(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_PLAY_SOUND_EVENT: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_PlaySoundEvent(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_SET_VARIABLE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_SetVariable(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_TURN_TO: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_TurnTo(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_USE_GS2: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_UseGS2(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_USE_COVERPOINT: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_UseCoverpoint(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_USE_GUARD_ZONE: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_UseGuardZone(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_WANDER: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_Wander(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTA_TELEPORT_TO: pxBehaviour = new (pMemory) Axon_Behaviour_BTA_TeleportTo(*this); break;

        case AXON_BEHAVIOUR_TYPE_BTC_AND: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_AND(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_NODE: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_CanChooseNode(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_CAN_PATHFIND_BETWEEN: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_CanPathfindBetween(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_CAN_PLAY_MOVE: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_CanPlayMove(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_CAN_SEE: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_CanSee(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_CONDITION: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_Condition(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_EXPR_CONDITION: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_ExprCondition(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_FALSE: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_False(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_HAS_THREAT: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_HasThreat(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_HEALTH_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_HealthCheck(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_LOF_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_LOFCheck(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_LOOK_DIRECTION_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_LookDirectionCheck(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_LOS_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_LOSCheck(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_NOT: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_NOT(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_OR: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_OR(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_ORIENTATION_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_OrientationCheck(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_PHYSICS_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_PhysicsCheck(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_PLAYING_MOVE: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_PlayingMove(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_PROVIDES_COVER_FROM: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_ProvidesCoverFrom(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_RANGE_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_RangeCheck(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_TRUE: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_True(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTC_WAYPOINT_ZONE_CHECK: pxBehaviour = new (pMemory) Axon_Behaviour_BTC_WaypointZoneCheck(*this); break;

        case AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_FAIL: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_AlwaysFail(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_ALWAYS_SUCCEED: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_AlwaysSucceed(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_BLACKBOARD: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Blackboard(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_DBG_BREAKPOINT: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Dbg_Breakpoint(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_ACTOR: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Dbg_OutputToActor(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_DBG_OUTPUT_TO_LOG: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Dbg_OutputToLog(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_EXPR_SET_VARIABLE: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_ExprSetVariable(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_LOCK_NODE: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_LockNode(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_LOOP: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Loop(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_MODIFY_PATH_FIND: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_ModifyPathFind(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_SEND_MESSAGES: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_SendMessages(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_SET_VARIABLE: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_SetVariable(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_SPEED: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Speed(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_STOPWATCH: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Stopwatch(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_TIMER: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_Timer(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTD_TIMER_FILTER: pxBehaviour = new (pMemory) Axon_Behaviour_BTD_TimerFilter(*this); break;

        case AXON_BEHAVIOUR_TYPE_BTM_CONTINUOUS: pxBehaviour = new (pMemory) Axon_Behaviour_BTM_Continuous(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTM_PARALLEL: pxBehaviour = new (pMemory) Axon_Behaviour_BTM_Parallel(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTM_PROBABILITY: pxBehaviour = new (pMemory) Axon_Behaviour_BTM_Probability(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTM_REFERENCE: pxBehaviour = new (pMemory) Axon_Behaviour_BTM_Reference(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTM_SENTINEL: pxBehaviour = new (pMemory) Axon_Behaviour_BTM_Sentinel(*this); break;
        case AXON_BEHAVIOUR_TYPE_BTM_SERIAL: pxBehaviour = new (pMemory) Axon_Behaviour_BTM_Serial(*this); break;

        case AXON_BEHAVIOUR_TYPE_GS2_ACTOR: pxBehaviour = new (pMemory) Axon_Behaviour_GS2Actor(*this); break;
        case AXON_BEHAVIOUR_TYPE_GS2_ATTRACTOR_EN_ROUTE: pxBehaviour = new (pMemory) Axon_Behaviour_GS2AttractorEnRoute(*this); break;
        case AXON_BEHAVIOUR_TYPE_GS2_NODE: pxBehaviour = new (pMemory) Axon_Behaviour_GS2Node(*this); break;
        case AXON_BEHAVIOUR_TYPE_GS2_SPLINE: pxBehaviour = new (pMemory) Axon_Behaviour_GS2Spline(*this); break;

        case AXON_BEHAVIOUR_TYPE_MOVEMENT: pxBehaviour = new (pMemory) Axon_Behaviour_Movement_Traversal<Axon_LinkTraverser_Standard, Axon_LinkTraverser_GS2>(*this); break;



        default: { ASURA_ASSERT(false, "Axon_Brain::CreateBehaviour - unknown behaviour type"); }
    }




    return pxBehaviour;
}
#include "Core/Asura_MemoryManagement_DebugOn.h"
// match: 0x01880D70
void Axon_Brain::DestroyAllBehaviours()
{
    while (m_pxFirstBehaviour) {

        PopDeactivateAndDestroyTopBehaviour();
    }
}
// match: 0x01880DD0
Axon_Behaviour *Axon_Brain::CreateAndPushBehaviour(const unsigned int uBehaviourType, const bool bIncludeActivation)
{
    Axon_Behaviour *pxBehaviour = CreateBehaviour(uBehaviourType);
    if (pxBehaviour == NULL) {

        return NULL;
    }

    if (m_pxFirstBehaviour && m_pxFirstBehaviour->HasActivateBeenCalled()) {

        m_pxFirstBehaviour->DoPause();
    }

    if (!bIncludeActivation || pxBehaviour->DoActivate()) {

        pxBehaviour->SetStackChild(m_pxFirstBehaviour);
        m_pxFirstBehaviour = pxBehaviour;
        return pxBehaviour;
    }
    else {


        pxBehaviour->DoDeactivate();
        DestroyBehaviour(pxBehaviour);
        if (m_pxFirstBehaviour && m_pxFirstBehaviour->HasActivateBeenCalled()) {

            m_pxFirstBehaviour->DoUnpause();
        }


        return NULL;
    }
}
// match: 0x01880FB0
Axon_Behaviour *Axon_Brain::CreateAndPushBehaviourTree(const unsigned int uBTHashID, const bool bIncludeActivation)
{
    const Axon_BehaviourTree *pxBT = Axon_BehaviourTree_System::GetBT(uBTHashID);
    if (pxBT == NULL) {

        return NULL;
    }


    bool bOk = true;

    Axon_Behaviour *pxBehaviour = CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), uBTHashID, bOk);
    if (pxBehaviour == NULL) {

        return NULL;
    }
    else if (!bOk) {

        DestroyBehaviour(pxBehaviour);
        return NULL;
    }


    if (m_pxFirstBehaviour && m_pxFirstBehaviour->HasActivateBeenCalled()) {

        m_pxFirstBehaviour->DoPause();
    }



    if (!bIncludeActivation || pxBehaviour->Activate()) {

        pxBehaviour->SetStackChild(m_pxFirstBehaviour);
        m_pxFirstBehaviour = pxBehaviour;
        return pxBehaviour;
    }
    else {


        pxBehaviour->DoDeactivate();
        DestroyBehaviour(pxBehaviour);
        if (m_pxFirstBehaviour && m_pxFirstBehaviour->HasActivateBeenCalled()) {

            m_pxFirstBehaviour->DoUnpause();
        }


        return NULL;
    }
}
// match: 0x018811C0
void Axon_Brain::SetShouldBufferMessages(const bool bBuffer)
{
    if (bBuffer) {

        m_uMessageBufferCount++;
    }
    else {

        ASURA_ASSERT(m_uMessageBufferCount > 0, "Axon_Brain::SetShouldBufferMessages - buffer count going negative");


        if (m_uMessageBufferCount == 1) {

            FlushMessages();
        }
        m_uMessageBufferCount--;
    }
}
// match: 0x018812D0
void Axon_Brain::SetOwnerPhysicsObjectType(const int iType)
{
    m_xOwnerInterface.SetPhysicsObjectType(iType);
}
// match: 0x01881340
void Axon_Brain::PopDeactivateAndDestroyTopBehaviour()
{
    if (m_pxFirstBehaviour) {


        Axon_Behaviour *pxOldFirstBehaviour = m_pxFirstBehaviour;
        m_pxFirstBehaviour = pxOldFirstBehaviour->GetStackChild();
        pxOldFirstBehaviour->DoDeactivate();
        DestroyBehaviour(pxOldFirstBehaviour);
    }
}
// match: 0x01881410
void Axon_Brain::AddToBottomOfStack(Axon_Behaviour *pxBehaviour)
{
    if (m_pxFirstBehaviour == NULL) {

        m_pxFirstBehaviour = pxBehaviour;
    }
    else {

        Axon_Behaviour *pxStackedBehaviour = m_pxFirstBehaviour;
        while (pxStackedBehaviour->GetStackChild()) {

            pxStackedBehaviour = pxStackedBehaviour->GetStackChild();
        }
        pxStackedBehaviour->SetStackChild(pxBehaviour);
    }
}
// match: 0x018814B0
void Axon_Brain::FlushMessages()
{
    Asura_Message *pxMessage;
    while ((pxMessage = m_xMessageQueue.PopTailObject()) != NULL) {

        if (!HandleMessage(pxMessage)) {






            ASURA_ASSERTF(false, "Axon_Brain::FlushMessages - queued message not handled. From Guid: %u , To Guid: %u , MessageID : %u , Message Description: %s", pxMessage->GetFromGuid(), pxMessage->GetToGuid(), pxMessage->GetMsgID(), Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID()));
        }
        Asura_Network::DestroyMessage(pxMessage);
    }
}
// match: 0x01881620
void Axon_Brain::EnsurePhyObjTypeStackHasCapacity(const unsigned int uRequiredCapacity, const bool bPreserveValues)
{
    const unsigned int uOldCapacity = m_xOwnerPhyObjTypeStack.GetCapacity();
    unsigned int uNewCapacity = uOldCapacity;
    while (uNewCapacity < uRequiredCapacity) {

        uNewCapacity *= 2;
    }

    if (uNewCapacity > uOldCapacity) {

        if (!bPreserveValues) {

            m_xOwnerPhyObjTypeStack.Release();
        }
        m_xOwnerPhyObjTypeStack.Reserve(uNewCapacity);
    }
}

// match: 0x018816D0
void Axon_Brain::OutputBehaviourMempoolContents(const Asura_ResizingMempool &xMempool)
{


    Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > xUnsorted(128, NULL);
    for (Asura_ResizingMempool_ConstIterator xMPIter(xMempool); !xMPIter.Done(); xMPIter.Next()) {

        const Axon_Behaviour *pxBehaviour = static_cast<const Axon_Behaviour *>(xMPIter.GetCurrent());

        unsigned int *puEntry = xUnsorted.Find(pxBehaviour->GetType());
        if (puEntry) {

            (*puEntry)++;
        }
        else {

            xUnsorted.Insert(pxBehaviour->GetType(), 1);
        }
    }



    Asura_Collection_LinkedList<BehaviourData> xSorted;
    for (Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> >::ConstIterator xIter = xUnsorted.GetBegin(); xIter.IsIterating(); xIter.Next()) {

        BehaviourData xBD;
        xBD.m_uType = xIter.GetKey();
        xBD.m_uCount = xIter.GetData();
        if (Axon_System::GetBrains().GetSize() > 0) {


            for (Axon_System::BrainCollection::ConstIterator xBrainIter = Axon_System::GetBrains().GetBegin();
                 xBrainIter.IsIterating();
                 xBrainIter.Next()) {

                const Axon_Brain *pxBrain = xBrainIter.GetData();
                xBD.m_uSize = pxBrain->GetBehaviourSize(xBD.m_uType);
                if (xBD.m_uSize > 0) {

                    xBD.m_xName = pxBrain->GetBehaviourName(xBD.m_uType);
                    break;
                }
            }
        }
        else {


            const unsigned int *puSize = s_xBehaviourSizeTable.Find(xBD.m_uType);
            xBD.m_uSize = puSize ? *puSize : 0;
            const Asura_String *pxName = s_xBehaviourNameTable.Find(xBD.m_uType);
            xBD.m_xName = pxName ? *pxName : "*unknown*";
        }






        Asura_Collection_LinkedList<BehaviourData>::Iterator xInsertIter = Asura_CollectionHelper_Algorithms::LowerBound(xSorted.GetBegin(), xSorted.GetEnd(), xBD, CmpBDSizeLargeToSmall());
        xSorted.Insert(xInsertIter, xBD);
    }


    ASURA_OUTPUT_TO_DEBUGGER("Mempool contents (type, name, size, count):\n");
    for (Asura_Collection_LinkedList<BehaviourData>::ConstIterator xIter = xSorted.GetBegin(); xIter.IsIterating(); xIter.Next()) {


        ASURA_OUTPUT_TO_DEBUGGER("%u, %s, %u, %u\n", xIter.GetData().m_uType, xIter.GetData().m_xName.GetString(), xIter.GetData().m_uSize, xIter.GetData().m_uCount);
    }


    Asura_CommandConsole::Printf("Mempool contents (type, name, size, count):");
    for (Asura_Collection_LinkedList<BehaviourData>::ConstIterator xIter = xSorted.GetBegin(); xIter.IsIterating(); xIter.Next()) {


        Asura_CommandConsole::Printf("%u, %s, %u, %u", xIter.GetData().m_uType, xIter.GetData().m_xName.GetString(), xIter.GetData().m_uSize, xIter.GetData().m_uCount);
    }

}
// match: 0x01881DD0
void Axon_Brain::UpdateHeadDebugText(const float fTimeslice)
{

    unsigned int u = 0;
    while (u < m_uNumHeadDebugTextEntries) {

        m_axHeadDebugText[u].m_fLifetime -= fTimeslice;
        if (m_axHeadDebugText[u].m_fLifetime <= 0.0f) {


            for (unsigned int v = u; v < m_uNumHeadDebugTextEntries - 1; v++) {

                m_axHeadDebugText[v] = m_axHeadDebugText[v + 1];
            }
            m_uNumHeadDebugTextEntries--;
        }
        else {

            u++;
        }
    }
}

// match: 0x01881FC0
Asura_Navigation::NavigationFunctor *Axon_Brain::CreateNavigationFunctor(const int iNavigationFunctorType)
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctor(iNavigationFunctorType);
}
// match: 0x01882020
void Axon_Brain::DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxFunctor)
{
    Asura_AI_Navigation_System::GetInstance()->DestroyNavigationFunctor(pxFunctor);
}
// match: 0x01882080
const Axon_BehaviourParams_BTD_ModifyPathFind *Axon_Brain::GetModifyPathFindParams(const Axon_Behaviour &xThisBehaviour) const
{
    const Axon_Behaviour *pxParent = xThisBehaviour.GetParent();
    while (pxParent && !pxParent->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTD_MODIFY_PATH_FIND)) {

        pxParent = pxParent->GetParent();
    }

    if (pxParent) {


        const Axon_Behaviour_BTD_ModifyPathFind &xMPFBehaviour = *static_cast<const Axon_Behaviour_BTD_ModifyPathFind *>(pxParent);
        return static_cast<const Axon_BehaviourParams_BTD_ModifyPathFind *>(&xMPFBehaviour.GetParams());
    }

    return NULL;
}
// match: 0x01882150
float Axon_Brain::GetDesiredMovementSpeedFraction(const Axon_Behaviour &xThisBehaviour) const
{
    const Axon_Behaviour *pxParent = xThisBehaviour.GetParent();
    while (pxParent && !pxParent->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTD_SPEED)) {

        pxParent = pxParent->GetParent();
    }

    if (pxParent) {


        const Axon_Behaviour_BTD_Speed &xMPFBehaviour = *static_cast<const Axon_Behaviour_BTD_Speed *>(pxParent);
        return xMPFBehaviour.GetSpeed();
    }

    return 0.0f;
}
// match: 0x01882210
void Axon_Brain::RegisterGS2ActorBehaviour()
{
    ASURA_ASSERT(m_ucGS2ActorCount < UCHAR_MAX, "Attempting to register a GS2 actor behaviour, but we only allow 255 registrations at once. May be a registration mismatch somewhere.\n");
    if (m_ucGS2ActorCount < UCHAR_MAX) { m_ucGS2ActorCount++; }
}
// match: 0x01882320
void Axon_Brain::DeregisterGS2ActorBehaviour()
{
    ASURA_ASSERT(m_ucGS2ActorCount > 0, "Attempting to deregister a GS2 actor behaviour, but we have none registered.\n");
    if (m_ucGS2ActorCount > 0) { m_ucGS2ActorCount--; }
}
