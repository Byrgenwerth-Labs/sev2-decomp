#include "Entity/PhysicalObject/Asura_ServerEntity_Lift.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Locations/OrientedNode/LiftNode/Asura_ServerNode_LiftNode.h"
#include "Entity/Locations/Spline/LiftSpline/Asura_ServerNode_LiftSpline.h"
#include "Entity/StaticMessages/Lift/Asura_Message_Lift_Goto_Node.h"
#include "Entity/StaticMessages/Lift/Asura_Message_Lift_SetFlags.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics.h"

const unsigned int Asura_ServerEntity_Lift::uCHUNK_VERSION = 4;

// data: 0x01BA318C
Asura_Hashed_List<Asura_ServerEntity_Lift> Asura_ServerEntity_Lift::s_xList(5, false);




























// match: 0x00E2B2B0
Asura_ServerEntity_Lift::Asura_ServerEntity_Lift(unsigned short usClassification)
    : Asura_Entity_Server(usClassification, 999)
    , Asura_ServerEntity_PhysicalObject(usClassification, 999)
    , m_uLiftFlags(0)
    , m_fProgress(0.0f)
    , m_uSplineGuid(999)
    , m_uGotoNodeGuid(999)
    , m_uStartSoundEventHash(0)
    , m_uStopSoundEventHash(0)
{
    s_xList.AddToList(this, true);
    m_pxDynamicObject = Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
    m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());
}


// match: 0x00E2BC10
Asura_ServerEntity_Lift::~Asura_ServerEntity_Lift()
{
    BlockLiftNodeLinks(false);
    s_xList.RemoveFromList(this);
}
// match: 0x00E2BCE0
void Asura_ServerEntity_Lift::SetRunning(const bool bRunning)
{
    const bool bIsRunning = m_bRunning;
    if (bIsRunning != bRunning) {
        if (bRunning) {
            m_bSendStartSound = true;
        } else {
            m_bSendStopSound = true;
        }
        if (IsEntityActive()) {
            RequestClientUpdate();
        }
    }
    if (bRunning) {
        BlockLiftNodeLinks(false);
    }
    if (bRunning && !m_bRunning) {
        m_bJustStarted = true;
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONSTARTED);
    } else if (!bRunning && m_bRunning) {
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONSTOPPED);
    }
    m_bRunning = bRunning;
}
























// match: 0x00E2BE90
void Asura_ServerEntity_Lift::SetReversing(bool bReversing)
{
    if (static_cast<bool>(m_bReversing) != bReversing) {
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONREVERSED);
    }
    m_bReversing = bReversing;
}

// match: 0x00E2BF30
bool Asura_ServerEntity_Lift::HandleMessage(const Asura_Message *pxMessage)
{
    if (!pxMessage)
        return false;

    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_LIFT_START: {
        SetRunning(true);
        return true;
    }
    case ASURA_MSG_LIFT_STOP: {
        SetRunning(false);
        return true;
    }
    case ASURA_MSG_LIFT_REVERSE: {
        SetReversing(!GetReversing());
        return true;
    }
    case ASURA_MSG_LIFT_GOTO_NODE: {










        ASURA_ASSERT(pxMessage->GetData(), "message has no data");
        if (pxMessage->GetData()) {
            const Asura_Message_Lift_Goto_Node *pxLiftMessage = static_cast<const Asura_Message_Lift_Goto_Node *>(pxMessage->GetData());
            if (pxLiftMessage->GetTeleportToNode()) {
                TeleportToNode(pxLiftMessage->GetNodeGuid());
            } else {
                GotoNode(pxLiftMessage->GetNodeGuid());
            }
        }
        return true;
    }
    case ASURA_MSG_LIFT_SETFLAGS: {






        ASURA_ASSERT(pxMessage->GetData(), "message has no data");
        if (pxMessage->GetData()) {
            const Asura_Message_Lift_SetFlags *pxLiftMessage = static_cast<const Asura_Message_Lift_SetFlags *>(pxMessage->GetData());
            HandleLiftFlagsMessage(pxLiftMessage);
        }
        return true;
    }
    default:
        break;
    }
    return false;
}

