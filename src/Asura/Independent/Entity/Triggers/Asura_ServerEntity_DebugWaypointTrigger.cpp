#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Hash.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"

// data: 0x01957ABC
const float fASURA_DEBUGWAYPOINTTRIGGER_TRIGGER_DEFAULT_RADIUS = 5.0f;

// data: 0x01A2DCD0
static bool g_bRenderDebugWaypointTriggerMessages = true;

// data: 0x01A2DCD1
static bool g_bRenderDebugWaypointTriggerShapes = true;

// data: 0x01A2DCD2
bool Asura_ServerEntity_DebugWaypointTrigger::s_bEnableMessages = true;

// data: 0x01A2DCD4
int Asura_DebugWaypointTrigger_Messages::s_iFontHandle = -1;

// data: 0x01BA3610
static unsigned int g_uDefaultShapeID;

// data: 0x01BA3614
const unsigned int *Asura_ServerEntity_DebugWaypointTrigger::s_puTriggeringGuids;

// data: 0x01BA3618
unsigned int Asura_ServerEntity_DebugWaypointTrigger::s_uNumTriggeringGuids;

// data: 0x01BA361C
unsigned int Asura_ServerEntity_DebugWaypointTrigger::s_uStringDisplayCount;

// data: 0x01BA3624
int Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages;







// match: 0x00E7C900
void Asura_ServerEntity_DebugWaypointTrigger::SetDefaultShapeName(const char *const pszDefaultShapeName) {
    g_uDefaultShapeID = Asura_GetHashID(pszDefaultShapeName);
}
// match: 0x00E7C960
void Asura_ServerEntity_DebugWaypointTrigger::SetDefaultShapeID(const unsigned int uDefaultShapeID) {
    g_uDefaultShapeID = uDefaultShapeID;
}

// match: 0x00E7C9A0
unsigned int Asura_ServerEntity_DebugWaypointTrigger::GetDefaultShapeID() {
    return g_uDefaultShapeID;
}






// match: 0x00E7C9E0
Asura_ServerEntity_DebugWaypointTrigger::Asura_ServerEntity_DebugWaypointTrigger(unsigned short usClassification)
    : Asura_ServerEntity_Trigger(usClassification, true)
{
    SetAlwaysUpdateClient(true);
    InitData();
}
// match: 0x00E7CBA0
Asura_ServerEntity_DebugWaypointTrigger::Asura_ServerEntity_DebugWaypointTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid)
{
    SetAlwaysUpdateClient(true);
    InitData();
}

// match: 0x00E7CC60
Asura_ServerEntity_DebugWaypointTrigger::~Asura_ServerEntity_DebugWaypointTrigger() {
}

// match: 0x00E7CCF0
void Asura_ServerEntity_DebugWaypointTrigger::InitData() {
    m_xClientData.m_fR = 255.0f;
    m_xClientData.m_fG = 255.0f;
    m_xClientData.m_fB = 255.0f;

    m_xTitleString = "Title";
    m_xStringToDisplay[0] = "Text";
    for (int i = 1; i < 8; i++) {

        m_xStringToDisplay[i] = "";
    }

    m_xClientData.m_fTimeToDisplayString = -1.0f;


    m_xClientData.m_fTriggerRadius = fASURA_DEBUGWAYPOINTTRIGGER_TRIGGER_DEFAULT_RADIUS;

    m_xClientData.m_xPosition.Zero();
    m_xClientData.m_xOrientation.Identity();

    m_xClientData.m_uShapeID = 0u;
    m_xClientData.m_uAnimID = 0u;

    m_uChunkedFlags = 0u;
    m_uUnchunkedFlags = 0u;

    m_uChunkedFlags = m_uChunkedFlags | 1;
    m_uChunkedFlags = m_uChunkedFlags | 4;

    UpdateClientStrings();
}

// match: 0x00E7CEC0
Asura_Entity *Asura_ServerEntity_DebugWaypointTrigger::Create(unsigned int uGuid) {
    return new Asura_ServerEntity_DebugWaypointTrigger(70, uGuid);
}

