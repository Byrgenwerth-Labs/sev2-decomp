#include "Entity/Triggers/Asura_ServerEntity_LookAtTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Any_Type.h"

static const int iASURA_LOOKAT_TRIGGER_CHUNK_VERSION = 0;
static const unsigned int ASURA_LOOKATTRIGGER_TYPE_ALLOTHERACTORS = 2;



























// match: 0x00E82660
Asura_ServerEntity_LookAtTrigger::Asura_ServerEntity_LookAtTrigger(unsigned short usClassification, bool bActive)
    : Asura_ServerEntity_Trigger(usClassification, bActive)
    , m_uLookAtFlags(0)
{
    m_fMaxDistance = 10.0f;
    m_fMinDistance = 0.0f;
    m_bUseScreenArea = 0;
    m_fCosMaxAngle = 0.866f;
    m_fCosMinAngle = 1.0f;
    m_fScreenEdgeDeadzone = 0.0f;
    m_fScreenCentreDeadzone = 0.0f;
    m_bUseLOS = 0;
    m_bTriggerOnNotLooking = 0;
    m_fTime = 0.0f;
    m_bResetTimeOnEarlyLookAway = 1;
    m_fInwardConeCosMaxAngle = 1.0f;
    m_bAdjustForFOV = 1;
    m_uTriggeringTypes = 1;
    m_iSpecifiedPlayer = 0;
    m_iNumberRequired = 1;
    m_xPosition.Zero();
    m_xDirection = Asura_Vector_3(0.0f, 0.0f, 1.0f);
    m_fTimeRemaining = m_fTime;
    m_iNumberCurrentlyTriggering = 0;
    m_fUpdateTimer = Asura_Random::GetSeededFloat(0.0f, fLOOKAT_TRIGGER_UPDATE_TIME);
    m_iClientNumberCurrentlyTriggering = 0;
    m_bTriggered = 0;
}

// match: 0x00E82A60
Asura_ServerEntity_LookAtTrigger::Asura_ServerEntity_LookAtTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid)
    , m_fMaxDistance(10.0f)
    , m_fMinDistance(0.0f)
    , m_fCosMaxAngle(0.866f)
    , m_fCosMinAngle(1.0f)
    , m_fScreenEdgeDeadzone(0.0f)
    , m_fScreenCentreDeadzone(0.0f)
    , m_fTime(0.0f)
    , m_fInwardConeCosMaxAngle(1.0f)
    , m_uTriggeringTypes(1)
    , m_iSpecifiedPlayer(0)
    , m_iNumberRequired(1)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xDirection(0.0f, 0.0f, 1.0f)
    , m_uLookAtFlags(0)
    , m_fTimeRemaining(0.0f)
    , m_iNumberCurrentlyTriggering(0)
    , m_iClientNumberCurrentlyTriggering(0)
{
    m_bResetTimeOnEarlyLookAway = 1;
    m_bAdjustForFOV = 1;
    m_fUpdateTimer = Asura_Random::GetSeededFloat(0.0f, fLOOKAT_TRIGGER_UPDATE_TIME);
}


// match: 0x00E82C50
Asura_Entity *Asura_ServerEntity_LookAtTrigger::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_LookAtTrigger(AsuraEntityClass_LookAtTrigger, uGuid);
}
// match: 0x00E82D00
void Asura_ServerEntity_LookAtTrigger::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_LookAtTrigger *pxEntity = new Asura_ServerEntity_LookAtTrigger(AsuraEntityClass_LookAtTrigger, uGuid);
    if (pxEntity != NULL) {
        pxEntity->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E82DE0
void Asura_ServerEntity_LookAtTrigger::Update()
{
    if (IsActive()) {
        m_fUpdateTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fUpdateTimer < 0.0f) {
            m_fUpdateTimer += fLOOKAT_TRIGGER_UPDATE_TIME;
            m_iNumberCurrentlyTriggering = m_iClientNumberCurrentlyTriggering;
            if ((m_uTriggeringTypes & ASURA_LOOKATTRIGGER_TYPE_ALLOTHERACTORS) && !m_bUseScreenArea) {










                ASURA_ASSERT(false, "ASURA_LOOKATTRIGGER_TYPE_ALLOTHERACTORS is not supported");
            }
        }
        if (m_iNumberCurrentlyTriggering >= m_iNumberRequired) {
            m_fTimeRemaining -= Asura_Timers::GetGameTimeSlice();
        } else if (m_bResetTimeOnEarlyLookAway) {
            m_fTimeRemaining = m_fTime;
        }
    }
    Asura_ServerEntity_Trigger::Update();
}

