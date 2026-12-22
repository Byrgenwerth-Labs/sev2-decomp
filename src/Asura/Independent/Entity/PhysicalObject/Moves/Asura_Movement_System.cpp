#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"

#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_MemPool.h"
#include "Core/Asura_Timers.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Player.h"

// data: 0x01BA32F5
bool Asura_Movement_System::s_bUseDeferredUpdate = false;
// data: 0x01BA32F6
bool Asura_Movement_System::s_bRunningDeferredUpdate = false;
// data: 0x01BA3304
Asura_TemplateHashTree<Asura_Movement_System *> Asura_Movement_System::s_xDeferredUpdateTree;

















// match: 0x00E50EA0
// Asura_Msg_Move::SetIgnoredByOwner
void Asura_Msg_Move::SetIgnoredByOwner(const bool bInput)
{
    if (bInput) {
        m_usAsuraFlags |= ASURA_MSG_MOVE_FLAG_IGNOREDBYOWNER;
    } else {
        m_usAsuraFlags &= ~ASURA_MSG_MOVE_FLAG_IGNOREDBYOWNER;
    }
}


// match: 0x00E50F10
// Asura_Msg_Move::SetForceAbort
void Asura_Msg_Move::SetForceAbort(const bool bInput)
{
    if (bInput) {
        m_usAsuraFlags |= ASURA_MSG_MOVE_START_FLAG_FORCEABORT;
    } else {
        m_usAsuraFlags &= ~ASURA_MSG_MOVE_START_FLAG_FORCEABORT;
    }
}


// match: 0x00E50F80
// Asura_Msg_Move::WriteToChunkStream
void Asura_Msg_Move::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_uID;
    xStream << m_usAsuraFlags;
    xStream << m_usProjectFlags;
}


// match: 0x00E51010
// Asura_Msg_Move::ReadFromChunkStream
void Asura_Msg_Move::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;
    xStream >> uVersion;

    ASURA_ASSERT((uVersion <= uCURRENT_CHUNK_VERSION), "ReadFromChunkVersion() - invalid chunk version.");
    xStream >> m_uID;
    xStream >> m_usAsuraFlags;
    xStream >> m_usProjectFlags;
}


// match: 0x00E51140
// Asura_Msg_Move::GetSizeOfChunkData
unsigned int Asura_Msg_Move::GetSizeOfChunkData() const
{
    unsigned int uSize = 0u;
    uSize += sizeof(uCURRENT_CHUNK_VERSION);
    uSize += sizeof(m_uID);
    uSize += sizeof(m_usAsuraFlags);
    uSize += sizeof(m_usProjectFlags);
    return uSize;
}










// match: 0x00E511B0
// Asura_Movement_System::Asura_Movement_System
Asura_Movement_System::Asura_Movement_System(Asura_ClientEntity_PhysicalObject &xOwner)
    : m_xOwner(xOwner),
      m_uOwnerGuid(xOwner.GetGuid()),
      m_pxPendingMoveMessage(NULL),
      m_pxCurrentMove(NULL),
      m_xCurrentMovePosition(Asura_Maths::ZeroVector3),
      m_xCurrentMoveVelocity(Asura_Maths::ZeroVector3),
      m_xCurrentMoveOrientation(Asura_Maths::IdentityQuat),
      m_xInitialMovePosition(Asura_Maths::ZeroVector3),
      m_xInitialMoveVelocity(Asura_Maths::ZeroVector3),
      m_xInitialMoveOrientation(Asura_Maths::IdentityQuat),
      m_xPreviousMovePosition(Asura_Maths::ZeroAVector3),
      m_xPreviousMoveOrientation(Asura_Maths::IdentityQuat),
      m_xLSMOInitialPosition(Asura_Maths::ZeroAVector3),
      m_xLSMOInitialOrientation(Asura_Maths::IdentityQuat),
      m_xLSMOPreviousPosition(Asura_Maths::ZeroAVector3),
      m_xLSMOPreviousOrientation(Asura_Maths::IdentityQuat),
      m_xLSMOCurrentPosition(Asura_Maths::ZeroAVector3),
      m_xLSMOCurrentOrientation(Asura_Maths::IdentityQuat),
      m_xLSMOFinalPosition(Asura_Maths::ZeroAVector3),
      m_xLSMOFinalOrientation(Asura_Maths::IdentityQuat),
      m_fStationaryTimer(0.0f),
      m_uFirstMoveInChain(0u),
      m_uFlags(0u)
{
}

