#include "Network/Online/Asura_Chat.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_FriendsList.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_NetTransport_System.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_SortAndSearch.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_StringBuffer.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_LogFile.h"
#include "Debugging/Asura_DebugText.h"

// data: 0x01BCEDD0
unsigned int Asura_Chat_Text_Data::s_uMagicNumber = 0;
// data: 0x01BCEDBB
bool Asura_Chat_System::s_bInitialised = false;
// data: 0x01BCEDC4
bool Asura_Chat_System::s_bShowDebugOutput = false;
// data: 0x01BCEDC8
Asura_Lobby *Asura_Chat_System::s_pxLobby = NULL;
// data: 0x01BCEDB8
unsigned char Asura_Chat_System::s_aucLocalPlayerActiveChannel[2] = { 0, 0 };
// data: 0x01A2F588
unsigned int Asura_Chat_System::s_uLocalPlayerMuteFlagsBitIndex = 0xFFFFFFFF;
// data: 0x01BCEDBC
void (__cdecl *Asura_Chat_System::s_pfnProjectTextMessageCallback)(const Asura_Chat_Text_Data &) = NULL;
// data: 0x01BCEDC0
const wchar_t *(__cdecl *Asura_Chat_System::s_pfnProjectTextFormatCallback)(const Asura_Chat_Text_Data &) = NULL;
// data: 0x01BCEDBA
bool Asura_Chat_System::s_bNewTextAvailable = false;
// data: 0x01BCEDD4
Asura_Chat_Text_Data *Asura_Chat_System::s_paxIncomingData = NULL;
// data: 0x01BCEDC5
bool Asura_Chat_System::s_bSendingOutgoingData = false;
// data: 0x01BCEDDC
unsigned int Asura_Chat_System::s_uLastOutgoingDataSendTime = 0;
// data: 0x01BCEDD8
unsigned int Asura_Chat_System::s_uLastHistoryEntry = 0;
// data: 0x01BCEDE0
unsigned int Asura_Chat_System::s_uNumMessages = 0;
// data: 0x01BCEDCC
Asura_Chat_System *Asura_Chat_System::s_pxInstance = NULL;


































class Asura_Lobby_PlayerIndexMap {
public:
    struct Data {
        /* 0x0000 */ int m_iPlayerID;
        /* 0x0004 */ unsigned int m_uPlayerIndex;
    };
    // match: 0x0108FB40
    Asura_Lobby_PlayerIndexMap(const Asura_Lobby *pxLobby)
        : m_pxLobby(pxLobby), m_uNumPlayers(0u), m_uLocalPlayerBitIndex(0u)
    {
        Refresh();
    }
    // match: 0x0108FBC0
    void Refresh() {
        m_uNumPlayers = 0u;
        m_uLocalPlayerBitIndex = 0xFFFFFFFF;
        if (m_pxLobby == NULL) {
            return;
        }
        m_uNumPlayers = m_pxLobby->GetNumPlayers();
        unsigned int uLocalPlayerIndex = 0xFFFFFFFF;
        for (unsigned int u = 0u; u < m_uNumPlayers; u++) {
            const Asura_Lobby_Player &xPlayer = m_pxLobby->GetPlayerByIndex(u);
            m_axPlayerData[u].m_iPlayerID = xPlayer.GetID().AsInt();
            m_axPlayerData[u].m_uPlayerIndex = u;
            if (xPlayer.IsLocalPlayer()) {
                uLocalPlayerIndex = u;
            }
        }
        if (m_uNumPlayers > 1u) {
            Asura_SortAndSearch::Quicksort<Asura_Lobby_PlayerIndexMap::Data>(m_axPlayerData, m_uNumPlayers, Asura_Lobby_PlayerIndexMap::ComparePlayerData);
        }
        for (unsigned int u = 0u; u < m_uNumPlayers; u++) {
            if (m_axPlayerData[u].m_uPlayerIndex == uLocalPlayerIndex) {
                m_uLocalPlayerBitIndex = u;
            }
        }
    }
    // match: 0x0108FDE0
    unsigned int GetPlayerIndex(unsigned int uBitIndex) const {
        if (uBitIndex < m_uNumPlayers) {
            return m_axPlayerData[uBitIndex].m_uPlayerIndex;
        }







        ASURA_ASSERT(0, "Invalid bit index");
        return 0u;
    }
    // match: 0x0108FEB0
    unsigned int GetLocalPlayerBitIndex() const { return m_uLocalPlayerBitIndex; }
private:
    // match: 0x0108FEF0
    static int ComparePlayerData(const void *pData1, const void *pData2) {
        const Asura_Lobby_PlayerIndexMap::Data *pxData1 = static_cast<const Asura_Lobby_PlayerIndexMap::Data *>(pData1);
        const Asura_Lobby_PlayerIndexMap::Data *pxData2 = static_cast<const Asura_Lobby_PlayerIndexMap::Data *>(pData2);
        const int iPlayerID1 = pxData1->m_iPlayerID;
        const int iPlayerID2 = pxData2->m_iPlayerID;
        if (iPlayerID1 == iPlayerID2) {
            return 0;
        }
        return (iPlayerID1 < iPlayerID2) ? -1 : 1;
    }
    /* 0x0000 */ Asura_Lobby_PlayerIndexMap::Data m_axPlayerData[12];
    /* 0x0060 */ const Asura_Lobby *const m_pxLobby;
    /* 0x0064 */ unsigned int m_uNumPlayers;
    /* 0x0068 */ unsigned int m_uLocalPlayerBitIndex;
};






// data: 0x01BCEDFC
Asura_Chat_Data Asura_Chat_System::s_xLocalPlayerData; // dynamic initializer 0x018C71B0






// data: 0x01BCEE08
Asura_Chat_Text_Data Asura_Chat_System::s_xOutgoingData; // dynamic initializer 0x018C7200





















