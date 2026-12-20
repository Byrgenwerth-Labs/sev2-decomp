#include "Entity/Objective/Asura_ServerEntity_Objective.h"

#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "Entity/Objective/Asura_ServerEntity_ObjectiveMarker.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AdjustTimeLimit.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AdjustTimer.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_SetTimerSpeed.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"

// data: 0x01BA2F70
Asura_Hashed_List<Asura_ServerEntity_Objective> Asura_ServerEntity_Objective::s_xList(1);






















// match: 0x00E07110
Asura_ServerEntity_Objective::Asura_ServerEntity_Objective(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_eObjectiveState(ASURA_OBJECTIVE_READY)
    , m_uTextHash(0u)
    , m_uTextPage(0x3FA06E5Au)
    , m_uObjectiveNumber(0u)
    , m_uCurrentValue(0u)
    , m_uTargetValue(0u)
    , m_fObjectiveTime(0.0f)
    , m_fObjectiveEndTime(0.0f)
    , m_fCurrentTime(0.0f)
    , m_fCurrentGameTimeScale(1.0f)
    , m_fTimerSpeed(1.0f)
    , m_bTimerCountingUp(false)
    , m_bCompleteOnTimer(false)
    , m_bUpdatingTimer(false)
    , m_bDisplayPermanently(false)
    , m_bDisplayOnUpdate(true)
    , m_xMarkers(8u, NULL)
    , m_pxMessageBlocks(NULL)
    , m_uNumMessageBlocks(0u)
{
    SetNeverUpdates(true);
    SetAlwaysUpdateClient(false);
    s_xList.AddToList(this, true);
}

// match: 0x00E073A0
Asura_ServerEntity_Objective::~Asura_ServerEntity_Objective()
{
    delete[] m_pxMessageBlocks;
    s_xList.RemoveFromList(this);
}
// match: 0x00E07440
Asura_Entity *Asura_ServerEntity_Objective::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_Objective(AsuraEntityClass_Objective, uGuid);
}
// match: 0x00E074F0
void Asura_ServerEntity_Objective::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Objective *pxObjective = new Asura_ServerEntity_Objective(AsuraEntityClass_Objective, uGuid);
    if (pxObjective != NULL) {
        pxObjective->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E075C0
bool Asura_ServerEntity_Objective::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_CLIENT_REQUESTCREATEMSG: {
            MakeClientUpdateMessage();
            return true;
        }
        case ASURA_MSG_OBJECTIVE_READY: {
            RequestObjectiveState(ASURA_OBJECTIVE_READY);
            return true;
        }
        case ASURA_MSG_OBJECTIVE_COMPLETE: {
            RequestObjectiveState(ASURA_OBJECTIVE_COMPLETE);
            return true;
        }
        case ASURA_MSG_OBJECTIVE_FAIL: {
            RequestObjectiveState(ASURA_OBJECTIVE_FAILED);
            return true;
        }
        case ASURA_MSG_OBJECTIVE_SKIP: {
            RequestObjectiveState(ASURA_OBJECTIVE_SKIPPED);
            return true;
        }
        case ASURA_MSG_OBJECTIVE_INCREMENT: {
            IncrementValue();
            return true;
        }
        case ASURA_MSG_OBJECTIVE_ADJUST_TIMELIMIT: {
            if (pxMessage->GetData() != NULL) {
                const Asura_Message_Objective_AdjustTimeLimit *pxMessageData = static_cast<const Asura_Message_Objective_AdjustTimeLimit *>(pxMessage->GetData());
                float fDelta = pxMessageData->GetTimeDelta();
                m_fObjectiveTime += fDelta;
                if (m_bUpdatingTimer) {
                    m_fCurrentTime += fDelta;
                    UpdateClientTimer();
                }
            }
            return true;
        }
        case ASURA_MSG_OBJECTIVE_ADJUST_TIMER: {
            if (pxMessage->GetData() != NULL) {
                const Asura_Message_Objective_AdjustTimer *pxMessageData = static_cast<const Asura_Message_Objective_AdjustTimer *>(pxMessage->GetData());
                float fDelta = pxMessageData->GetTimeDelta();
                if (m_bUpdatingTimer) {
                    m_fCurrentTime += fDelta;
                    UpdateClientTimer();
                }
            }
            return true;
        }
        case ASURA_MSG_OBJECTIVE_SET_TIMER_SPEED: {
            if (pxMessage->GetData() != NULL) {
                const Asura_Message_Objective_SetTimerSpeed *pxMessageData = static_cast<const Asura_Message_Objective_SetTimerSpeed *>(pxMessage->GetData());
                m_fTimerSpeed = pxMessageData->GetTimerSpeed();
            }
            return true;
        }
        case ASURA_MSG_OBJECTIVE_BEGIN_TIMER: {
            if (m_eObjectiveState == ASURA_OBJECTIVE_READY || m_eObjectiveState == ASURA_OBJECTIVE_PENDING) {
                m_fCurrentTime = m_fObjectiveTime;
                CalculateClientTimer();
                m_bUpdatingTimer = true;
                SetNeverUpdates(false);
                if (m_eObjectiveState == ASURA_OBJECTIVE_PENDING) {
                    RequestObjectiveState(ASURA_OBJECTIVE_READY);
                } else {
                    RequestClientUpdate();
                }
            } else {

































                ASURA_ASSERTF(0, "Trying to begin the timer on objective %u when its not ready or pending", GetGuid());
            }
            return true;
        }
        default:
            break;
        }
    }
    return Asura_Entity_Server::HandleMessage(pxMessage);
}