// match: 0x00E2C2B0
void Asura_ServerEntity_Lift::HandleLiftFlagsMessage(const Asura_Message_Lift_SetFlags *pxLiftMessage)
{
    if (pxLiftMessage->GetAutoReverseOff()) {
        SetAutoReverse(false);
    } else if (pxLiftMessage->GetAutoReverseOn()) {
        SetAutoReverse(true);
    }
    if (pxLiftMessage->GetPauseOnCollideOff()) {
        SetPauseOnCollide(false);
    } else if (pxLiftMessage->GetPauseOnCollideOn()) {
        SetPauseOnCollide(true);
    }
    if (pxLiftMessage->GetCollideEnvOff()) {
        SetCollideEnv(false);
    } else if (pxLiftMessage->GetCollideEnvOn()) {
        SetCollideEnv(true);
    }
    if (pxLiftMessage->GetCollideStaticOff()) {
        SetCollideStatic(false);
    } else if (pxLiftMessage->GetCollideStaticOn()) {
        SetCollideStatic(true);
    }
    if (pxLiftMessage->GetCollideDynamicOff()) {
        SetCollideDynamic(false);
    } else if (pxLiftMessage->GetCollideDynamicOn()) {
        SetCollideDynamic(true);
    }
}















// match: 0x00E2C930
void Asura_ServerEntity_Lift::Update()
{
    if (m_bRunning) {
        float fTimeSlice = Asura_Timers::GetGameTimeSlice();
        Asura_Vector_3 xPos(GetPosition());
        Asura_Matrix_3x3 xOri(GetOrientation());
        bool bReverse = m_bReversing;
        unsigned int uSpline = m_uSplineGuid;
        float fProgress = m_fProgress;
        Asura_ServerNode_LiftNode *pxNodeArrivedAt = NULL;
        bool bFinished = UpdateLift(uSpline, fProgress, bReverse, m_bAutoReverse, xPos, xOri, m_uGotoNodeGuid, pxNodeArrivedAt, m_bJustStarted);
        m_bJustStarted = false;
        bool bCollided = false;
        if (m_bCollideEnv || m_bCollideDynamic || m_bCollideStatic) {
            if (GetCollisionObject()) {
                if (m_bCollideEnv) {
                    bCollided = !Asura_Physics_System::CanPlaceObjectAt(xPos, xOri, *GetCollisionObject(), 4, GetPhysicsObjectHandle(), 0xFFFF, m_bCollideStatic, m_bCollideDynamic);
                } else {
                    if (m_bCollideDynamic || m_bCollideStatic) {
                        Asura_AMatrix3x3 xOrient;
                        xOrient.FromMat3(xOri);
                        Asura_OBB xOBB(GetCollisionObject()->GetBoundingBox(), Asura_AVector3(xPos), xOrient);
                        Asura_Bounding_Box xEnclosingBB;
                        xOBB.CalculateEnclosingAABB(xEnclosingBB);
                        Asura_Physics_Broadphase_Query xQuery;
                        xQuery.MakeQuery(xEnclosingBB, m_bCollideStatic, m_bCollideDynamic, m_bCollideDynamic, m_bCollideDynamic);
                        const Asura_Physics_Broadphase_Entry *pxCurrentEntry = xQuery.GetFirstEntry();
                        while (pxCurrentEntry) {
                            bCollided |= IsInstanceBlockingMovement(pxCurrentEntry->GetInstance(), xPos, xOri);
                            pxCurrentEntry = pxCurrentEntry->GetNextEntry();
                            if (bCollided) {
                                break;
                            }
                        }
                    }
                }
            } else {






















                ASURA_ASSERT(0, "no collision object");
            }
        }
        if (bCollided) {
            bFinished = false;
            if (!m_bPauseOnCollide) {
                if (m_bAutoReverse) {
                    SetReversing(!m_bReversing);
                } else {
                    bFinished = true;
                }
            }
        } else {
            if (fTimeSlice > 0.0f) {
                const Asura_ServerNode_LiftSpline *pxStartSpline = Asura_ServerNode_LiftSpline::FindEntity(m_uSplineGuid);
                const Asura_ServerNode_LiftSpline *pxEndSpline = Asura_ServerNode_LiftSpline::FindEntity(uSpline);
                TriggerMessagesFromMovement(pxStartSpline, m_fProgress, m_bReversing, pxEndSpline, fProgress, bReverse, bFinished);
            }
            SetReversing(bReverse);
            m_uSplineGuid = uSpline;
            m_fProgress = fProgress;
            SetPosition(xPos);
            SetOrientation(xOri);
        }
        if (bFinished) {
            m_uGotoNodeGuid = 999;
            SetRunning(false);
            if (pxNodeArrivedAt && pxNodeArrivedAt->GetBlockWhenOccupied()) {
                BlockLiftNodeLinks(true);
            }
        }
    }
}



