// match: 0x0108DCD0
// Asura_Chat_Text_Data::operator=
Asura_Chat_Text_Data &Asura_Chat_Text_Data::operator=(const Asura_Chat_Text_Data &xOther)
{
    unsigned int uMaxCopyable;
    const wchar_t *wszName;
    m_uUsedTextLength = xOther.m_uUsedTextLength;
    m_xSenderID = xOther.m_xSenderID;
    m_ucSendChannel = xOther.m_ucSendChannel;
    m_bDedicatedServer = xOther.m_bDedicatedServer;
    uMaxCopyable = Asura_Maths::Min<unsigned int>(m_uAvailableTextLength - 1, xOther.m_uUsedTextLength);
    if (uMaxCopyable > 0u) {
        m_uChecksum = xOther.m_uChecksum;
        Asura_Mem::Copy(m_awcText, xOther.m_awcText, uMaxCopyable * sizeof(wchar_t));
        m_awcText[uMaxCopyable] = 0;
    } else {
        m_uChecksum = 0u;
        m_awcText[0] = 0;
    }

    if (m_bDedicatedServer) {


        Asura_StringUtil::Copy(m_awcSenderName, L"SERVER", 32u);
    } else {
        wszName = Asura_Chat_System::FindMessageSender(xOther.m_xSenderID);



        ASURA_ASSERT(wszName, "Couldn't find sender name");
        if (wszName != NULL) {
            Asura_PrintfToBfr(m_awcSenderName, L"%s", 32u, true, wszName);
        } else {
            m_awcSenderName[0] = 0;
        }
    }
    return *this;
}
// match: 0x0108DEE0
const wchar_t *Asura_Chat_Text_Data::GetSenderName()
{
    if (m_awcSenderName[0]) {
        return m_awcSenderName;
    }
    return Asura_Chat_System::FindMessageSender(m_xSenderID);
}
// match: 0x0108DF60
bool Asura_Chat_Text_Data::PrepareForSend()
{
    m_bDedicatedServer = Asura_Lobby_System::IsHostingDedicatedServer();
    m_uUsedTextLength = Asura_StringUtil::GetLength(m_awcText);
    m_uChecksum = Asura_NetTransport_System::ComputeChecksum(m_awcText, m_uUsedTextLength);
    m_ucSendChannel = static_cast<unsigned char>(Asura_Chat_System::GetLocalPlayersActiveChannel(ASURA_CHAT_TEXT));
    return IsValid(-1);
}
// match: 0x0108E060
bool Asura_Chat_Text_Data::IsValid(int iSize) const
{
    if (m_uMagicNumber == 61456u && m_uUsedTextLength != 0u && m_uChecksum != 0u) {
        if (m_uChecksum == Asura_NetTransport_System::ComputeChecksum(m_awcText, m_uUsedTextLength)) {
            return (iSize == -1) ? true : (iSize == GetSize());
        }
    }
    return false;
}






// match: 0x0108E1A0
void Asura_Chat_Text_Data::SetUsedTextLength(unsigned int uLength)
{
    ASURA_ASSERT(m_uUsedTextLength <= m_uAvailableTextLength, "Potential buffer overflow");
    m_uUsedTextLength = Asura_Maths::Min<unsigned int>(uLength, m_uAvailableTextLength);
}
// match: 0x0108E270
void Asura_Chat_Text_Data::Set(const wchar_t *wszMessage, unsigned char ucChannel)
{
    unsigned int uUsed = Asura_PrintfToBfr(GetTextPtr(), L"%s", GetAvailableTextLength(), true, wszMessage);
    SetUsedTextLength(uUsed);
    PrepareForSend();
    m_ucSendChannel = ucChannel;
}