// match: 0x00E07AC0
void Asura_ServerEntity_Objective::Update()
{
    ASURA_ASSERT(m_bUpdatingTimer && (m_eObjectiveState == ASURA_OBJECTIVE_READY), "Asura_ServerEntity_Objective should only be updating when the objective is active and the timer is running");

    if (Asura_Timers::GetGameTimeScale() != 0.0f) {
        float fOldTime = m_fCurrentTime;
        m_fCurrentTime -= Asura_Timers::GetGameTimeSlice() * m_fTimerSpeed;

        for (unsigned int u = 0; u < m_uNumMessageBlocks; ++u) {
            float fTimeThreshold = m_pxMessageBlocks[u].m_fTime;
            if (!m_pxMessageBlocks[u].m_bTimeLeft) {
                fTimeThreshold = m_fObjectiveTime - fTimeThreshold;
            }
            if (m_fCurrentTime <= fTimeThreshold && fOldTime > fTimeThreshold) {
                m_pxMessageBlocks[u].m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
            }
        }

        if (m_fCurrentTime <= 0.0f) {
            if (m_bCompleteOnTimer) {
                RequestObjectiveState(ASURA_OBJECTIVE_COMPLETE);
            } else {
                RequestObjectiveState(ASURA_OBJECTIVE_FAILED);
            }
        }

        if (m_fCurrentTime > m_fObjectiveTime) {
            m_fCurrentTime = m_fObjectiveTime;
        }
    }

    if (Asura_Timers::GetGameTimeScale() * m_fTimerSpeed != m_fCurrentGameTimeScale) {
        UpdateClientTimer();
    }

    Asura_Entity::Update();
}









// match: 0x00E07D60
void Asura_ServerEntity_Objective::CalculateClientTimer()
{
    m_fCurrentGameTimeScale = Asura_Timers::GetGameTimeScale() * m_fTimerSpeed;
    if (m_fCurrentGameTimeScale == 0.0f) {
        m_fObjectiveEndTime = m_fCurrentTime;
        return;
    }
    m_fObjectiveEndTime = Asura_Timers::GetServerAbsoluteTime() + (m_fCurrentTime / m_fCurrentGameTimeScale);
}






// match: 0x00E07E10
void Asura_ServerEntity_Objective::UpdateClientTimer()
{
    CalculateClientTimer();
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Asura_Message_Objective_ClientUpdate), GetClassification(), NULL);
    if (pxMsg != NULL) {
        Asura_Message_Objective_ClientUpdate *pxMsgData = static_cast<Asura_Message_Objective_ClientUpdate *>(pxMsg->GetData());
        pxMsgData->FillInObjective(this);
        pxMsg->UseGuaranteedDelivery();
        Send(pxMsg, 2u);
    }
}