// match: 0x00E2D830
void Asura_ServerEntity_Lift::TriggerMessagesFromMovement(const Asura_ServerNode_LiftSpline *pxStartSpline, float fStartProgress, bool bStartReversed, const Asura_ServerNode_LiftSpline *pxEndSpline, float fEndProgress, bool bEndReversed, const bool bFinished)
{
    if (!pxStartSpline) {
        return;
    }
    if (!pxEndSpline) {
        return;
    }
    const Asura_ServerNode_LiftSpline *pxSpline = pxStartSpline;
    float fProgress = fStartProgress;
    bool bReversed = bStartReversed;
    while (true) {
        bool bDone = false;
        float fDestProgress;
        if (bReversed == bEndReversed && pxSpline == pxEndSpline) {
            fDestProgress = fEndProgress;
            bDone = true;
        } else {
            fDestProgress = bReversed ? 0.0f : 1.0f;
        }
        if (fProgress != fDestProgress) {
            if (bReversed) {
                if (fProgress >= 1.0f && fDestProgress < 1.0f) {
                    Asura_ServerNode_LiftNode *pxNode = Asura_ServerNode_LiftNode::FindEntity(pxSpline->GetTargetGuid());
                    if (pxNode) {
                        pxNode->SendOnDepartureMessages();
                    }
                    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDEPARTEDFROM);
                }
                unsigned int uNumSplineEvents = pxSpline->GetNumSplineEvents();
                if (uNumSplineEvents) {
                    float fStartDist = pxSpline->GetTotalLength() * fProgress;
                    float fEndDist = pxSpline->GetTotalLength() * fDestProgress;
                    for (int i = uNumSplineEvents - 1; i >= 0; --i) {
                        if (!pxSpline->GetSplineEventFlag_TriggerWhenReversed(i)) {
                            continue;
                        }
                        float fEventDist = pxSpline->GetSplineEventDistance(i);
                        if ((fEventDist < fStartDist && fEventDist >= fEndDist) || (fStartDist == fEventDist && fProgress == 1.0f)) {
                            pxSpline->SendMessagesForSplineEvent(i);
                        }
                    }
                }
                if (fProgress > 0.0f && fDestProgress <= 0.0f) {
                    Asura_ServerNode_LiftNode *pxNode = Asura_ServerNode_LiftNode::FindEntity(pxSpline->GetSourceGuid());
                    if (pxNode) {
                        pxNode->SendOnArrivalMessages(bFinished);
                    }
                    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONARRIVEDAT);
                }
            } else {
                if (fProgress <= 0.0f && fDestProgress > 0.0f) {
                    Asura_ServerNode_LiftNode *pxNode = Asura_ServerNode_LiftNode::FindEntity(pxSpline->GetSourceGuid());
                    if (pxNode) {
                        pxNode->SendOnDepartureMessages();
                    }
                    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDEPARTEDFROM);
                }
                unsigned int uNumSplineEvents = pxSpline->GetNumSplineEvents();
                if (uNumSplineEvents) {
                    float fStartDist = pxSpline->GetTotalLength() * fProgress;
                    float fEndDist = pxSpline->GetTotalLength() * fDestProgress;
                    for (unsigned int i = 0; i < uNumSplineEvents; ++i) {
                        if (pxSpline->GetSplineEventFlag_TriggerWhenReversed(i)) {
                            continue;
                        }
                        float fEventDist = pxSpline->GetSplineEventDistance(i);
                        if ((fEventDist > fStartDist && fEventDist <= fEndDist) || (fStartDist == fEventDist && fProgress == 0.0f)) {
                            pxSpline->SendMessagesForSplineEvent(i);
                        }
                    }
                }
                if (fProgress < 1.0f && fDestProgress >= 1.0f) {
                    Asura_ServerNode_LiftNode *pxNode = Asura_ServerNode_LiftNode::FindEntity(pxSpline->GetTargetGuid());
                    if (pxNode) {
                        pxNode->SendOnArrivalMessages(bFinished);
                    }
                    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONARRIVEDAT);
                }
            }
        }
        if (bDone) {
            return;
        }
        const Asura_ServerNode_LiftNode *pxNode = Asura_ServerNode_LiftNode::FindEntity(bReversed ? pxSpline->GetSourceGuid() : pxSpline->GetTargetGuid());
        const Asura_ServerNode_LiftSpline *pxNextSpline = GetSplineFromNode(pxNode, bReversed);
        if (pxNextSpline) {
            pxSpline = pxNextSpline;
            fProgress = bReversed ? 1.0f : 0.0f;
        } else {
            bReversed = !bReversed;
            fProgress = bReversed ? 1.0f : 0.0f;
        }
    }
}













