// match: 0x00E51670
static void Traverse_DeleteAllMoves(unsigned int uMoveHashID, Asura_Move **ppxMoveNode)
{
    if (ppxMoveNode != NULL && *ppxMoveNode != NULL) {
        delete *ppxMoveNode;
        *ppxMoveNode = NULL;
    }
}


// match: 0x00E51730
// Asura_Movement_System::~Asura_Movement_System
Asura_Movement_System::~Asura_Movement_System()
{
    m_xMasterMoveTree.Traverse(Traverse_DeleteAllMoves);
    if (m_pxPendingMoveMessage != NULL) {
        Asura_Network::DestroyMessage(m_pxPendingMoveMessage);
        m_pxPendingMoveMessage = NULL;
    }
    s_xDeferredUpdateTree.DeleteNodeByHash(GetOwnerGuid());
}












// match: 0x00E51850
// Asura_Movement_System::Update
void Asura_Movement_System::Update()
{
    if (s_bUseDeferredUpdate && !s_bRunningDeferredUpdate) {
        s_xDeferredUpdateTree.AddNode(GetOwnerGuid(), this);
        return;
    }
    const Asura_Move *pxActiveMove = m_pxCurrentMove;
    if (m_xOwner.CanCurrentlyUseMoves()) {
        m_bUpdatingCurrentMove = true;
        while (m_bUpdatingCurrentMove) {
            const Asura_Move *pxOldMove = m_pxCurrentMove;
            m_pxCurrentMove = m_pxCurrentMove != NULL ? m_pxCurrentMove->Update() : NULL;
            m_bUpdatingCurrentMove = false;
            if (m_pxPendingMoveMessage != NULL) {
                HandleMessage(m_pxPendingMoveMessage);
                Asura_Network::DestroyMessage(m_pxPendingMoveMessage);
                m_pxPendingMoveMessage = NULL;
            }
            if (m_pxCurrentMove != NULL) {
                m_bUpdatingCurrentMove = pxOldMove != m_pxCurrentMove;
            } else {
                Asura_Move *pxMoveToStart = NULL;
                Asura_List_It<Asura_Move> xIt(&m_xInitialMoveList);
                for (; !xIt.Done(); xIt.Next()) {
                    Asura_Move *pxMove = xIt.GetCurrent();
                    if (pxMove != pxOldMove && !pxMove->StartedThisFrame() && pxMove->ShouldStart()) {
                        pxMoveToStart = pxMove;
                        break;
                    }
                }
                if (pxMoveToStart != NULL) {
                    m_bUpdatingCurrentMove = StartMove(*pxMoveToStart, NULL);
                }
            }
        }
    } else {
        if (m_pxCurrentMove != NULL) {
            m_pxCurrentMove->Abort();
            m_pxCurrentMove = NULL;
        }
        if (m_pxPendingMoveMessage != NULL) {
            Asura_Network::DestroyMessage(m_pxPendingMoveMessage);
            m_pxPendingMoveMessage = NULL;
        }
    }
    if (pxActiveMove != NULL && m_pxCurrentMove == NULL) {
        SendChainCompleteMessage(pxActiveMove->GetHash());
    }
}









































// match: 0x00E51C80
// Asura_Movement_System::Render
void Asura_Movement_System::Render() const
{
    if (m_pxCurrentMove != NULL) {
        m_pxCurrentMove->Render();
    }
}