// match: 0x00E07ED0
void Asura_ServerEntity_Objective::RequestObjectiveState(ASURA_OBJECTIVE_STATE eObjectiveState)
{
    bool bChange = false;
    switch (eObjectiveState) {
    case ASURA_OBJECTIVE_READY: {
        if (m_eObjectiveState == ASURA_OBJECTIVE_PENDING) {
            bChange = true;
        } else {







            ASURA_ASSERTF(0, "trying to ready objective %u when it's not pending", GetGuid());
        }
        break;
    }
    case ASURA_OBJECTIVE_COMPLETE: {



        ASURA_ASSERTF(m_eObjectiveState != ASURA_OBJECTIVE_FAILED, "trying to complete objective %u when it's already failed", GetGuid());
        ASURA_ASSERTF(m_eObjectiveState != ASURA_OBJECTIVE_SKIPPED, "trying to complete objective %u when it's already skipped", GetGuid());
        if (m_eObjectiveState == ASURA_OBJECTIVE_READY || m_eObjectiveState == ASURA_OBJECTIVE_PENDING) {
            bChange = true;
            SendMessagesForEvent(13);
        }
        break;
    }
    case ASURA_OBJECTIVE_FAILED: {





        ASURA_ASSERTF(m_eObjectiveState != ASURA_OBJECTIVE_COMPLETE, "trying to fail objective %u when it's already complete", GetGuid());
        ASURA_ASSERTF(m_eObjectiveState != ASURA_OBJECTIVE_SKIPPED, "trying to fail objective %u when it's already skipped", GetGuid());
        if (m_eObjectiveState == ASURA_OBJECTIVE_READY || m_eObjectiveState == ASURA_OBJECTIVE_PENDING) {
            bChange = true;
            SendMessagesForEvent(14);
        }
        break;
    }
    case ASURA_OBJECTIVE_SKIPPED: {





        ASURA_ASSERTF(m_eObjectiveState != ASURA_OBJECTIVE_COMPLETE, "trying to skip objective %u when it's already complete", GetGuid());
        ASURA_ASSERTF(m_eObjectiveState != ASURA_OBJECTIVE_FAILED, "trying to skip objective %u when it's already failed", GetGuid());
        if (m_eObjectiveState == ASURA_OBJECTIVE_READY || m_eObjectiveState == ASURA_OBJECTIVE_PENDING) {
            bChange = true;
        }
        break;
    }
    default: {


        ASURA_ASSERT(0, "unhandled objective state");
        break;
    }
    }

    if (bChange) {
        m_eObjectiveState = eObjectiveState;
        if (m_bUpdatingTimer && m_eObjectiveState != ASURA_OBJECTIVE_READY) {
            m_bUpdatingTimer = false;
        }
        if (!m_bUpdatingTimer) {
            SetNeverUpdates(true);
        }
        if (IsEntityActive()) {
            RequestClientUpdate();
        }
    }
}












// match: 0x00E08470
void Asura_ServerEntity_Objective::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uMIN_SUPPORTED_CHUNK_VERSION> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }

    Asura_Entity_Server::ReadFromChunkStream(xStream);

    unsigned int uState;
    xHelper.Read(0u, uState);
    m_eObjectiveState = static_cast<ASURA_OBJECTIVE_STATE>(uState);
    xHelper.Read(0u, m_uTextHash);
    xHelper.Read(2u, m_uTextPage);
    xHelper.Read(0u, m_uObjectiveNumber);
    xHelper.Read(3u, m_uCurrentValue);
    xHelper.Read(3u, m_uTargetValue);
    xHelper.Read(4u, m_fObjectiveTime);
    xHelper.Read(4u, m_bTimerCountingUp);
    xHelper.Read(6u, m_bCompleteOnTimer);
    xHelper.Read(1u, m_xMarkers);
    xHelper.Read(5u, m_bDisplayPermanently);
    xHelper.Read(5u, m_bDisplayOnUpdate);
    xHelper.Read(6u, m_fTimerSpeed);

    if (xHelper.GetVersion() >= 7u) {
        xStream >> m_uNumMessageBlocks;

        m_pxMessageBlocks = new Asura_Objective_MessageBlock[m_uNumMessageBlocks];
        for (unsigned int u = 0; u < m_uNumMessageBlocks; ++u) {
            xStream >> m_pxMessageBlocks[u].m_uHashID;
            xStream >> m_pxMessageBlocks[u].m_fTime;
            m_pxMessageBlocks[u].m_xMessageBlock.ReadFromChunkStream(xStream, NULL);
            Asura_ReadFromStream_Bitfield_Wrapper<unsigned short> xFlagsBitfield(m_pxMessageBlocks[u].m_usFlags);
            xStream >> xFlagsBitfield;
        }
        bool bHasNames;
        xStream >> bHasNames;
    }
}