// match: 0x00E2DF50
bool Asura_ServerEntity_Lift::UpdateLift(unsigned int &uSpline, float &fProgress, bool &bReverse, const bool bAutoReverse, Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, const unsigned int uGotoNodeGuid, Asura_ServerNode_LiftNode *&pxNodeArrivedAt, const bool bJustStarted)
{
    const Asura_ServerNode_LiftSpline *pxSpline = Asura_ServerNode_LiftSpline::FindEntity(uSpline);
    if (!pxSpline) {
        return true;
    }
    float fSplineTime = pxSpline->GetTotalLinkTime();
    float fTimeSlice = Asura_Timers::GetGameTimeSlice();
    bool bFinished = false;
    while (fTimeSlice > 0.0f && !bFinished) {
        bool bOverflowed = false;
        fProgress += bReverse ? (-fTimeSlice / fSplineTime) : (fTimeSlice / fSplineTime);
        if (fProgress < 0.0f) {
            fTimeSlice = -fProgress * fSplineTime;
            fProgress = 0.0f;
            bOverflowed = true;
        } else if (fProgress > 1.0f) {
            fTimeSlice = (fProgress - 1.0f) * fSplineTime;
            fProgress = 1.0f;
            bOverflowed = true;
        } else {
            fTimeSlice = 0.0f;
        }
        if (bOverflowed) {
            pxNodeArrivedAt = Asura_ServerNode_LiftNode::FindEntity(bReverse ? pxSpline->GetSourceGuid() : pxSpline->GetTargetGuid());
            if (pxNodeArrivedAt) {
                if (pxNodeArrivedAt->GetStopHere() && !bJustStarted) {
                    bFinished = true;
                }
                if (uGotoNodeGuid == pxNodeArrivedAt->GetGuid()) {
                    bFinished = true;
                }
                if (!bFinished) {
                    bool bFoundNext = false;
                    const Asura_ServerNode_LiftSpline *pxNextSpline = GetSplineFromNode(pxNodeArrivedAt, bReverse);
                    if (pxNextSpline) {
                        pxSpline = pxNextSpline;
                        fSplineTime = pxSpline->GetTotalLinkTime();
                        fProgress += bReverse ? 1.0f : -1.0f;
                        uSpline = pxSpline->GetGuid();
                        bFoundNext = true;
                    }
                    if (!bFoundNext) {
                        if (bAutoReverse) {
                            bReverse = !bReverse;
                        } else {
                            bFinished = true;
                        }
                    }
                }
            } else {
                bFinished = true;
            }
        }
    }
    Asura_Quat xOriQuat;
    xOriQuat.FromMatrix(xOri);
    pxSpline->GetPositionFromTime(fProgress * fSplineTime, xPos, &xOriQuat);
    xOriQuat.ToMatrix(xOri);
    return bFinished;
}





