// match: 0x0108E390
void Asura_Chat_Text_Data::SetMagicNumber(unsigned int uMagicNumber)
{
    ASURA_ASSERT(s_uMagicNumber == 0 || uMagicNumber == 0, "Already set");
    if (Asura_Chat_Text_Data::s_uMagicNumber == 0u || uMagicNumber == 0u) {
        Asura_Chat_Text_Data::s_uMagicNumber = uMagicNumber;
    }
} // pdbx: the closing brace's line entry is line 284
// pdbx: overlap: the first line entry of Asura_Chat_System::Asura_Chat_System is line 292, but line 298 is the first free one
// match: 0x0108E460
// Asura_Chat_System::Asura_Chat_System
Asura_Chat_System::Asura_Chat_System()
{
    Asura_NetAPIManager::InstanceHelper::Set<Asura_Chat_System>(Asura_Chat_System::s_pxInstance, this);
} // pdbx: the closing brace's line entry is line 294
// pdbx: overlap: the first line entry of Asura_Chat_System::~Asura_Chat_System is line 297, but line 305 is the first free one
// match: 0x0108E680
// Asura_Chat_System::~Asura_Chat_System
Asura_Chat_System::~Asura_Chat_System()
{
    Asura_NetAPIManager::InstanceHelper::Clear<Asura_Chat_System>(Asura_Chat_System::s_pxInstance);
} // pdbx: the closing brace's line entry is line 299
// pdbx: overlap: the first line entry of Asura_Chat_System::Initialise is line 302, but line 312 is the first free one
// match: 0x0108E6E0
// Asura_Chat_System::Initialise
void Asura_Chat_System::Initialise()
{
    if (!Asura_Chat_System::s_bInitialised) {

        ASURA_ASSERT(s_pxInstance, "");
        Asura_Chat_System::s_bInitialised = true;
        Asura_Chat_System::s_xLocalPlayerData.Clear();
        Asura_Chat_System::s_uLocalPlayerMuteFlagsBitIndex = 0xFFFFFFFF;
        Asura_Chat_System::s_uNumMessages = 0u;





        ASURA_ASSERT(!s_paxIncomingData, "Memory leak");
        Asura_Chat_System::s_paxIncomingData = new Asura_Chat_Text_Data[5];
        const Asura_NetPlayerID *pxPlayer = Asura_NetworkUtilities::GetLocalPlayerID();


        ASURA_ASSERT(pxPlayer || Asura_Lobby_System::IsHostingDedicatedServer(), "Couldn't get local PlayerID");
        Asura_Chat_System::s_xOutgoingData.Reset(pxPlayer);
        Asura_Chat_System::s_pxInstance->API_Initialise();
    }
} // pdbx: the closing brace's line entry is line 326
// pdbx: overlap: the first line entry of Asura_Chat_System::Shutdown is line 329, but line 331 is the first free one
// match: 0x0108EB20
// Asura_Chat_System::Shutdown
void Asura_Chat_System::Shutdown()
{
    if (Asura_Chat_System::s_bInitialised) {
        Asura_Chat_System::s_pxInstance->API_Shutdown();


        ASURA_ASSERT(!s_pxLobby, "Should be no lobby");
        Asura_Chat_System::s_pxLobby = NULL;


        delete[] Asura_Chat_System::s_paxIncomingData;
        Asura_Chat_System::s_paxIncomingData = NULL;

        Asura_Chat_System::s_uNumMessages = 0u;


        Asura_Chat_System::s_bInitialised = false;
    }
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ClearHistory is line 354, but line 351 is the first free one
// match: 0x0108EC50
// Asura_Chat_System::ClearHistory
void Asura_Chat_System::ClearHistory()
{
    unsigned int u;
    if (Asura_Chat_System::s_bInitialised) {
        for (u = 0u; u < 5u; u = u + 1) {
            Asura_Chat_System::s_paxIncomingData[u].Reset(NULL);
        }
        Asura_Chat_System::s_uNumMessages = 0u;
        Asura_Chat_System::s_bNewTextAvailable = false;

    }
}













// match: 0x0108ECF0
// Asura_Chat_System::SetLobby
void Asura_Chat_System::SetLobby(Asura_Lobby *pxLobby)
{
    ASURA_ASSERT(!s_pxLobby || !pxLobby, "Lobby already exists");
    Asura_Chat_System::s_pxLobby = pxLobby;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::Update is line 384, but line 381 is the first free one
// match: 0x0108EDA0
// Asura_Chat_System::Update
void Asura_Chat_System::Update()
{
    if (Asura_Chat_System::s_bInitialised) {
        Asura_Chat_System::s_pxInstance->API_Update();
        const bool bHasMicrophone = Asura_Chat_System::IsMicrophoneAttached();
        if (bHasMicrophone != Asura_Chat_System::s_xLocalPlayerData.m_bIsMicrophoneAttached) {

            Asura_Chat_System::s_xLocalPlayerData.m_bIsMicrophoneAttached = bHasMicrophone;
            Asura_Chat_System::SetLocalPlayerDataChanged(2u);
        }


        Asura_Chat_System::RefreshLocalMuteFlags();

        Asura_Chat_System::UpdateDebugOutput();
    }
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ConsoleCmd_IsLocalPlayerTalking is line 405, but line 402 is the first free one
// match: 0x0108EEB0
// Asura_Chat_System::ConsoleCmd_IsLocalPlayerTalking
bool Asura_Chat_System::ConsoleCmd_IsLocalPlayerTalking(bool bHelp)
{
    if (!bHelp) {
        const Asura_NetPlayerID *pxLocalPlayerID = Asura_NetworkUtilities::GetLocalPlayerID();
        bool bPlayerTalking = (pxLocalPlayerID != NULL) && Asura_Chat_System::IsPlayerTalking(*pxLocalPlayerID);
        Asura_CommandConsole::PrintRaw(bPlayerTalking ? L"1" : L"0");
    }
    return true;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ConsoleCmd_IsLocalMicrophoneAttached is line 417, but line 418 is the first free one
// match: 0x0108F000
// Asura_Chat_System::ConsoleCmd_IsLocalMicrophoneAttached
bool Asura_Chat_System::ConsoleCmd_IsLocalMicrophoneAttached(bool bHelp)
{
    if (!bHelp) {
        Asura_CommandConsole::PrintRaw(Asura_Chat_System::IsMicrophoneAttached() ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 424
// pdbx: overlap: the first line entry of Asura_Chat_System::ConsoleCmd_GetLocalPlayersActiveChannel is line 427, but line 428 is the first free one
// match: 0x0108F090
// Asura_Chat_System::ConsoleCmd_GetLocalPlayersActiveChannel
bool Asura_Chat_System::ConsoleCmd_GetLocalPlayersActiveChannel(unsigned int uChatType, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Gets the local player's active (i.e. outgoing) channel for chat. Argument must be supplied: 0 = Voice, 1 = Text.");
        if (bInterrogate) {
            if (uChatType < 2u) {
                Asura_CommandConsole::Printf("Channel for %s is %d", (uChatType == 0) ? "Voice" : "Text", Asura_Chat_System::s_aucLocalPlayerActiveChannel[uChatType]);
            } else {
                Asura_CommandConsole::Printf("Channel type %d is invalid - must be 0 (Voice) or 1 (Text).", uChatType);
            }
        }
    } else {
        if (uChatType < 2u) {
            Asura_CommandConsole::Printf("%d", Asura_Chat_System::s_aucLocalPlayerActiveChannel[uChatType]);
        }
    }
    return true;
}
// match: 0x0108F190
// Asura_Chat_System::ConsoleCmd_SendMessageOnActiveChannel
bool Asura_Chat_System::ConsoleCmd_SendMessageOnActiveChannel(const wchar_t *wszText, bool bHelp, bool bInterrogate)
{
    if (bHelp || bInterrogate) { // RULE-EXCEPTION: R17, original empty help branch emits jmp before else
    } else {
        float fTimeToNextSend = 0.0f;
        if (!Asura_Chat_System::SendTextOnActiveChannel(wszText, fTimeToNextSend)) {
            if (fTimeToNextSend > 0.0f) {
                Asura_CommandConsole::Printf("You must wait %.2f more seconds before sending", fTimeToNextSend);
            } else {
                Asura_CommandConsole::Printf("Still sending previous message");
            }
        }
    }
    return true;
}
// match: 0x0108F2A0
// Asura_Chat_System::ConsoleCmd_GetMessageText
bool Asura_Chat_System::ConsoleCmd_GetMessageText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    bool bResult = true;
    if (bHelp || bInterrogate) { // RULE-EXCEPTION: R17, original empty help branch emits jmp before else
    } else {
        const Asura_Chat_Text_Data *szData = Asura_Chat_System::GetMessageA(uIndex);
        Asura_CommandConsole::PrintRaw(szData ? szData->GetText() : L"");
        bResult = szData != NULL;
    }
    return bResult;
}
// match: 0x0108F3A0
// Asura_Chat_System::ConsoleCmd_GetMessageSender
bool Asura_Chat_System::ConsoleCmd_GetMessageSender(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    bool bResult = false;
    if (bHelp || bInterrogate) { // RULE-EXCEPTION: R17, original empty help branch emits jmp before else
    } else {
        const Asura_Chat_Text_Data *szData = Asura_Chat_System::GetMessageA(uIndex);
        Asura_CommandConsole::PrintRaw(szData ? szData->GetSenderName() : L"");
        bResult = szData != NULL;
    }
    return bResult;
}




























// match: 0x0108F4A0
// Asura_Chat_System::ConsoleCmd_GetTextBlob
bool Asura_Chat_System::ConsoleCmd_GetTextBlob(unsigned int, bool bInterrogate, bool bHelp)
{
    bool bResult = false;
    if (bHelp || bInterrogate) { // RULE-EXCEPTION: R17, original empty help branch emits jmp before else
    } else {











        ASURA_ASSERT(false, "Project needs to define ASURA_CHAT_USE_TEXT_BLOB");
    }
    return bResult;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ConsoleCmd_ConsumeMessage is line 542, but line 540 is the first free one
// match: 0x0108F560
// Asura_Chat_System::ConsoleCmd_ConsumeMessage
bool Asura_Chat_System::ConsoleCmd_ConsumeMessage(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Sends the message in the outgoing buffer (if it is not empty)");
    } else {
        if (Asura_Chat_System::s_bInitialised) {

            if (Asura_Chat_System::s_xOutgoingData.PrepareForSend()) {

                Asura_Chat_System::s_uLastOutgoingDataSendTime = Asura_Timers::GetMSecsSinceStart();
                Asura_Chat_System::s_bSendingOutgoingData = true;
            }
        }
    }

    return true;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ConsoleCmd_ClearMessage is line 563, but line 560 is the first free one
// match: 0x0108F600
// Asura_Chat_System::ConsoleCmd_ClearMessage
bool Asura_Chat_System::ConsoleCmd_ClearMessage(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Clears the message from the outgoing buffer (if it is not being sent)");
    } else {

        if (!Asura_Chat_System::s_bSendingOutgoingData) {

            Asura_Chat_System::s_xOutgoingData.Reset(NULL);
        }
    }

    return true;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ConsoleCmd_ClearNewTextAvailable is line 580, but line 577 is the first free one
// match: 0x0108F680
// Asura_Chat_System::ConsoleCmd_ClearNewTextAvailable
bool Asura_Chat_System::ConsoleCmd_ClearNewTextAvailable(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, original empty help branch emits jmp before else
    } else {

        Asura_Chat_System::ClearNewTextAvailable();
    }

    return true;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ConsoleCmd_IsNewTextAvailable is line 593, but line 590 is the first free one
// match: 0x0108F6E0
// Asura_Chat_System::ConsoleCmd_IsNewTextAvailable
bool Asura_Chat_System::ConsoleCmd_IsNewTextAvailable(bool bHelp)
{
    if (bHelp) { // RULE-EXCEPTION: R17, original empty help branch emits jmp before else
    } else {

        Asura_CommandConsole::PrintRaw(Asura_Chat_System::IsNewTextAvailable() ? L"1" : L"0");
    }

    return true;
}


// match: 0x0108F770
// Asura_Chat_System::SetLocalPlayerDataChanged
void Asura_Chat_System::SetLocalPlayerDataChanged(unsigned int uDataFlags)
{
    Asura_Lobby_System::ChatLocalPlayerDataChangedCallback(uDataFlags);



}






// match: 0x0108F7C0
// Asura_Chat_System::BuildLocalMuteFlags
void Asura_Chat_System::BuildLocalMuteFlags(Asura_Lobby_MuteFlags &xMuteFlag)
{
    xMuteFlag.Clear();
    if (Asura_Chat_System::s_pxLobby != NULL) {
        Asura_Lobby_PlayerIndexMap xIndexMap(Asura_Chat_System::s_pxLobby);
        for (unsigned int uBitIndex = 0u; uBitIndex < Asura_Chat_System::s_pxLobby->GetNumPlayers(); uBitIndex++) {
            const unsigned int uPlayerIndex = xIndexMap.GetPlayerIndex(uBitIndex);






            ASURA_ASSERT(uPlayerIndex < s_pxLobby->GetNumPlayers(), "Invalid player index!");
            const Asura_Lobby_Player &xPlayer = Asura_Chat_System::s_pxLobby->GetPlayerByIndex(uPlayerIndex);
            const bool bMutedOrBlocked = xPlayer.IsMuted() || Asura_FriendsList::IsPlayerBlocked(xPlayer);
            if (bMutedOrBlocked) {
                xMuteFlag.SetFlag(uBitIndex);
            }
        }
        Asura_Chat_System::s_uLocalPlayerMuteFlagsBitIndex = xIndexMap.GetLocalPlayerBitIndex();
    }
}
// pdbx: overlap: the first line entry of Asura_Chat_System::RefreshLocalMuteFlags is line 652, but line 649 is the first free one
// match: 0x0108FF70
// Asura_Chat_System::RefreshLocalMuteFlags
void Asura_Chat_System::RefreshLocalMuteFlags()
{
    Asura_Lobby_MuteFlags xNewMuteFlags;
    Asura_Chat_System::BuildLocalMuteFlags(xNewMuteFlags);
    if (xNewMuteFlags != Asura_Chat_System::s_xLocalPlayerData.GetMuteFlags()) {
        Asura_Chat_System::s_xLocalPlayerData.m_xMuteFlags = xNewMuteFlags;
        Asura_Chat_System::SetLocalPlayerDataChanged(4u);
    }
}
// pdbx: overlap: the first line entry of Asura_Chat_System::UpdateDebugOutput is line 664, but line 661 is the first free one
// match: 0x01090190
// Asura_Chat_System::UpdateDebugOutput
void Asura_Chat_System::UpdateDebugOutput()
{
    if (Asura_Chat_System::s_bInitialised) {
        unsigned int uX = 5u;
        unsigned int uY = 8u;
        if (Asura_Chat_System::s_bShowDebugOutput) {
            if (Asura_Chat_System::s_pxLobby != NULL) {
                for (unsigned int u = 0u; u < Asura_Chat_System::s_pxLobby->GetNumPlayers(); u++) {
                    Asura_Lobby_Player &xPlayer = Asura_Chat_System::s_pxLobby->GetPlayerByIndex(u);
                    bool bMutedLocal = xPlayer.GetChatData().GetMuteFlags().GetFlag(Asura_Chat_System::s_uLocalPlayerMuteFlagsBitIndex);
                    Asura_StringBuffer<256> xBuffer("%d: %S - Team %d - GUID %d %s%s- Voice.CHs 0x%02x Text.CHs 0x%02x %s%s%s%s", ASURA_FORMATSTRING, xPlayer.GetID().AsInt(), xPlayer.GetName(), xPlayer.GetTeamIndex(), xPlayer.GetClientGuid(), xPlayer.IsLocalPlayer() ? "- Local " : "", (Asura_Chat_System::s_pxLobby && xPlayer.GetID() == Asura_Chat_System::s_pxLobby->GetHostID()) ? "- Host " : "", xPlayer.GetChatData().GetChannels(ASURA_CHAT_VOICE), xPlayer.GetChatData().GetChannels(ASURA_CHAT_TEXT), xPlayer.IsMuted() ? "- [Locally Muted] " : "", bMutedLocal ? "- [Muted Local Player] " : "", xPlayer.GetChatData().IsMicrophoneAttached() ? "- [MIC] " : "", Asura_Chat_System::IsPlayerTalking(xPlayer.GetPlayerID()) ? "- [Talking] " : "");
                    if (xPlayer.GetChatData().GetMuteFlags().AsUInt() != 0) {
                        Asura_StringBuffer<64> xMuteBuffer("- Mute 0x%x", ASURA_FORMATSTRING, xPlayer.GetChatData().GetMuteFlags().AsUInt());
                        xBuffer += xMuteBuffer.GetString();
                    }
                    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, xBuffer.GetString());
                }
            }
            uY++;
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Local Player Active Voice Channel: 0x%02x", 1 << Asura_Chat_System::s_aucLocalPlayerActiveChannel[ASURA_CHAT_VOICE]);
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Local Player Active Text Channel: 0x%02x", 1 << Asura_Chat_System::s_aucLocalPlayerActiveChannel[ASURA_CHAT_TEXT]);
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Local Player Mute index: %d", Asura_Chat_System::s_uLocalPlayerMuteFlagsBitIndex);
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "New Text Available: %s", Asura_Chat_System::s_bNewTextAvailable ? "[Yes]" : "[No]");
            uY++;
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Outgoing Text Buffer");
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "%S\n (%d/%d)", Asura_Chat_System::s_xOutgoingData.GetText(), Asura_Chat_System::s_xOutgoingData.GetAvailableTextLength(), Asura_Chat_System::s_xOutgoingData.GetUsedTextLength());
            uY++;
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Incoming Text Buffer");
            for (unsigned int u = 0u; u < 5u; u++) {
                Asura_Chat_Text_Data &xData = Asura_Chat_System::s_paxIncomingData[u];
                if (!xData.IsValid(-1)) {
                    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "%d/%d: [Empty]", u, 5);
                } else {
                    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "%d/%d: %S\n (%d/%d) %s", u, 5, xData.GetText(), xData.GetAvailableTextLength(), xData.GetUsedTextLength(), u == Asura_Chat_System::s_uLastHistoryEntry ? "<- Last Entry" : "");
                }
            }
        }
    }
}
// pdbx: overlap: the first line entry of Asura_Chat_System::AddConsoleCmdsAndVars is line 774, but line 776 is the first free one
// match: 0x01090CD0
// Asura_Chat_System::AddConsoleCmdsAndVars
void Asura_Chat_System::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Network.Chat.IsLocalPlayerTalking", Asura_Chat_System::ConsoleCmd_IsLocalPlayerTalking);
    Asura_CommandConsole::AddCmd(L"Network.Chat.IsLocalMicAttached", Asura_Chat_System::ConsoleCmd_IsLocalMicrophoneAttached);
    Asura_CommandConsole::AddCmd(L"Network.Chat.GetLocalActiveChannel", Asura_Chat_System::ConsoleCmd_GetLocalPlayersActiveChannel);
    Asura_CommandConsole::AddVar(L"Network.Chat.ShowDebug", &Asura_Chat_System::s_bShowDebugOutput);
    Asura_CommandConsole::AddCmd(L"Network.Chat.SendMessageOnActiveChannel", Asura_Chat_System::ConsoleCmd_SendMessageOnActiveChannel);
    Asura_CommandConsole::AddCmd(L"Network.Chat.GetMessageText", Asura_Chat_System::ConsoleCmd_GetMessageText);
    Asura_CommandConsole::AddCmd(L"Network.Chat.GetMessageSender", Asura_Chat_System::ConsoleCmd_GetMessageSender);

    Asura_CommandConsole::AddCmd(L"Network.Chat.GetTextBlob", Asura_Chat_System::ConsoleCmd_GetTextBlob);

    Asura_CommandConsole::AddCmd(L"Network.Chat.ConsumeMessage", Asura_Chat_System::ConsoleCmd_ConsumeMessage);
    Asura_CommandConsole::AddCmd(L"Network.Chat.ClearMessage", Asura_Chat_System::ConsoleCmd_ClearMessage);
    Asura_CommandConsole::AddCmd(L"Network.Chat.IsNewTextAvailable", Asura_Chat_System::ConsoleCmd_IsNewTextAvailable);
    Asura_CommandConsole::AddCmd(L"Network.Chat.ClearNewTextAvailable", Asura_Chat_System::ConsoleCmd_ClearNewTextAvailable);

    Asura_CommandConsole::AddVar(L"Network.Chat.OutgoingMessage", Asura_Chat_System::s_xOutgoingData.GetTextPtr(), Asura_Chat_System::s_xOutgoingData.GetAvailableTextLength());
    Asura_CommandConsole::AddVar(L"Network.Chat.IsSendingMessage", &Asura_Chat_System::s_bSendingOutgoingData).MakeReadOnly();

}
// pdbx: overlap: the first line entry of Asura_Chat_System::AddPlayer is line 803, but line 800 is the first free one
// match: 0x01090E70
// Asura_Chat_System::AddPlayer
void Asura_Chat_System::AddPlayer(const Asura_NetPlayerID &xPlayerID)
{
    Asura_Chat_System::s_pxInstance->API_AddPlayer(xPlayerID);
} // pdbx: the closing brace's line entry is line 805
// pdbx: overlap: the first line entry of Asura_Chat_System::RemovePlayer is line 808, but line 807 is the first free one
// match: 0x01090EE0
// Asura_Chat_System::RemovePlayer
void Asura_Chat_System::RemovePlayer(const Asura_NetPlayerID &xPlayerID)
{
    Asura_Chat_System::s_pxInstance->API_RemovePlayer(xPlayerID);
} // pdbx: the closing brace's line entry is line 810
// pdbx: overlap: the first line entry of Asura_Chat_System::ConnectLocalPlayerToChannel is line 813, but line 814 is the first free one










































