// match: 0x00E51D00
// Asura_Movement_System::HandleMessage
bool Asura_Movement_System::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 186:
    case 187:
        {
            const Asura_Msg_Move *pxData = static_cast<const Asura_Msg_Move *>(pxMessage->GetData());
            if (pxData != NULL && pxData->GetIgnoredByOwner()) {
                const unsigned int uGuid = pxMessage->GetFromGuid();
                if (IsControlledByLocalPlayer(uGuid)) {
                    return true;
                } else if (!IsControlledByAnyPlayer(uGuid)) {
                    if (Asura_Network::IsServer())
                        return true;
                }
            }
        }
        break;
    default:
        return false;
    }

    if (m_bUpdatingCurrentMove) {


















        ASURA_ASSERT(!m_pxPendingMoveMessage, "Already have a move message pending. Currently pending message will be lost.");
        if (m_pxPendingMoveMessage != NULL) {
            Asura_Network::DestroyMessage(m_pxPendingMoveMessage);
            m_pxPendingMoveMessage = NULL;
        }
        m_pxPendingMoveMessage = Asura_Network::DuplicateMessage(pxMessage, false);
        return true;
    } else {
        switch (pxMessage->GetMsgID()) {
        case 186:
            {
                if (!m_xOwner.CanCurrentlyUseMoves()) {
                    return true;
                }
                const Asura_Msg_Move *pxData = static_cast<const Asura_Msg_Move *>(pxMessage->GetData());
                Asura_Move *pxMove = GetMove(pxData->GetMoveID());
                if (pxMove != NULL) {
                    if (m_pxCurrentMove != NULL) {
                        if (pxData->GetForceAbort() || (m_pxCurrentMove->CanBeAborted(pxData) && pxMove->CanBeStarted(pxData))) {
                            bool bSuppressAbortMessage = m_pxCurrentMove->GetSuppressAbortMessage();
                            m_pxCurrentMove->SetSuppressAbortMessage(true);
                            m_pxCurrentMove->Abort();
                            m_pxCurrentMove->SetSuppressAbortMessage(bSuppressAbortMessage);
                        } else {
                            return true;
                        }
                    }
                    StartMove(*pxMove, pxData);
                    return true;
                } else {



















                    ASURA_ASSERTF(false, "Could not start move from message: failed to find move 0x%08X.", pxData->GetMoveID());
                    return false;
                }
            }
        case 187:
            {
                if (m_pxCurrentMove != NULL) {
                    Asura_Move *pxMove = m_pxCurrentMove;
                    m_pxCurrentMove = NULL;
                    bool bSuppressAbortMessage = pxMove->GetSuppressAbortMessage();
                    pxMove->SetSuppressAbortMessage(true);
                    pxMove->Abort();
                    pxMove->SetSuppressAbortMessage(bSuppressAbortMessage);
                }
                return true;
            }
        }
    }
    return false;
}

















// match: 0x00E52340
// Asura_Movement_System::Reset
void Asura_Movement_System::Reset()
{
    if (m_pxCurrentMove != NULL) {
        Asura_Move *pxMove = m_pxCurrentMove;
        m_pxCurrentMove = NULL;
        const bool bSuppressAbortMessage = pxMove->GetSuppressAbortMessage();
        pxMove->SetSuppressAbortMessage(true);
        pxMove->Abort();
        pxMove->SetSuppressAbortMessage(bSuppressAbortMessage);
    }
}











// match: 0x00E523F0
// Asura_Movement_System::AddInitialMove
void Asura_Movement_System::AddInitialMove(Asura_Move *pxMove)
{
    ASURA_ASSERT(pxMove, "");


    ASURA_ASSERT(!m_xInitialMoveList.FindObject(pxMove), "");
    m_xInitialMoveList.AddToList(pxMove, true);
}








// match: 0x00E52520
// Asura_Movement_System::AbortCurrentMove
bool Asura_Movement_System::AbortCurrentMove(bool bForceAbort, bool bSuppressAbortMessage)
{
    if (m_pxCurrentMove != NULL) {
        if (bForceAbort || m_pxCurrentMove->CanBeAborted(NULL)) {
            if (bSuppressAbortMessage) {
                bool bStoredSuppress = m_pxCurrentMove->GetSuppressAbortMessage();
                m_pxCurrentMove->SetSuppressAbortMessage(true);
                m_pxCurrentMove->Abort();
                m_pxCurrentMove->SetSuppressAbortMessage(bStoredSuppress);
            } else {
                m_pxCurrentMove->Abort();
            }
            SendChainCompleteMessage(m_pxCurrentMove->GetHash());
            m_pxCurrentMove = NULL;
            return true;
        }
    }
    return false;
}