// match: 0x00E2E420
const Asura_ServerNode_LiftSpline *Asura_ServerEntity_Lift::GetSplineFromNode(const Asura_ServerNode_LiftNode *pxNodeArrivedAt, const bool bReverse)
{
    if (!pxNodeArrivedAt) {

        ASURA_ASSERT(0, "no node to find from");
        return NULL;
    }
    const Asura_ServerNode_LiftSpline *pxSpline = NULL;
    if (bReverse) {
        for (Asura_Hashed_List_ConstIt<Asura_ServerNode_LiftSpline> xIt(Asura_ServerNode_LiftSpline::GetList(), true); !xIt.Done() && !pxSpline; xIt.Next()) {
            const Asura_ServerNode_LiftSpline *pxSearchSpline = xIt.GetCurrent();
            if (!pxSearchSpline || !pxSearchSpline->IsEntityActive()) {
                continue;
            }
            if (pxSearchSpline->GetTargetGuid() == pxNodeArrivedAt->GetGuid()) {
                pxSpline = pxSearchSpline;
            }
        }
    } else {
        for (unsigned int u = 0; u < pxNodeArrivedAt->GetNumberLinks() && !pxSpline; ++u) {
            const Asura_ServerNode_LiftSpline *pxNextSpline = Asura_ServerNode_LiftSpline::FindEntity(pxNodeArrivedAt->GetLink(u));
            if (!pxNextSpline || !pxNextSpline->IsEntityActive()) {
                continue;
            }
            pxSpline = pxNextSpline;
        }
    }
    return pxSpline;
}









// match: 0x00E2E6C0
void Asura_ServerEntity_Lift::TeleportToNode(unsigned int uGuid)
{
    const Asura_ServerNode_LiftNode *pxNode = Asura_ServerNode_LiftNode::FindEntity(uGuid);
    if (pxNode) {
        const Asura_ServerNode_LiftSpline *pxNextSpline = GetSplineFromNode(pxNode, m_bReversing);
        if (pxNextSpline) {
            m_uSplineGuid = pxNextSpline->GetGuid();
            float fSplineTime = pxNextSpline->GetTotalLinkTime();
            m_fProgress = m_bReversing ? 1.0f : 0.0f;
            Asura_Vector_3 xPos;
            Asura_Matrix_3x3 xOri;
            Asura_Quat xOriQuat;
            pxNextSpline->GetPositionFromTime(m_fProgress * fSplineTime, xPos, &xOriQuat);
            xOriQuat.ToMatrix(xOri);
            TeleportTo(xPos, xOri, true);
            m_uGotoNodeGuid = 999;
        } else {
            const Asura_ServerNode_LiftSpline *pxPreviousSpline = GetSplineFromNode(pxNode, !m_bReversing);
            if (pxPreviousSpline) {
                m_uSplineGuid = pxPreviousSpline->GetGuid();
                float fSplineTime = pxPreviousSpline->GetTotalLinkTime();
                m_fProgress = m_bReversing ? 0.0f : 1.0f;
                Asura_Vector_3 xPos;
                Asura_Matrix_3x3 xOri;
                Asura_Quat xOriQuat;
                pxPreviousSpline->GetPositionFromTime(m_fProgress * fSplineTime, xPos, &xOriQuat);
                xOriQuat.ToMatrix(xOri);
                TeleportTo(xPos, xOri, true);
                m_uGotoNodeGuid = 999;
            }
        }
    }
}