// match: 0x00E7CF70
bool Asura_ServerEntity_DebugWaypointTrigger::HandleMessage(const Asura_Message *pxMessage) {
    if (IsDestroyed()) { return true; }

    if (pxMessage != NULL) {

        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_RESET:


            return true;
        case ASURA_MSG_CLIENT_REQUESTCREATEMSG:



            MakeCreateMessage(pxMessage->GetFromGuid(), false);
            return true;
        }
    }


    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}

// match: 0x00E7D050
void Asura_ServerEntity_DebugWaypointTrigger::OnDestruction() {
    Asura_ServerEntity_Trigger::OnDestruction();

    SetThisAndClientsAsDestroyed();
}












// match: 0x00E7D0B0
bool Asura_ServerEntity_DebugWaypointTrigger::ShouldTrigger() {
    return false;
}


// match: 0x00E7D0F0
void Asura_ServerEntity_DebugWaypointTrigger::OnTrigger() {
    if (IsActive()) {

        m_uUnchunkedFlags = m_uUnchunkedFlags | 1;
        Asura_ServerEntity_Trigger::OnTrigger();
    }
}

// match: 0x00E7D170
void Asura_ServerEntity_DebugWaypointTrigger::OnUnTrigger() {
    if (IsActive()) {


        m_uUnchunkedFlags = m_uUnchunkedFlags & 0xFFFFFFFE;
        Asura_ServerEntity_Trigger::OnUnTrigger();
    }
}

// match: 0x00E7D1F0
void Asura_ServerEntity_DebugWaypointTrigger::OnActivation() {
    Asura_ServerEntity_Trigger::OnActivation();











    MakeCreateMessage(ASURA_GUID_UNREGISTERED, true);

    SetAlwaysUpdateClient(true);
}

// match: 0x00E7D270
void Asura_ServerEntity_DebugWaypointTrigger::OnDeactivation() {
    Asura_Message *pxMessage;
    Asura_ServerEntity_Trigger::OnDeactivation();





    pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, 0u, 0, NULL);

    if (pxMessage != NULL) {

        pxMessage->UseGuaranteedDelivery();
        Send(pxMessage, 2u);
    }
    SetNeverUpdateClient();
}


// match: 0x00E7D310
void Asura_ServerEntity_DebugWaypointTrigger::Update() {
    if (IsDestroyed() || !IsActive()) {

        return;
    }


    if (m_bUseRadiusTriggering) {
        bool bAnyInside;
        ASURA_ASSERT(s_puTriggeringGuids && s_uNumTriggeringGuids, "There's a DWT set to use radius triggering but the project hasn't called SetTriggeringGuids()");

        bAnyInside = false;

        for (unsigned int u = 0; u < Asura_ServerEntity_DebugWaypointTrigger::s_uNumTriggeringGuids; u++) {

            Asura_ServerEntity_PhysicalObject *pxTriggeringEntity = Asura_ServerEntity_PhysicalObject::FindEntity(Asura_ServerEntity_DebugWaypointTrigger::s_puTriggeringGuids[u]);
            if (pxTriggeringEntity != NULL) {

                Asura_Vector_3 xDistance = m_xClientData.m_xPosition - pxTriggeringEntity->GetPosition();
                if (xDistance.MagnitudeSquared() < m_xClientData.m_fTriggerRadius * m_xClientData.m_fTriggerRadius) {

                    bAnyInside = true;
                    break;
                }
            }
        }

        if (bAnyInside) {

            if (!IsTriggered()) {

                OnTrigger();
            }

        } else {

            if (IsTriggered()) {

                OnUnTrigger();
            }
        }
    }

    Asura_ServerEntity_Trigger::Update();
}




// match: 0x00E7D5A0
bool Asura_ServerEntity_DebugWaypointTrigger::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const {
    switch (uProperty) {
    case 0x2A6AF24:


        xValue = m_xClientData.m_xPosition;
        return true;
    }



    return Asura_ServerEntity_Trigger::GetProperty(uProperty, xValue, xAdditionalData);


}