// match: 0x01090F50
// Asura_Chat_System::ConnectLocalPlayerToChannel
bool Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_TYPE eType, unsigned char ucChannel)
{
    if (eType == ASURA_CHAT_ALL) {
        bool bResult = true;
        int eLocalType = ASURA_CHAT_NUM_TYPES;
        while (--eLocalType >= 0) {
            bResult &= Asura_Chat_System::ConnectLocalPlayerToChannel(static_cast<ASURA_CHAT_TYPE>(eLocalType), ucChannel);
        }
        return bResult;
    }





    ASURA_ASSERT(eType < ASURA_CHAT_NUM_TYPES, "Invalid chat type");
    ASURA_ASSERT(ucChannel < ASURA_CHAT_MAX_CHANNELS, "Invalid voice channel");
    bool bResult = false;
    if (eType < ASURA_CHAT_NUM_TYPES && ucChannel < ASURA_CHAT_MAX_CHANNELS) {
        unsigned char ucBitMask = static_cast<unsigned char>(1 << ucChannel);
        unsigned char ucChannels = Asura_Chat_System::GetLocalPlayersConnectedChannels(eType);
        ucChannels = static_cast<unsigned char>(ucChannels | ucBitMask);
        if (Asura_Chat_System::s_xLocalPlayerData.m_aucDataChannels[eType] != ucChannels) {
            Asura_Chat_System::s_xLocalPlayerData.m_aucDataChannels[eType] = ucChannels;
            Asura_Chat_System::SetLocalPlayerDataChanged(16u);
            bResult = true;
        }
    }
    return bResult;
}