// match: 0x00E2EAC0
void Asura_ServerEntity_Lift::GotoNode(unsigned int uGuid)
{
    m_uGotoNodeGuid = uGuid;
    if (m_uSplineGuid != 999) {
        Asura_ServerNode_LiftSpline *pxCurrentSpline = Asura_ServerNode_LiftSpline::FindEntity(m_uSplineGuid);



        ASURA_ASSERTF(pxCurrentSpline, "Failed to find current spline for lift '%d'", GetGuid());
        if (pxCurrentSpline) {
            if (pxCurrentSpline->GetSourceGuid() == uGuid) {
                if (m_fProgress <= 0.0f) {
                    SetRunning(false);
                } else {
                    SetRunning(true);
                    SetReversing(true);
                }
                return;
            }
            if (pxCurrentSpline->GetTargetGuid() == uGuid) {
                if (m_fProgress >= 1.0f) {
                    SetRunning(false);
                } else {
                    SetRunning(true);
                    SetReversing(false);
                }
                return;
            }
            const Asura_ServerNode_LiftSpline *pxSearchSpline = pxCurrentSpline;
            while (pxSearchSpline) {
                if (pxSearchSpline->GetTargetGuid() == uGuid) {
                    SetRunning(true);
                    SetReversing(false);
                    return;
                }
                pxSearchSpline = GetNextSpline(pxSearchSpline, true);
            }
            pxSearchSpline = pxCurrentSpline;
            while (pxSearchSpline) {
                if (pxSearchSpline->GetSourceGuid() == uGuid) {
                    SetRunning(true);
                    SetReversing(true);
                    return;
                }
                pxSearchSpline = GetNextSpline(pxSearchSpline, false);
            }
        }
    }
























    ASURA_ASSERTF(false, "Lift unable to goto node (GUID %d)", uGuid);
}













// match: 0x00E2EDB0
const Asura_ServerNode_LiftSpline *Asura_ServerEntity_Lift::GetNextSpline(const Asura_ServerNode_LiftSpline *pxSpline, bool bForwards)
{
    for (Asura_Hashed_List_ConstIt<Asura_ServerNode_LiftSpline> xIt(Asura_ServerNode_LiftSpline::GetList(), true); !xIt.Done(); xIt.Next()) {
        const Asura_ServerNode_LiftSpline *pxSearchSpline = xIt.GetCurrent();
        if (pxSearchSpline) {
            if (bForwards) {
                if (pxSearchSpline->GetSourceGuid() == pxSpline->GetTargetGuid() && pxSearchSpline->IsEntityActive()) {
                    return pxSearchSpline;
                }
            } else {
                if (pxSearchSpline->GetTargetGuid() == pxSpline->GetSourceGuid() && pxSearchSpline->IsEntityActive()) {
                    return pxSearchSpline;
                }
            }
        }
    }
    return NULL;
}









// match: 0x00E2EF40
void Asura_ServerEntity_Lift::BlockLiftNodeLinks(const bool bBlock)
{
    if (bBlock) {
        Asura_ServerEntity_PhysicalObject::InitialiseWaypointLinkBlockCalculations();
        SetBlockWaypointLinksFlag(true);
        CalculateWaypointLinkBlocks();
        SetBlockWaypointLinksFlag(false);
        Asura_ServerEntity_PhysicalObject::ShutdownWaypointLinkBlockCalculations();
        BlockLinks(true);
    } else {
        BlockLinks(false);
    }
}