// match: 0x00E82F70
bool Asura_ServerEntity_LookAtTrigger::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {
    case 0x2A6AF24:
        xValue = GetPosition();
        return true;
    }
    return Asura_ServerEntity_Trigger::GetProperty(uProperty, xValue, xAdditionalData);
}

// match: 0x00E83050
bool Asura_ServerEntity_LookAtTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_LOOKATTRIGGER_CLIENTCOUNTCHANGE:
    {
        const Asura_Msg_LookAtTrigger_ClientCountChange *pxData = static_cast<const Asura_Msg_LookAtTrigger_ClientCountChange *>(pxMessage->GetData());
        if (pxData != NULL) {
            m_iClientNumberCurrentlyTriggering += pxData->m_iCurrent - pxData->m_iPrevious;
        }
    }
        return true;
    }
    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}

// match: 0x00E83110
void Asura_ServerEntity_LookAtTrigger::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    unsigned short usMsgID;
    if (IsActive()) {
        usMsgID = ASURA_MSG_CLIENTCREATE;
    } else {
        return;
    }

    Asura_Message *pxMessage = Asura_Network::CreateMessage(usMsgID, sizeof(Asura_Msg_LookAtTrigger_ClientCreate), GetClassification(), NULL);
    if (pxMessage != NULL) {
        Asura_Msg_LookAtTrigger_ClientCreate *pxData = static_cast<Asura_Msg_LookAtTrigger_ClientCreate *>(pxMessage->GetData());
        if (pxData != NULL) {
            pxData->m_uClientLookAtFlags = 0;
            pxData->m_bAdjustForFOV = m_bAdjustForFOV;
            pxData->m_bUseLOS = m_bUseLOS;
            pxData->m_bTriggerOnNotLooking = m_bTriggerOnNotLooking;
            pxData->m_bUseScreenArea = m_bUseScreenArea;
            pxData->m_fMaxAngleOrEdgeDeadzone = m_bUseScreenArea ? m_fScreenEdgeDeadzone : m_fCosMaxAngle;
            pxData->m_fMinAngleOrCentreDeadzone = m_bUseScreenArea ? m_fScreenCentreDeadzone : m_fCosMinAngle;
            pxData->m_fInwardConeCosMaxAngle = m_fInwardConeCosMaxAngle;
            pxData->m_fMaxDistance = m_fMaxDistance;
            pxData->m_fMinDistance = m_fMinDistance;
            pxData->m_uTriggeringTypes = m_uTriggeringTypes;
            pxData->m_iSpecifiedPlayer = m_iSpecifiedPlayer;
            pxData->m_xDirection = m_xDirection;
            pxData->m_xPosition = m_xPosition;
        }
        pxMessage->SetToGuid(2);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {
            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}

// match: 0x00E833E0
bool Asura_ServerEntity_LookAtTrigger::ShouldTrigger()
{
    if (m_bTriggered) {
        return false;
    }
    if (m_iNumberCurrentlyTriggering >= m_iNumberRequired && m_fTimeRemaining <= 0.0f) {
        m_bTriggered = 1;
        return true;
    }
    return false;
}

// match: 0x00E83470
bool Asura_ServerEntity_LookAtTrigger::ShouldUnTrigger()
{
    if (!m_bTriggered) {
        return false;
    }
    if (m_iNumberCurrentlyTriggering < m_iNumberRequired || m_fTimeRemaining > 0.0f) {
        m_bTriggered = 0;
        return true;
    }
    return false;
}

// match: 0x00E83500
void Asura_ServerEntity_LookAtTrigger::OnActivation()
{
    Asura_ServerEntity_Trigger::OnActivation();
    if (m_uTriggeringTypes == 4 || (m_uTriggeringTypes & 1)) {
        MakeCreateMessage(999, true);
    }
}

// match: 0x00E83590
void Asura_ServerEntity_LookAtTrigger::OnDeactivation()
{
    Asura_ServerEntity_Trigger::OnDeactivation();
    if (m_uTriggeringTypes == 4 || (m_uTriggeringTypes & 1)) {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, 0, 0, NULL);
        if (pxMessage != NULL) {
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2);
        }
    }
}