// match: 0x00E7D640
void Asura_ServerEntity_DebugWaypointTrigger::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream) {
    Asura_ServerEntity_DebugWaypointTrigger *pxTrigger = new Asura_ServerEntity_DebugWaypointTrigger(70, uGuid);
    if (pxTrigger != NULL) {

        pxTrigger->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E7D720
void Asura_ServerEntity_DebugWaypointTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    int iVersion;
    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);
    int iDummy;
    int iTemp;


    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= CURRENT_VERSION, "Entity version mismatch");
    if (iVersion >= 10) if (iVersion <= 13) {
        xStream >> m_xClientData.m_fTimeToDisplayString;
        xStream >> m_xClientData.m_fR;
        xStream >> m_xClientData.m_fG;
        xStream >> m_xClientData.m_fB;
        xStream >> iTemp;
        m_bAlwaysShowTitle = static_cast<bool>(iTemp != 0);
        xStream >> iTemp;
        m_bUseRadiusTriggering = static_cast<bool>(iTemp != 0);
        xStream >> m_xClientData.m_xPosition;
        xStream >> m_xClientData.m_xOrientation;
        xStream >> m_xTitleString;
        xStream >> m_xStringToDisplay[0];
        xStream >> m_xStringToDisplay[1];
        xStream >> m_xStringToDisplay[2];
        xStream >> m_xStringToDisplay[3];
        xStream >> m_xStringToDisplay[4];
        xStream >> m_xStringToDisplay[5];
        xStream >> m_xStringToDisplay[6];
        xStream >> m_xStringToDisplay[7];
        xStream >> m_xClientData.m_uShapeID;
        xStream >> m_xClientData.m_fTriggerRadius;
        if (iVersion >= 11) {
            xStream >> iTemp;
            m_bUseLookAtTest = static_cast<bool>(iTemp != 0);
        }
        if (iVersion == 12) {
            xStream >> iDummy;
        }
        if (iVersion >= 13) {
            xStream >> m_xClientData.m_uAnimID;
        }
    }
    if (iVersion >= 14) {
        xStream >> m_xClientData.m_fTimeToDisplayString;
        xStream >> m_xClientData.m_fR;
        xStream >> m_xClientData.m_fG;
        xStream >> m_xClientData.m_fB;
        xStream >> m_xClientData.m_xPosition;
        xStream >> m_xClientData.m_xOrientation;
        xStream >> m_xTitleString;
        xStream >> m_xStringToDisplay[0];
        xStream >> m_xStringToDisplay[1];
        xStream >> m_xStringToDisplay[2];
        xStream >> m_xStringToDisplay[3];
        xStream >> m_xStringToDisplay[4];
        xStream >> m_xStringToDisplay[5];
        xStream >> m_xStringToDisplay[6];
        xStream >> m_xStringToDisplay[7];
        xStream >> m_xClientData.m_uShapeID;
        xStream >> m_xClientData.m_uAnimID;
        xStream >> m_xClientData.m_fTriggerRadius;
        xStream >> m_uChunkedFlags;
    }
    if (iVersion < 15) {
        m_bSkin = static_cast<bool>(m_xClientData.m_uAnimID != 0u);
    }
    UpdateClientFlags();
    UpdateClientStrings();
    if (IsActive()) {
        SetAlwaysUpdateClient(true);
        return;
    }
    SetNeverUpdateClient();
}























































































// match: 0x00E7DCC0
void Asura_ServerEntity_DebugWaypointTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);
    const int iVersion = CURRENT_VERSION;
    xStream << iVersion;
    xStream << m_xClientData.m_fTimeToDisplayString;
    xStream << m_xClientData.m_fR;
    xStream << m_xClientData.m_fG;
    xStream << m_xClientData.m_fB;
    xStream << m_xClientData.m_xPosition;
    xStream << m_xClientData.m_xOrientation;
    xStream << m_xTitleString;
    xStream << m_xStringToDisplay[0];
    xStream << m_xStringToDisplay[1];
    xStream << m_xStringToDisplay[2];
    xStream << m_xStringToDisplay[3];
    xStream << m_xStringToDisplay[4];
    xStream << m_xStringToDisplay[5];
    xStream << m_xStringToDisplay[6];
    xStream << m_xStringToDisplay[7];
    xStream << m_xClientData.m_uShapeID;
    xStream << m_xClientData.m_uAnimID;
    xStream << m_xClientData.m_fTriggerRadius;
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xChunkedFlags(m_uChunkedFlags);
    xChunkedFlags.Add(m_uChunkedFlags & 1, 1u);
    xChunkedFlags.Add(m_uChunkedFlags >> 1 & 1, 1u);
    xChunkedFlags.Add(m_uChunkedFlags >> 2 & 1, 1u);
    xChunkedFlags.Add(m_uChunkedFlags >> 3 & 1, 1u);
    xChunkedFlags.Add(m_uChunkedFlags >> 4 & 1, 1u);
    xChunkedFlags.Add(m_uChunkedFlags >> 5 & 1, 1u);
    xStream << xChunkedFlags;
}