// match: 0x00E2F050
void Asura_ServerEntity_Lift::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCHUNK_VERSION;
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftFlags);
    xFlagsBitfield.Add(m_bOldActive, 1);
    xFlagsBitfield.Add(m_bReversing, 1);
    xFlagsBitfield.Add(m_bAutoReverse, 1);
    xFlagsBitfield.Add(m_bPauseOnCollide, 1);
    xFlagsBitfield.Add(m_bCollideEnv, 1);
    xFlagsBitfield.Add(m_bCollideStatic, 1);
    xFlagsBitfield.Add(m_bCollideDynamic, 1);
    xFlagsBitfield.Add(m_bRunning, 1);
    xFlagsBitfield.Add(m_bJustStarted, 1);
    xFlagsBitfield.Add(m_bSendStartSound, 1);
    xFlagsBitfield.Add(m_bSendStopSound, 1);
    xFlagsBitfield.Add(m_bAtNode, 1);
    xStream << xFlagsBitfield;
    xStream << m_fProgress;
    xStream << m_uSplineGuid;
    xStream << m_uGotoNodeGuid;
    const int iCollisionProxy = GetCollisionProxy();
    xStream << iCollisionProxy;
    xStream << m_uStartSoundEventHash;
    xStream << m_uStopSoundEventHash;
}

// match: 0x00E2F2F0
void Asura_ServerEntity_Lift::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion == 4) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftFlags);
        xStream >> xFlagsBitfield;
        xStream >> m_fProgress;
        xStream >> m_uSplineGuid;
        xStream >> m_uGotoNodeGuid;
        int iCollisionProxy;
        xStream >> iCollisionProxy;
        SetCollisionProxy(static_cast<Asura_Physics_Object::COLLISION_PROXY>(iCollisionProxy));
        xStream >> m_uStartSoundEventHash;
        xStream >> m_uStopSoundEventHash;
    } else if (uVersion == 3) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftFlags);
        xStream >> xFlagsBitfield;
        SetStatusFromLoad(Status(m_bOldActive, false));
        m_bOldActive = false;
        xStream >> m_fProgress;
        xStream >> m_uSplineGuid;
        xStream >> m_uGotoNodeGuid;
        int iCollisionProxy;
        xStream >> iCollisionProxy;
        SetCollisionProxy(static_cast<Asura_Physics_Object::COLLISION_PROXY>(iCollisionProxy));
        xStream >> m_uStartSoundEventHash;
        xStream >> m_uStopSoundEventHash;
    } else if (uVersion == 2) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftFlags);
        xStream >> xFlagsBitfield;
        xStream >> m_fProgress;
        xStream >> m_uSplineGuid;
        xStream >> m_uGotoNodeGuid;
        int iCollisionProxy;
        xStream >> iCollisionProxy;
        SetCollisionProxy(static_cast<Asura_Physics_Object::COLLISION_PROXY>(iCollisionProxy));
    } else {






























        ASURA_ASSERTF(false, "Asura_ServerEntity_Lift::ReadFromChunkStream - unsupported chunk version (%u)", uVersion);
    }
    if (m_bRunning) {
        m_bSendStartSound = true;
    }
}


// match: 0x00E2F7C0
void Asura_ServerEntity_Lift::MakeClientUpdateMessage()
{
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Asura_Message_PhysicalObject_ClientUpdate), GetClassification(), NULL);
    if (!pxMsg) {
        return;
    }
    Asura_Message_PhysicalObject_ClientUpdate *pxMsgData = static_cast<Asura_Message_PhysicalObject_ClientUpdate *>(pxMsg->GetData());
    pxMsgData->FillPhysical(this);
    Send(pxMsg, 2u);
    if (m_bSendStartSound) {
        if (m_uStartSoundEventHash != 0) {
            Asura_Message *pxStartMsg = Asura_Network::CreateMessage(ASURA_MSG_PLAYSOUNDEVENT, sizeof(Asura_MsgData_PlaySoundEvent), 0, NULL);
            if (pxStartMsg) {
                Asura_MsgData_PlaySoundEvent *const pxSoundEventMsgData = static_cast<Asura_MsgData_PlaySoundEvent *>(pxStartMsg->GetData());
                pxSoundEventMsgData->m_uSoundEventHash = m_uStartSoundEventHash;
                Send(pxStartMsg, 2u);
            }
        }
        m_bSendStartSound = false;
    }
    if (m_bSendStopSound) {
        Asura_Message *pxStopMsg = Asura_Network::CreateMessage(ASURA_MSG_PLAYSOUNDEVENT, sizeof(Asura_MsgData_PlaySoundEvent), 0, NULL);
        if (pxStopMsg) {
            Asura_MsgData_PlaySoundEvent *const pxSoundEventMsgData = static_cast<Asura_MsgData_PlaySoundEvent *>(pxStopMsg->GetData());
            pxSoundEventMsgData->m_uSoundEventHash = m_uStopSoundEventHash;
            Send(pxStopMsg, 2u);
        }
        m_bSendStopSound = false;
    }
}