// match: 0x01091130
// Asura_Chat_System::DisconnectLocalPlayerFromChannel
bool Asura_Chat_System::DisconnectLocalPlayerFromChannel(ASURA_CHAT_TYPE eType, unsigned char ucChannel)
{
    if (eType == ASURA_CHAT_ALL) {
        bool bResult = true;
        int eLocalType = ASURA_CHAT_NUM_TYPES;
        while (--eLocalType >= 0) {
            bResult &= Asura_Chat_System::DisconnectLocalPlayerFromChannel(static_cast<ASURA_CHAT_TYPE>(eLocalType), ucChannel);
        }
        return bResult;
    }





    ASURA_ASSERT(eType < ASURA_CHAT_NUM_TYPES, "Invalid chat type");
    ASURA_ASSERT(ucChannel < ASURA_CHAT_MAX_CHANNELS, "Invalid voice channel");
    bool bResult = false;
    if (eType < ASURA_CHAT_NUM_TYPES && ucChannel < ASURA_CHAT_MAX_CHANNELS) {
        unsigned char ucBitMask = static_cast<unsigned char>(1 << ucChannel);
        ucBitMask = static_cast<unsigned char>(~ucBitMask);
        unsigned char ucChannels = Asura_Chat_System::GetLocalPlayersConnectedChannels(eType);
        ucChannels = static_cast<unsigned char>(ucChannels & ucBitMask);
        if (Asura_Chat_System::s_xLocalPlayerData.m_aucDataChannels[eType] != ucChannels) {
            Asura_Chat_System::s_xLocalPlayerData.m_aucDataChannels[eType] = ucChannels;
            Asura_Chat_System::SetLocalPlayerDataChanged(16u);
            bResult = true;
        }
    }
    return bResult;
}