// match: 0x00E83640
void Asura_ServerEntity_LookAtTrigger::OnUnTrigger()
{
    Asura_ServerEntity_Trigger::OnUnTrigger();
    if (m_bTriggerOnce) {
        OnDeactivation();
    }
}

























































// match: 0x00E836C0
void Asura_ServerEntity_LookAtTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);
    int iVersion = iASURA_LOOKAT_TRIGGER_CHUNK_VERSION;
    xStream << iVersion;





    ASURA_ASSERT(m_fMaxDistance >= m_fMinDistance, "Max distance less than min distance, correcting...");
    ASURA_ASSERT(m_fCosMaxAngle <= m_fCosMinAngle, "Max angle less than min angle, correcting...");
    ASURA_ASSERT((m_fScreenEdgeDeadzone + m_fScreenCentreDeadzone) < 1.0f, "Screen deadzone totals at least 1, this leaves none of the screen live.");
    ASURA_ASSERT(m_uTriggeringTypes, "Look-at trigger saved with nothing able to trigger it");
    ASURA_ASSERT(!m_bUseScreenArea || (m_uTriggeringTypes != ASURA_LOOKATTRIGGER_TYPE_ALLOTHERACTORS), "Look-at trigger using camera-only tests only on non-players, this means it can never be triggered.");

    xStream << Asura_Maths::Max(m_fMaxDistance, m_fMinDistance);
    xStream << Asura_Maths::Min(m_fMaxDistance, m_fMinDistance);
    xStream << Asura_Maths::Min(m_fCosMaxAngle, m_fCosMinAngle);
    xStream << Asura_Maths::Max(m_fCosMaxAngle, m_fCosMinAngle);

    xStream << m_fScreenEdgeDeadzone;
    xStream << m_fScreenCentreDeadzone;
    xStream << m_fTime;
    xStream << m_fInwardConeCosMaxAngle;

    xStream << m_uTriggeringTypes;
    xStream << m_iSpecifiedPlayer;
    xStream << m_iNumberRequired;

    xStream << m_xPosition;
    xStream << m_xDirection;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlags(m_uLookAtFlags);
    xFlags.Add(m_bUseScreenArea, 1);
    xFlags.Add(m_bUseLOS, 1);
    xFlags.Add(m_bResetTimeOnEarlyLookAway, 1);
    xFlags.Add(m_bAdjustForFOV, 1);
    xFlags.Add(m_bTriggered, 1);
    xFlags.Add(m_bTriggerOnNotLooking, 1);
    xFlags.Add(m_bTriggerOnce, 1);
    xStream << xFlags;
}



// match: 0x00E83BD0
void Asura_ServerEntity_LookAtTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);
    int iVersion;
    xStream >> iVersion;



    ASURA_ASSERT(iVersion <= iASURA_LOOKAT_TRIGGER_CHUNK_VERSION, "Invalid look-at trigger chunk");

    xStream >> m_fMaxDistance;
    xStream >> m_fMinDistance;
    xStream >> m_fCosMaxAngle;
    xStream >> m_fCosMinAngle;
    xStream >> m_fScreenEdgeDeadzone;
    xStream >> m_fScreenCentreDeadzone;
    xStream >> m_fTime;
    xStream >> m_fInwardConeCosMaxAngle;
    xStream >> m_uTriggeringTypes;
    xStream >> m_iSpecifiedPlayer;
    xStream >> m_iNumberRequired;
    xStream >> m_xPosition;
    xStream >> m_xDirection;
    xStream >> m_uLookAtFlags;
}