// match: 0x00E2FDD0
void Asura_ServerEntity_Lift::PostLoadInitialise()
{
    Asura_ServerEntity_PhysicalObject::PostLoadInitialise();
    if (m_pxDynamicObject) {
        m_pxDynamicObject->SetUseAsRestFrame(true);
    }
    if (m_bAtNode) {
        const Asura_ServerNode_LiftSpline *pxSpline = Asura_ServerNode_LiftSpline::FindEntity(GetSplineGuid());
        if (pxSpline) {
            const Asura_ServerNode_LiftNode *pxNode = Asura_ServerNode_LiftNode::FindEntity(GetProgress() < 1e-6f ? pxSpline->GetSourceGuid() : pxSpline->GetTargetGuid());
            if (pxNode && pxNode->GetBlockWhenOccupied()) {
                BlockLiftNodeLinks(true);
            }
        }
    }
}







// match: 0x00E2FFB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_ServerEntity_Lift::IsInstanceBlockingMovement(const Asura_Physics_RigidBodyInstance *pxInstance, const Asura_Vector_3 &xLiftPos, const Asura_Matrix_3x3 &xLiftOri) const
{
    if (!m_pxDynamicObject || !pxInstance) {
        return false;
    }
    if (pxInstance->GetHandleToIgnore() == m_pxDynamicObject->GetHandle() || m_pxDynamicObject->GetHandleToIgnore() == pxInstance->GetHandle()) {
        return false;
    }
    if (pxInstance->HasMatchingRestFrame(m_pxDynamicObject->GetOwnedRestFrame())) {
        return false;
    }
    Asura_AVector3 xAVectorLiftPos(xLiftPos);
    Asura_OBB xLiftOBB(GetCollisionObject()->GetBoundingBox(), xAVectorLiftPos, Asura_AMatrix3x3(xLiftOri));
    Asura_OBB xInstanceOBB(pxInstance->GetHalfExtents(), pxInstance->GetCollisionMeshCentre(), pxInstance->GetOrientation());
    if (xInstanceOBB.Intersects(xLiftOBB)) {
        Asura_AVector3 xTravel = xAVectorLiftPos - Asura_AVector3(GetPosition());
        if (xTravel.ApproximatelyEquals(Asura_Maths::ZeroAVector3, 1e-6f)) {
            return true;
        }
        Asura_AVector3 xOffset = xAVectorLiftPos - pxInstance->GetCollisionMeshCentre();
        pxInstance->GetOrientation().ApplyTranspose(xOffset);
        Asura_Vector_3 xVectorOffset(xOffset);
        Asura_Bounding_Box xUnrotatedBox;
        xUnrotatedBox.Reset();
        Asura_Vector_3 xHalfExtents(pxInstance->GetHalfExtents());
        xUnrotatedBox.Set(xHalfExtents);
        xUnrotatedBox.Set(-xHalfExtents);
        Asura_Vector_3 xResult;
        xUnrotatedBox.CalcMinVectorIntoBox(xVectorOffset, xResult);
        xOffset = xResult;
        xOffset = xOffset * pxInstance->GetOrientation();
        if (xTravel * xOffset > 0.0f) {
            return true;
        }
    }
    return false;
}