// match: 0x01091320
// Asura_Chat_System::SetLocalPlayersActiveChannel
void Asura_Chat_System::SetLocalPlayersActiveChannel(ASURA_CHAT_TYPE eType, unsigned char ucChannel)
{
    if (eType == ASURA_CHAT_ALL) {
        int eLocalType = ASURA_CHAT_NUM_TYPES;
        while (--eLocalType >= 0) {
            Asura_Chat_System::SetLocalPlayersActiveChannel(static_cast<ASURA_CHAT_TYPE>(eLocalType), ucChannel);
        }
        return;
    }




    ASURA_ASSERT(eType < ASURA_CHAT_NUM_TYPES, "Invalid chat type");
    ASURA_ASSERT(ucChannel < ASURA_CHAT_MAX_CHANNELS, "Invalid voice channel");
    if (eType < ASURA_CHAT_NUM_TYPES && ucChannel < ASURA_CHAT_MAX_CHANNELS) {
        Asura_Chat_System::s_aucLocalPlayerActiveChannel[eType] = ucChannel;
    }
}

// match: 0x01091480
// Asura_Chat_System::SetPlayerChannelsByGuid
bool Asura_Chat_System::SetPlayerChannelsByGuid(ASURA_CHAT_TYPE eType, unsigned int uClientGuid, unsigned char ucChannels)
{
    if (eType == ASURA_CHAT_ALL) {
        bool bResult = true;
        int eLocalType = ASURA_CHAT_NUM_TYPES;
        while (--eLocalType >= 0) {
            bResult &= Asura_Chat_System::SetPlayerChannelsByGuid(static_cast<ASURA_CHAT_TYPE>(eLocalType), uClientGuid, ucChannels);
        }
        return bResult;
    }
    bool bResult = false;
    static const unsigned int uAllChannels = (1 << (ASURA_CHAT_MAX_CHANNELS + 1)) - 1;







    ASURA_ASSERT(eType < ASURA_CHAT_NUM_TYPES, "Invalid chat type");
    ASURA_ASSERT(((ucChannels & ~uAllChannels) == 0), "Invalid voice channels");
    if (eType < ASURA_CHAT_NUM_TYPES && ((ucChannels & ~uAllChannels) == 0)) {


        ASURA_ASSERT(Asura_Lobby_System::IsHost() && s_pxLobby, "only valid on host when lobby exists");
        if (Asura_Lobby_System::IsHost() && Asura_Chat_System::s_pxLobby != NULL) {
            Asura_Lobby_Player *pxPlayer = Asura_Chat_System::s_pxLobby->FindPlayer(uClientGuid);

            ASURA_ASSERTF(pxPlayer, "Could not find player %d in lobby", uClientGuid);
            if (pxPlayer != NULL) {
                pxPlayer->SetChatChannel(eType, ucChannels);
                bResult = true;
            }
        }
    }
    return bResult;
}