// match: 0x00E08840
void Asura_ServerEntity_Objective::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Asura_Entity_Server::WriteToChunkStream(xStream);

    xStream << static_cast<unsigned int>(m_eObjectiveState);
    xStream << m_uTextHash;
    xStream << m_uTextPage;
    xStream << m_uObjectiveNumber;
    xStream << m_uCurrentValue;
    xStream << m_uTargetValue;
    xStream << m_fObjectiveTime;
    xStream << m_bTimerCountingUp;
    xStream << m_bCompleteOnTimer;
    xStream << m_xMarkers;
    xStream << m_bDisplayPermanently;
    xStream << m_bDisplayOnUpdate;
    xStream << m_fTimerSpeed;

    xStream << m_uNumMessageBlocks;
    for (unsigned int u = 0; u < m_uNumMessageBlocks; ++u) {
        xStream << m_pxMessageBlocks[u].m_uHashID;
        xStream << m_pxMessageBlocks[u].m_fTime;
        m_pxMessageBlocks[u].m_xMessageBlock.WriteToChunkStream(xStream);
        Asura_WriteToStream_Bitfield_Wrapper<unsigned short> xFlagsBitfield(m_pxMessageBlocks[u].m_usFlags);
        xFlagsBitfield.Add(m_pxMessageBlocks[u].m_bActive, 1);
        xFlagsBitfield.Add(m_pxMessageBlocks[u].m_bTimeLeft, 1);
        xStream << xFlagsBitfield;
    }
    xStream << false;
}


















// match: 0x00E08B90
unsigned int Asura_ServerEntity_Objective::GetMarker(unsigned int uIndex) const
{
    return m_xMarkers[uIndex];
}
// match: 0x00E08BF0
unsigned int Asura_ServerEntity_Objective::GetNumMarkers() const
{
    return m_xMarkers.GetSize();
}




































// match: 0x00E08C50
void Asura_ServerEntity_Objective::MakeClientUpdateMessage()
{
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Asura_Message_Objective_ClientUpdate), GetClassification(), NULL);
    if (pxMsg == NULL) {
        return;
    }
    Asura_Message_Objective_ClientUpdate *pxMsgData = static_cast<Asura_Message_Objective_ClientUpdate *>(pxMsg->GetData());
    pxMsgData->FillInObjective(this);
    Send(pxMsg, 2u);
}
// match: 0x00E08D00
void Asura_ServerEntity_Objective::OnEntityActivateMessage()
{
    RequestClientUpdate();
    Asura_Entity_Server::OnEntityActivateMessage();
}



// match: 0x00E08D60
void Asura_ServerEntity_Objective::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();
    WriteToClientCreateStream(xStream);
    unsigned int uSize = xStream.GetPosition();

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTCREATE, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {
            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}