// match: 0x00E52690
// Asura_Movement_System::AddMove
void Asura_Movement_System::AddMove(Asura_Move *pxMove)
{
    if (pxMove == NULL)
        return;

    if (m_xMasterMoveTree.GetDataByHash(pxMove->m_uHash, true)) {
        ASURA_ASSERT(false, "Move is already registered with movement-system");
        return;
    }
    Asura_Move **ppxNewMove = m_xMasterMoveTree.AddNode(pxMove->m_uHash);
    if (ppxNewMove != NULL) {
        *ppxNewMove = pxMove;
    }
}










// match: 0x00E527A0
// Asura_Movement_System::StartMove
bool Asura_Movement_System::StartMove(Asura_Move &xMove, const Asura_Msg_Move *pxStartMsg)
{
    if (xMove.CanBeStarted(pxStartMsg) && xMove.Start(pxStartMsg)) {
        if (pxStartMsg == NULL) {
            xMove.SendStartMsg();
        }
        if (m_pxCurrentMove == NULL) {
            m_uFirstMoveInChain = xMove.GetHash();
        }
        m_pxCurrentMove = &xMove;
        m_xPreviousMovePosition = m_xCurrentMovePosition;
        m_xPreviousMoveOrientation = m_xCurrentMoveOrientation;
        return true;
    } else {
        bool bSuppress = xMove.GetSuppressAbortMessage();
        xMove.SetSuppressAbortMessage(true);
        xMove.Abort();
        xMove.SetSuppressAbortMessage(bSuppress);
        m_pxCurrentMove = NULL;
        return false;
    }
}



















// match: 0x00E52A50
// Asura_Movement_System::GetMove
const Asura_Move *Asura_Movement_System::GetMove(const unsigned int uHashID) const
{
    Asura_Move **ppxMoveNode = m_xMasterMoveTree.GetDataByHash(uHashID, true);
    if (ppxMoveNode != NULL) {
        return *ppxMoveNode;
    }
    return NULL;
}


// match: 0x00E52AD0
// Asura_Movement_System::GetMove
Asura_Move *Asura_Movement_System::GetMove(const unsigned int uHashID)
{
    Asura_Move **ppxMoveNode = m_xMasterMoveTree.GetDataByHash(uHashID, true);
    if (ppxMoveNode != NULL) {
        return *ppxMoveNode;
    }
    return NULL;
}










// match: 0x00E52B50
// Asura_Movement_System::DeferredUpdate
void Asura_Movement_System::DeferredUpdate()
{
    if (s_xDeferredUpdateTree.GetNumberOfNodes() <= 0) {
        return;
    }
    s_bRunningDeferredUpdate = true;
    Asura_TemplateHashTree_Iterator<Asura_Movement_System *> xIt(s_xDeferredUpdateTree);
    while (!xIt.Done()) {
        Asura_Movement_System **ppxCurrent = xIt.GetCurrent();
        xIt.Next();
        if (ppxCurrent != NULL && *ppxCurrent != NULL) {
            (*ppxCurrent)->Update();
        }
    }
    s_xDeferredUpdateTree.Reset();
    s_bRunningDeferredUpdate = false;
}




// match: 0x00E52CD0
// Asura_Movement_System::SetCurrentMoveVelocity
void Asura_Movement_System::SetCurrentMoveVelocity(const Asura_Vector_3 &xVelocity)
{
    ASURA_ASSERTF(xVelocity.MagnitudeSquared() < (250.0f * 250.f), "Suspicious velocity set for move '%s' (entity GUID 0x%08X)", m_pxCurrentMove != NULL ? m_pxCurrentMove->GetName() : "<no current move>", GetOwnerGuid());
    m_xCurrentMoveVelocity = xVelocity;
}