// match: 0x00E7DFE0
void Asura_ServerEntity_DebugWaypointTrigger::AddConsoleCommands() {
    Asura_CommandConsole::AddCmd(L"Entity.DebugWaypointTriggers.Enable", Asura_ServerEntity_DebugWaypointTrigger::ConsoleCmd_DebugWaypointTriggerEnable);
    Asura_CommandConsole::AddVar(L"Entity.DebugWaypointTriggers.RenderMessages", &g_bRenderDebugWaypointTriggerMessages);
    Asura_CommandConsole::AddVar(L"Entity.DebugWaypointTriggers.RenderShapes", &g_bRenderDebugWaypointTriggerShapes);
}

// match: 0x00E7E070
bool Asura_ServerEntity_DebugWaypointTrigger::ConsoleCmd_DebugWaypointTriggerEnable(bool bEnable, bool bInterrogate, bool bHelp) {
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Sets whether debug waypoint trigger text should be displayed");
        Asura_CommandConsole::Printf(L"Syntax: Entity.DebugWaypointTriggers.Enable <true | false>");
    } else {
        if (!bInterrogate) {
            Asura_ServerEntity_DebugWaypointTrigger::s_bEnableMessages = bEnable;
        }
        Asura_CommandConsole::Printf(L"Debug Waypoint Trigger: %ls.", Asura_ServerEntity_DebugWaypointTrigger::s_bEnableMessages ? L"enabled" : L"disabled");
    }
    return true;
}








// match: 0x00E7E140
bool Asura_ServerEntity_DebugWaypointTrigger::GetRenderTriggerShapes() {
    return g_bRenderDebugWaypointTriggerShapes;
}

// match: 0x00E7E180
void Asura_ServerEntity_DebugWaypointTrigger::SetAnim(unsigned int uAnim) {
    m_xClientData.m_uAnimID = uAnim;
}
// match: 0x00E7E1D0
void Asura_ServerEntity_DebugWaypointTrigger::SetSkin(unsigned int uSkin) {
    m_xClientData.m_uShapeID = uSkin;
    m_xClientData.m_uFlags = m_xClientData.m_uFlags | 64;
    m_uChunkedFlags = m_uChunkedFlags | 16;
}

// match: 0x00E7E250
void Asura_ServerEntity_DebugWaypointTrigger::SetShape(unsigned int uShape) {
    m_xClientData.m_uShapeID = uShape;
    m_xClientData.m_uAnimID = 0u;
    m_xClientData.m_bSkin = false;
    m_uChunkedFlags = m_uChunkedFlags & 0xFFFFFFEF;
}

// match: 0x00E7E2E0
void Asura_ServerEntity_DebugWaypointTrigger::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed) {
    Asura_Message *pxMsg;
    UpdateClientFlags();
    pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTCREATE, sizeof(Asura_Message_DebugWaypoint_Create), GetClassification(), &m_xClientData);
    if (pxMsg != NULL) {

        if (bSendGuaranteed) {

            pxMsg->UseGuaranteedDelivery();
        }

        Send(pxMsg, 2u);
    }
}

// match: 0x00E7E3A0
void Asura_ServerEntity_DebugWaypointTrigger::MakeClientUpdateMessage() {
    Asura_Message *pxMsg;
    UpdateClientFlags();
    pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Asura_Message_DebugWaypoint_ClientUpdate), GetClassification(), &m_xClientData.m_uFlags);
    if (pxMsg != NULL) {

        Send(pxMsg, 2u);
    }
}