// match: 0x010917B0
// Asura_Chat_System::GetLocalPlayersConnectedChannels
unsigned char Asura_Chat_System::GetLocalPlayersConnectedChannels(ASURA_CHAT_TYPE eType)
{
    ASURA_ASSERT(eType < ASURA_CHAT_NUM_TYPES, "Invalid chat type");
    return (eType < ASURA_CHAT_NUM_TYPES) ? Asura_Chat_System::s_xLocalPlayerData.m_aucDataChannels[eType] : 0;
}
// match: 0x01091880
unsigned char Asura_Chat_System::GetLocalPlayersActiveChannel(ASURA_CHAT_TYPE eType)
{
    ASURA_ASSERT(eType < ASURA_CHAT_NUM_TYPES, "Invalid chat type");
    return (eType < ASURA_CHAT_NUM_TYPES) ? Asura_Chat_System::s_aucLocalPlayerActiveChannel[eType] : 0;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::IsPlayerMuted is line 970, but line 988 is the first free one
// match: 0x01091950
// Asura_Chat_System::IsPlayerMuted
bool Asura_Chat_System::IsPlayerMuted(const Asura_NetPlayerID &xPlayerID)
{
    const Asura_Lobby *pxLobby;
    Asura_Lobby_Player *pxPlayer;
    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        pxPlayer = pxLobby->FindPlayer(xPlayerID);
        if (pxPlayer != NULL) {
            return pxPlayer->IsMuted();
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 983
// pdbx: overlap: the first line entry of Asura_Chat_System::RefreshPrivileges is line 988, but line 1004 is the first free one
// match: 0x010919D0
// Asura_Chat_System::RefreshPrivileges
void Asura_Chat_System::RefreshPrivileges()
{
    if (Asura_Chat_System::s_bInitialised) {
        Asura_Lobby *pxLobby = Asura_Chat_System::s_pxLobby;
        const unsigned char uActiveChannel = Asura_Chat_System::GetLocalPlayersActiveChannel(ASURA_CHAT_VOICE);
        const unsigned char uChannels = Asura_Chat_System::GetLocalPlayersConnectedChannels(ASURA_CHAT_VOICE);
        Asura_Chat_System::Shutdown();
        Asura_Chat_System::Initialise();
        Asura_Chat_System::SetLobby(pxLobby);
        if (Asura_Chat_System::s_pxLobby != NULL) {
            const unsigned int uNumPlayers = Asura_Chat_System::s_pxLobby->GetNumPlayers();
            for (unsigned int uPlayer = 0u; uPlayer < uNumPlayers; uPlayer++) {
                Asura_Lobby_Player &xPlayer = Asura_Chat_System::s_pxLobby->GetPlayerByIndex(uPlayer);
                Asura_Chat_System::AddPlayer(xPlayer.GetPlayerID());
            }
        }
        unsigned char uCurBit = 1;
        while (uCurBit < ASURA_CHAT_MAX_CHANNELS) {
            unsigned char uMask = static_cast<unsigned char>(1 << uCurBit);
            if ((uMask & uChannels) != 0) {
                Asura_Chat_System::ConnectLocalPlayerToChannel(ASURA_CHAT_VOICE, uCurBit);
            } else {
                Asura_Chat_System::DisconnectLocalPlayerFromChannel(ASURA_CHAT_VOICE, uCurBit);
            }
            uCurBit++;
        }
        Asura_Chat_System::SetLocalPlayersActiveChannel(ASURA_CHAT_VOICE, uActiveChannel);
    }
}
// match: 0x01091B50
// Asura_Chat_System::HandleData
bool Asura_Chat_System::HandleData(const void *pData, int)
{
    const Asura_Chat_Text_Data *pxPotentialData = static_cast<const Asura_Chat_Text_Data *>(pData);
    if (pxPotentialData->IsValid()) {
        Asura_Chat_System::HandleTextData(pxPotentialData);
        return true;
    }
    return false;
}














































// match: 0x01091BD0
// stop: byte-exact, relocation CRC differs on ucIgnore scope
void Asura_Chat_System::HandleTextData(const Asura_Chat_Text_Data *pxData)
{
    ASURA_ASSERT(pxData, "");
    ASURA_ASSERT(!pxData || pxData->IsValid(), "Received invalid chat text data - discarding");
    if (Asura_Chat_System::s_bInitialised && pxData != NULL && pxData->IsValid(-1)) {
        Asura_Chat_System::s_uLastHistoryEntry = Asura_Chat_System::s_uLastHistoryEntry + 1;
        if (Asura_Chat_System::s_uLastHistoryEntry >= 5u) {
            Asura_Chat_System::s_uLastHistoryEntry = 0u;
        }
        Asura_Chat_Text_Data &xHistoryCopy = Asura_Chat_System::s_paxIncomingData[Asura_Chat_System::s_uLastHistoryEntry];
        xHistoryCopy = *pxData;
        const wchar_t *awcSenderName = xHistoryCopy.GetSenderName();
        if (awcSenderName == NULL || !*awcSenderName) {

            ASURA_ASSERT(false, "Dropping message from player without name");
            xHistoryCopy.Reset(NULL);
            Asura_Chat_System::s_uLastHistoryEntry = Asura_Chat_System::s_uLastHistoryEntry - 1;
            return;
        }
        Asura_Chat_System::s_uNumMessages = Asura_Maths::Min<unsigned int>(Asura_Chat_System::s_uNumMessages + 1, 5);
        if (Asura_Chat_System::s_pfnProjectTextMessageCallback != NULL) {
            Asura_Chat_System::s_pfnProjectTextMessageCallback(xHistoryCopy);
        }
        Asura_Chat_System::RefreshTextBlob();
        Asura_Chat_System::s_bNewTextAvailable = true;
    }

}
// pdbx: overlap: the first line entry of Asura_Chat_System::RefreshTextBlob is line 1109, but line 1109 is the first free one
// match: 0x01091E80
// Asura_Chat_System::RefreshTextBlob
void Asura_Chat_System::RefreshTextBlob()
{

































}
// pdbx: overlap: the first line entry of Asura_Chat_System::SendTextOnActiveChannel is line 1151, but line 1148 is the first free one






// match: 0x01091EB0
// Asura_Chat_System::SendTextOnActiveChannel
bool Asura_Chat_System::SendTextOnActiveChannel(const wchar_t *wszText, float &fTimeToNextSend)
{
    bool bWaitForNextSend;
    unsigned int uUsed;
    static unsigned char ucIgnore;
    if (!Asura_Chat_System::s_bInitialised) {
        return false;
    }
    bWaitForNextSend = (Asura_Chat_System::s_uLastOutgoingDataSendTime + 1000) > Asura_Timers::GetMSecsSinceStart();
    if (!Asura_Chat_System::s_bSendingOutgoingData && !bWaitForNextSend) {
        uUsed = Asura_PrintfToBfr(Asura_Chat_System::s_xOutgoingData.GetTextPtr(), L"%s", Asura_Chat_System::s_xOutgoingData.GetAvailableTextLength(), true, wszText);
        Asura_Chat_System::s_xOutgoingData.SetUsedTextLength(uUsed);
        if (Asura_Chat_System::s_xOutgoingData.PrepareForSend()) {
            Asura_Chat_System::s_uLastOutgoingDataSendTime = Asura_Timers::GetMSecsSinceStart();
            Asura_Chat_System::s_bSendingOutgoingData = true;

        } else {



            ASURA_ASSERT(false, "Couldn't send message");
        }

        return true;
    } else {
        if (bWaitForNextSend) {

            fTimeToNextSend = (Asura_Chat_System::s_uLastOutgoingDataSendTime + 1000 - Asura_Timers::GetMSecsSinceStart()) / 1000.0f;

        } else {

            fTimeToNextSend = -1.0f;
        }
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::SendTextOnChannel is line 1188, but line 1185 is the first free one
// match: 0x01092090
// Asura_Chat_System::SendTextOnChannel
bool Asura_Chat_System::SendTextOnChannel(unsigned char ucChannel, const wchar_t *wszText, float &fTimeToNextSend)
{
    Asura_Chat_System::SetLocalPlayersActiveChannel(ASURA_CHAT_TEXT, ucChannel);
    return Asura_Chat_System::SendTextOnActiveChannel(wszText, fTimeToNextSend);
} // pdbx: the closing brace's line entry is line 1191
// pdbx: overlap: the first line entry of Asura_Chat_System::IsNewTextAvailable is line 1194, but line 1193 is the first free one
// match: 0x01092100
// Asura_Chat_System::IsNewTextAvailable
bool Asura_Chat_System::IsNewTextAvailable()
{
    return Asura_Chat_System::s_bNewTextAvailable;
} // pdbx: the closing brace's line entry is line 1196
// pdbx: overlap: the first line entry of Asura_Chat_System::ClearNewTextAvailable is line 1199, but line 1200 is the first free one
// match: 0x01092140
// Asura_Chat_System::ClearNewTextAvailable
void Asura_Chat_System::ClearNewTextAvailable()
{
    Asura_Chat_System::s_bNewTextAvailable = false;
} // pdbx: the closing brace's line entry is line 1201
// pdbx: overlap: the first line entry of Asura_Chat_System::GetNumMessages is line 1204, but line 1207 is the first free one
// match: 0x01092180
// Asura_Chat_System::GetNumMessages
unsigned int Asura_Chat_System::GetNumMessages()
{
    return Asura_Chat_System::s_uNumMessages;
} // pdbx: the closing brace's line entry is line 1206
// pdbx: overlap: the first line entry of Asura_Chat_System::GetMessageA is line 1209, but line 1214 is the first free one
// match: 0x010921C0
// Asura_Chat_System::GetMessageA
const Asura_Chat_Text_Data *Asura_Chat_System::GetMessageA(unsigned int uMessageNumber)
{
    const Asura_Chat_Text_Data *pxData;
    unsigned int uCorrectedIndex;
    pxData = NULL;
    if (Asura_Chat_System::s_bInitialised && uMessageNumber < 5u) {
        uCorrectedIndex = Asura_Chat_System::ConvertIndex(uMessageNumber);
        if (Asura_Chat_System::s_paxIncomingData[uCorrectedIndex].IsValid(-1)) {
            pxData = &Asura_Chat_System::s_paxIncomingData[uCorrectedIndex];
        }
    }
    return pxData;
} // pdbx: the closing brace's line entry is line 1221
// pdbx: overlap: the first line entry of Asura_Chat_System::FindMessageSender is line 1224, but line 1230 is the first free one
// match: 0x01092360
// Asura_Chat_System::FindMessageSender
const wchar_t *Asura_Chat_System::FindMessageSender(const Asura_NetPlayerID &xSenderID)
{
    const wchar_t *wszName;
    const Asura_Lobby_Player *pxPlayer;
    wszName = NULL;
    if (Asura_Chat_System::s_pxLobby != NULL) {
        pxPlayer = Asura_Chat_System::s_pxLobby->FindPlayer(xSenderID);
        if (pxPlayer != NULL) {
            wszName = pxPlayer->GetName();
        }
    }
    return wszName;
}
// pdbx: overlap: the first line entry of Asura_Chat_System::ClearOutgoingData is line 1249, but line 1246 is the first free one
// match: 0x010923F0
// Asura_Chat_System::ClearOutgoingData
void Asura_Chat_System::ClearOutgoingData(bool bConsume)
{
    if (Asura_Chat_System::s_bSendingOutgoingData) {
        if (bConsume) {
            Asura_Chat_System::HandleTextData(&Asura_Chat_System::s_xOutgoingData);
        }

        Asura_Chat_System::s_xOutgoingData.Reset(NULL);
        Asura_Chat_System::s_bSendingOutgoingData = false;
    }
}

// pdbx: globals the PDB places in Asura_Chat.obj (their lines are not recorded):
//   0x01A2F588  unsigned int Asura_Chat_System::s_uLocalPlayerMuteFlagsBitIndex;
//   0x01BCEDB8  unsigned char Asura_Chat_System::s_aucLocalPlayerActiveChannel[2];
//   0x01BCEDBA  bool Asura_Chat_System::s_bNewTextAvailable;
//   0x01BCEDBB  bool Asura_Chat_System::s_bInitialised;
//   0x01BCEDBC  void (__cdecl *Asura_Chat_System::s_pfnProjectTextMessageCallback)(const Asura_Chat_Text_Data &);
//   0x01BCEDC0  const wchar_t *(__cdecl *Asura_Chat_System::s_pfnProjectTextFormatCallback)(const Asura_Chat_Text_Data &);
//   0x01BCEDC4  bool Asura_Chat_System::s_bShowDebugOutput;
//   0x01BCEDC5  bool Asura_Chat_System::s_bSendingOutgoingData;
//   0x01BCEDC8  Asura_Lobby *Asura_Chat_System::s_pxLobby;
//   0x01BCEDCC  Asura_Chat_System *Asura_Chat_System::s_pxInstance;
//   0x01BCEDD0  unsigned int Asura_Chat_Text_Data::s_uMagicNumber;
//   0x01BCEDD4  Asura_Chat_Text_Data *Asura_Chat_System::s_paxIncomingData;
//   0x01BCEDD8  unsigned int Asura_Chat_System::s_uLastHistoryEntry;
//   0x01BCEDDC  unsigned int Asura_Chat_System::s_uLastOutgoingDataSendTime;
//   0x01BCEDE0  unsigned int Asura_Chat_System::s_uNumMessages;

// pdbx: functions the PDB places in Asura_Chat.obj whose lines are in other files (or that have none):
//   0x01092760  Asura_ClassFactory_Base::Create_Internal<Asura_Chat_System>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:415
//   0x01092470  Asura_AbstractClassFactory<Asura_Chat_System>::Asura_AbstractClassFactory<Asura_Chat_System>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:622
//   0x010924D0  Asura_AbstractClassFactory<Asura_Chat_System>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:716
//   0x01092540  Asura_SortAndSearch::Quicksort<Asura_Lobby_PlayerIndexMap::Data>  c:\sourcecode\asura_root\asura\independent\core\asura_sortandsearch.h:153
//   0x01092620  Asura_NetAPIManager::InstanceHelper::Set<Asura_Chat_System>  c:\sourcecode\asura_root\asura\independent\network\online\api\asura_netapimanager.h:58
//   0x010926C0  Asura_NetAPIManager::InstanceHelper::Clear<Asura_Chat_System>  c:\sourcecode\asura_root\asura\independent\network\online\api\asura_netapimanager.h:65
//   0x01090040  Asura_Lobby_MuteFlags::Asura_Lobby_MuteFlags  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:111
//   0x0108E9C0  Asura_Lobby_MuteFlags::Clear  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:113
//   0x0108F9C0  Asura_Lobby_MuteFlags::SetFlag  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:117
//   0x01090960  Asura_Lobby_MuteFlags::GetFlag  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:126
//   0x01090100  Asura_Lobby_MuteFlags::operator==  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:135
//   0x01090090  Asura_Lobby_MuteFlags::operator!=  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:136
//   0x01090A30  Asura_Lobby_MuteFlags::AsUInt  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:138
//   0x010929C0  Asura_Chat_Data::Asura_Chat_Data  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:147
//   0x0108E950  Asura_Chat_Data::Clear  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:150
//   0x01090A70  Asura_Chat_Data::IsMicrophoneAttached  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:156
//   0x01090150  Asura_Chat_Data::GetMuteFlags  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:157
//   0x01090AB0  Asura_Chat_Data::GetChannels  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:158
//   0x0108EA00  Asura_Chat_Text_Data::Asura_Chat_Text_Data  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:177
//   0x0108EAA0  Asura_Chat_Text_Data::Reset  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:192
//   0x0108E140  Asura_Chat_Text_Data::GetSize  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:209
//   0x0108E310  Asura_Chat_Text_Data::GetAvailableTextLength  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:213
//   0x01090B00  Asura_Chat_Text_Data::GetUsedTextLength  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:214
//   0x0108F360  Asura_Chat_Text_Data::GetText  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:217
//   0x0108E350  Asura_Chat_Text_Data::GetTextPtr  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:218
//   0x0108F460  Asura_Chat_Text_Data::GetSenderName  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:219
//   0x0108E4D0  Asura_Chat_System::Duplicate  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:250
//   0x0108E590  Asura_Chat_System::GetClassFactory  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:250
//   0x0108EF90  Asura_Chat_System::IsPlayerTalking  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:291
//   0x0108EE50  Asura_Chat_System::IsMicrophoneAttached  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:292
//   0x01092270  Asura_Chat_System::ConvertIndex  c:\sourcecode\asura_root\asura\independent\network\online\asura_chat.h:362
//   0x0108FA80  Asura_FriendsList::IsPlayerBlocked  c:\sourcecode\asura_root\asura\independent\network\online\asura_friendslist.h:49
//   0x0108E020  Asura_Lobby_System::IsHostingDedicatedServer  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:800
//   0x0108FD50  Asura_Lobby_Player::GetID  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1389
//   0x01090B40  Asura_Lobby_Player::GetPlayerID  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1391
//   0x01090B80  Asura_Lobby_Player::GetClientGuid  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1395
//   0x01090BC0  Asura_Lobby_Player::GetName  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1396
//   0x01090C00  Asura_Lobby_Player::GetTeamIndex  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1400
//   0x01090C40  Asura_Lobby_Player::GetChatData  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1403
//   0x0108FD90  Asura_Lobby_Player::IsLocalPlayer  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1433
//   0x0108FAF0  Asura_Lobby_Player::IsMuted  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1447
//   0x01091750  Asura_Lobby_Player::SetChatChannel  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1459
//   0x01090C80  Asura_Lobby::GetHostID  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1545
//   0x01092A70  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x010925B0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0108E610  Asura_Chat_System::`scalar deleting destructor'  (no line entries)
//   0x01092A20  Asura_AbstractClassFactory<Asura_Chat_System>::~Asura_AbstractClassFactory<Asura_Chat_System>  (no line entries)
//   0x018FFCD0  `Asura_Chat_System::GetClassFactory'::`2'::`dynamic atexit destructor for 'xClassFactory''  (no line entries)