// match: 0x00E52E20
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Movement_System::UpdateMoveVelocityFromPosition
void Asura_Movement_System::UpdateMoveVelocityFromPosition(const float fTimeStep, const Asura_AVector3 &xPosition, const bool bWorldSpace)
{
    Asura_AVector3 xWorldSpacePosition;
    Asura_AVector3 xWorldSpaceVelocity;
    if (bWorldSpace) {
        xWorldSpacePosition = xPosition;
    } else {
        xWorldSpacePosition = m_xCurrentMoveOrientation.RotateVector(xPosition);
        xWorldSpacePosition += Asura_AVector3(m_xCurrentMovePosition);
    }
    SetCurrentMovePosition(xWorldSpacePosition);
    if (fTimeStep > 0.0f) {
        xWorldSpaceVelocity = xWorldSpacePosition - m_xPreviousMovePosition;
        xWorldSpaceVelocity /= fTimeStep;
    } else {
        GetCurrentMoveVelocity(xWorldSpaceVelocity);
    }
    SetCurrentMoveVelocity(xWorldSpaceVelocity);
}

























// match: 0x00E532E0
// Asura_Movement_System::UpdateMovePositionFromVelocity
void Asura_Movement_System::UpdateMovePositionFromVelocity(const float fTimeStep, const Asura_AVector3 &xVelocity, const bool bWorldSpace)
{
    Asura_AVector3 xWorldSpacePosition(m_xCurrentMovePosition);
    Asura_AVector3 xWorldSpaceVelocity;
    if (bWorldSpace) {
        xWorldSpaceVelocity = xVelocity;
    } else {
        xWorldSpaceVelocity = m_xCurrentMoveOrientation.RotateVector(xVelocity);
    }
    SetCurrentMoveVelocity(xWorldSpaceVelocity);
    xWorldSpacePosition += xWorldSpaceVelocity * fTimeStep;
    SetCurrentMovePosition(xWorldSpacePosition);
}




















// match: 0x00E53450
// Asura_Movement_System::UpdateMoveOrientationFromAngularVelocity
void Asura_Movement_System::UpdateMoveOrientationFromAngularVelocity(const float fTimerStep, const Asura_AVector3 &xAxis, const float fAngle, const bool bWorldSpace)
{
    Asura_Quat xCurrentOrientation = m_xCurrentMoveOrientation;
    Asura_Quat xRotation = Asura_Maths::IdentityQuat;
    if (fAngle != 0.0f) {
        xRotation.FromRotation(fAngle * fTimerStep, xAxis);
    }
    if (bWorldSpace) {
        Asura_Quat xInverseCurrentOrientation = xCurrentOrientation;
        xInverseCurrentOrientation.Invert();
        xRotation = xInverseCurrentOrientation * xRotation;
    }
    xCurrentOrientation = xCurrentOrientation * xRotation;
    SetCurrentMoveOrientation(xCurrentOrientation);
}










// match: 0x00E538A0
// Asura_Movement_System::SendChainCompleteMessage
void Asura_Movement_System::SendChainCompleteMessage(unsigned int uFinalMoveID) const
{
    if (!m_bSendChainCompleteMessages) {
        return;
    }
    Asura_Message *pxMessage = Asura_Network::CreateMessage(189, sizeof(Asura_Msg_MoveChainComplete), 0, NULL);
    if (pxMessage != NULL) {
        Asura_Msg_MoveChainComplete *pxData = static_cast<Asura_Msg_MoveChainComplete *>(pxMessage->GetData());
        if (pxData != NULL) {
            pxData->SetInitialMoveID(m_uFirstMoveInChain);
            pxData->SetFinalMoveID(uFinalMoveID);
        }
        pxMessage->SetToGuid(GetOwnerGuid());
        pxMessage->SetFromGuid(GetOwnerGuid());
        pxMessage->UseGuaranteedDelivery();
        Asura_Network::Send(pxMessage, true, true);
    }
}