// match: 0x00E7E440
void Asura_ServerEntity_DebugWaypointTrigger::UpdateClientFlags() {
    m_xClientData.m_uFlags = 0u;
    m_xClientData.m_bUseRadiusTriggering = m_uChunkedFlags & 1;
    m_xClientData.m_bHidden = (m_uUnchunkedFlags >> 1) & 1;
    m_xClientData.m_bAlwaysShowTitle = (m_uChunkedFlags >> 1) & 1;
    m_xClientData.m_bUseLookAtTest = (m_uChunkedFlags >> 2) & 1;
    m_xClientData.m_bUseLOSOcclusion = (m_uChunkedFlags >> 3) & 1;
    m_xClientData.m_bSkin = (m_uChunkedFlags >> 4) & 1;
    m_xClientData.m_bActive = IsActive();
    m_xClientData.m_bDisplayOnHUD = (m_uChunkedFlags >> 5) & 1;
}

// match: 0x00E7E650
void Asura_ServerEntity_DebugWaypointTrigger::UpdateClientStrings() {
    int i;
    Asura_PrintfToBfr(m_xClientData.m_szTitle, "%s", 41u, true, m_xTitleString.GetString());
    for (i = 0; i < 8; i++) {

        Asura_PrintfToBfr(m_xClientData.m_szText[i], "%s", 41u, true, m_xStringToDisplay[i].GetString());
    }
}
// data: 0x01BA3630
Asura_DebugWaypointTrigger_Message Asura_DebugWaypointTrigger_Messages::s_axDebugMessages[128];









// match: 0x00E7E730
void Asura_DebugWaypointTrigger_Messages::Reset() {
    Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages = 0;
}

// match: 0x00E7E770
void Asura_DebugWaypointTrigger_Messages::Render(int iFontHandle) {
    Asura_DebugWaypointTrigger_Messages::SetFont(iFontHandle);
    Asura_DebugWaypointTrigger_Messages::Render();
}

// match: 0x00E7E810
void Asura_DebugWaypointTrigger_Messages::Render() {
    if (Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages > 0) {
        if (Asura_DebugWaypointTrigger_Messages::s_iFontHandle == -1) {
            Asura_Font_System::SetFontToDefault();
        } else {
            Asura_Font_System::SetFont(Asura_DebugWaypointTrigger_Messages::s_iFontHandle);
        }
        const float fFontHeight = Asura_Font_System::GetFontHeight();
        for (int i = 0; i < Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages; i++) {
            Asura_DebugWaypointTrigger_Message *pxMsg = &Asura_DebugWaypointTrigger_Messages::s_axDebugMessages[i];
            Asura_Font_System::Print(pxMsg->xScreenPos[0u], pxMsg->xScreenPos[1u] + pxMsg->fYOffset * fFontHeight, 1.0f, pxMsg->uColor, 0u, pxMsg->szString);
        }
        Asura_Render::FlushDisplay();
        Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages = 0;
    }
}









// match: 0x00E7E990
void Asura_DebugWaypointTrigger_Messages::BufferDebugMessage(const Asura_Vector_3 &xScreenPos, const float fYOffset, unsigned int uColor, char *szString) {
    Asura_DebugWaypointTrigger_Message *pxMsg;
    if (Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages < 128) {
        pxMsg = &Asura_DebugWaypointTrigger_Messages::s_axDebugMessages[Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages];
        pxMsg->xScreenPos[0u] = xScreenPos[0u];
        pxMsg->xScreenPos[1u] = xScreenPos[1u];
        pxMsg->fYOffset = fYOffset;
        pxMsg->uColor = uColor;
        pxMsg->szString = szString;
        Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages = Asura_DebugWaypointTrigger_Messages::s_iNumDebugMessages + 1;
    }
}




// match: 0x00E7EA90
bool Asura_Message_DebugWaypoint_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification) {
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");

        unsigned char ucNumFields = static_cast<unsigned char>(Asura_Message_DebugWaypoint_ClientUpdate::GetNumFields());

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 4);
        Asura_Message_DebugWaypoint_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }
    return false;
}


// match: 0x00E7EC30
void Asura_Message_DebugWaypoint_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg) {
    Asura_Message_DebugWaypoint_ClientUpdate xDummy;
    pxNetMsg->RegisterBitfieldFieldBits("m_uFlags", Asura_FieldType_uint_Bitfield, static_cast<char *>(static_cast<void *>(&xDummy.m_uFlags)) - static_cast<char *>(static_cast<void *>(&xDummy)), 32u, 8u, 0, Asura_Threshold_AnyChange, NULL);
}