// match: 0x00E08E80
void Asura_ServerEntity_Objective::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    xStream << static_cast<unsigned char>(m_eObjectiveState);
    xStream << m_uTextHash;
    xStream << m_uTextPage;
    xStream << m_uObjectiveNumber;
    xStream << m_uCurrentValue;
    xStream << m_uTargetValue;
    xStream << m_fObjectiveTime;
    xStream << m_bTimerCountingUp;
    xStream << m_xMarkers;
    xStream << m_bDisplayPermanently;
    xStream << m_bDisplayOnUpdate;

    bool bFollowingBreadcrumbs = false;
    for (unsigned int u = 0; u < m_xMarkers.GetSize(); ++u) {
        Asura_ServerEntity_ObjectiveMarker *pxMarker = Asura_ServerEntity_ObjectiveMarker::FindEntity(m_xMarkers[u]);
        if (pxMarker != NULL && pxMarker->IsBreadcrumb()) {
            bFollowingBreadcrumbs = true;
            break;
        }
    }
    xStream << bFollowingBreadcrumbs;
}





// match: 0x00E090D0
void Asura_ServerEntity_Objective::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    m_uTextHash = xBlueprint.GetParameterAsHash(0x36452Du, m_uTextHash);
    m_uTextPage = xBlueprint.GetParameterAsHash(0xBF738AB0u, m_uTextPage);
    const int iNumber = xBlueprint.GetParameterAsInt(0xC258DB49u, -1);
    if (iNumber >= 0) {
        m_uObjectiveNumber = static_cast<unsigned int>(iNumber);
    }
    m_uTargetValue = xBlueprint.GetParameterAsInt(0x84FB7280u, m_uTargetValue);
}

// match: 0x00E091B0
void Asura_ServerEntity_Objective::IncrementValue()
{
    ++m_uCurrentValue;
    if (GetObjectiveState() == ASURA_OBJECTIVE_READY) {
        if (m_uCurrentValue >= GetTargetValue()) {
            RequestObjectiveState(ASURA_OBJECTIVE_COMPLETE);
            return;
        }
    }
    RequestClientUpdate();
}


// match: 0x00E092E0
void Asura_Message_Objective_ClientUpdate::FillInObjective(const Asura_ServerEntity_Objective *pxObjective)
{
    m_ucObjectiveState = static_cast<unsigned char>(pxObjective->GetObjectiveState());
    m_uCurrentValue = pxObjective->GetCurrentValue();
    m_bUpdatingTimer = pxObjective->IsUpdatingTimer();
    m_fObjectiveEndTime = pxObjective->GetEndTime();
    m_fAssociatedTimeScale = pxObjective->m_fCurrentGameTimeScale;
    m_fObjectiveTime = pxObjective->GetObjectiveTime();
}
// match: 0x00E09490
void Asura_Message_Objective_ClientUpdate::FillOutObjective(Asura_ClientEntity_Objective *pxObjective) const
{
    pxObjective->SetStatus(static_cast<ASURA_OBJECTIVE_STATE>(m_ucObjectiveState));
    pxObjective->SetValue(m_uCurrentValue);
    pxObjective->SetTimerRunning(m_bUpdatingTimer);
    pxObjective->SetEndTime(m_fObjectiveEndTime, m_fAssociatedTimeScale);
    pxObjective->SetObjectiveTime(m_fObjectiveTime);
}



// match: 0x00E09570
bool Asura_Message_Objective_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, GetNumFields(), sizeof(Asura_Message_Objective_ClientUpdate));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }
    return false;
}
// match: 0x00E09700
void Asura_Message_Objective_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Message_Objective_ClientUpdate xDummy;
    pxNetMsg->RegisterField("m_ucObjectiveState", Asura_FieldType_uchar, reinterpret_cast<unsigned int>(&xDummy.m_ucObjectiveState) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_uCurrentValue", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_uCurrentValue) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_bUpdatingTimer", Asura_FieldType_char, reinterpret_cast<unsigned int>(&xDummy.m_bUpdatingTimer) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_fObjectiveEndTime", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fObjectiveEndTime) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_fAssociatedTimeScale", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fAssociatedTimeScale) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_fObjectiveTime", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fObjectiveTime) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
}


// match: 0x00E09890
Asura_Objective_MessageBlock::Asura_Objective_MessageBlock()
    : m_uHashID(0u)
    , m_fTime(0.0f)
{
    m_usFlags = 0;
    m_bActive = 1;
}
