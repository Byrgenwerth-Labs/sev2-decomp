#include "Network/Steamworks/Asura_PC_SteamworksClient.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksMessages.h"
#include "Network/Steamworks/Asura_PC_SteamworksReliableSocket.h"
#include "Network/Steamworks/Asura_PC_NetSocketSteamworks.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Online/Asura_Chat.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_Encrypt.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_Memheap.h"
#include "Core/Asura_StringBuffer.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_DebugText.h"
#include "Interface/Asura_CommandConsole.h"

static const unsigned int uASURA_PC_CLIENT_PEER_MSG_BUFFER_SIZE = 2048;

// data: 0x01A311A0
bool Asura_PC_SteamworksClient::s_bAllowVoicePlayback = true;
// data: 0x01E6154A
bool Asura_PC_SteamworksClient::s_bUpdateDebugOutput = false;
// data: 0x01E6154C
char *Asura_PC_SteamworksClient::s_pcVoicePlaybackMemory = NULL;
// data: 0x01E61550
Asura_MemHeap *Asura_PC_SteamworksClient::s_pxVoicePlaybackMemHeap = NULL;
// data: 0x01E61558
Asura_NetAddress Asura_PC_SteamworksClient::s_xServerAddress;
// data: 0x01E61568
wchar_t Asura_PC_SteamworksClient::s_awcSteamIDText[128] = { 0 };
// data: 0x01E6166C
char *Asura_PC_SteamworksClient::s_pcAuthBlob = NULL;
// data: 0x01E61670
unsigned int Asura_PC_SteamworksClient::s_uAuthBlobSize = 0;
// data: 0x01E61674
bool Asura_PC_SteamworksClient::s_bConnectedToServer = false;
// data: 0x01E61675
bool Asura_PC_SteamworksClient::s_bVoiceRecActive = false;
// data: 0x01E61676
bool Asura_PC_SteamworksClient::s_bMicrophoneAttached = false;
// data: 0x01E61677
bool Asura_PC_SteamworksClient::s_bLocalPlayerTalking = false;
// data: 0x01E61678
unsigned short Asura_PC_SteamworksClient::s_usServerPort = 0;
// data: 0x01E6167C
char *Asura_PC_SteamworksClient::s_pcVoiceRecData = NULL;
// data: 0x01E61680
unsigned int Asura_PC_SteamworksClient::s_uVoiceRecDataSize = 0;
// data: 0x01E61684
unsigned int Asura_PC_SteamworksClient::s_uLastVoiceRecUpdate = 0;
// data: 0x01E61688
void *Asura_PC_SteamworksClient::s_pCallbackUserData_Accept = NULL;
// data: 0x01E6168C
void *Asura_PC_SteamworksClient::s_pCallbackUserData_Reject = NULL;
// data: 0x01E61690
void (__cdecl *Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientAccept)(const CSteamID, void *) = NULL;
// data: 0x01E61694
void (__cdecl *Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientReject)(const CSteamID, EAuthSessionResponse, void *) = NULL;
// data: 0x01E61698
bool (__cdecl *Asura_PC_SteamworksClient::s_pfnAsuraCallback_IsPlayerMuted)(const CSteamID) = NULL;

class Asura_SC_PeerConnection {
public:
    enum STATE {
        STATE_OPEN = 0,
        STATE_ACTIVE = 1,
        STATE_ERROR = 2,
        STATE_FATAL_ERROR = 3,
    };

    // match: 0x014084E0
    Asura_SC_PeerConnection(const CSteamID xSteamID)
        : m_xSteamID(xSteamID), m_eState(STATE_OPEN), m_bFlaggedForVoice(false), m_uReferenceCount(0u), m_uVirtualReferenceCount(0u), m_uKeepAliveTime(0u)
    {




        ASURA_ASSERT(m_xSteamID.ConvertToUint64() != 0, "Invalid Steam ID");
    }

    // match: 0x01404FF0
    ~Asura_SC_PeerConnection()
    {
        SteamNetworking()->CloseP2PSessionWithUser(m_xSteamID);
        FlagForVoice(false);
    }

    // match: 0x01404310
    bool SendPacket(const void *pData, unsigned int uDataSize, EP2PSend eSendType)
    {
        if (m_eState != STATE_FATAL_ERROR) {
            m_eState = STATE_ACTIVE;
            ResetKeepAlive();
            bool bResult = SteamNetworking()->SendP2PPacket(m_xSteamID, pData, uDataSize, eSendType);
            if (!bResult) {
                m_eState = STATE_ERROR;
            }
            return bResult;
        }
        return false;
    }

    // match: 0x01408CE0
    void SetActive()
    {
        if (SteamNetworking()->AcceptP2PSessionWithUser(m_xSteamID)) {
            m_eState = STATE_ACTIVE;
            ResetKeepAlive();
        }
    }

    // match: 0x01408F90
    void SetInError(bool bFatal)
    {
        if (bFatal) {
            m_eState = STATE_FATAL_ERROR;
            FlagForVoice(false);
        } else {
            m_eState = STATE_ERROR;
        }
    }

    // match: 0x01404400
    void ResetKeepAlive()
    {
        m_uKeepAliveTime = Asura_Timers::GetMSecsSinceStart() + 30000;
    }

    // match: 0x01404460
    bool UpdateKeepAlive()
    {
        static const Asura_Steam_Msg_Header xKeepAliveMsg(2, 0);
        if (m_eState == STATE_ACTIVE) {
            if (m_uKeepAliveTime < Asura_Timers::GetMSecsSinceStart()) {
                ResetKeepAlive();
                SendPacket(&xKeepAliveMsg, sizeof(Asura_Steam_Msg_Header), k_EP2PSendUnreliableNoDelay);
                return true;
            }
        }
        return false;
    }

    // match: 0x014047B0
    void UpdateDebugOutput(unsigned int &uX, unsigned int &uY)
    {
        const char *szName = SteamFriends()->GetFriendPersonaName(m_xSteamID);
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Peer Con. to 0x%016llx: State %d, Refs (Real/All) %d/%d, %s (%s)",
            m_xSteamID.ConvertToUint64(), m_eState, GetReferenceCount(true), GetReferenceCount(false),
            m_bFlaggedForVoice ? "Voice" : "NoVoice", szName ? szName : "NotFriend");
        P2PSessionState_t xState;
        if (SteamNetworking()->GetP2PSessionState(m_xSteamID, &xState)) {
            Asura_NetAddress xRemoteAddress;
            xRemoteAddress = xState.m_nRemoteIP;
            Asura_StringBuffer<256> xOutput;
            xOutput.Print("%s%s%s%s Queued %dB/%dpkts, Remote IP: %s",
                xState.m_bConnecting ? "[Connecting] " : "",
                xState.m_bConnectionActive ? "[Active] " : "",
                xState.m_bUsingRelay ? "[Relay] " : "",
                xState.m_eP2PSessionError ? "[InError] " : "",
                xState.m_nBytesQueuedForSend, xState.m_nPacketsQueuedForSend,
                Asura_NetTransport_System::GetStringFromAddress(xRemoteAddress, xState.m_nRemotePort));
            if (xState.m_eP2PSessionError) {
                xOutput.CatPrint(" [Error %d]", xState.m_eP2PSessionError);
            }
            Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, xOutput.GetString());
        }
    }

    // match: 0x01404BA0
    unsigned int GetReferenceCount(bool bExcludingVirtual) const
    {
        return bExcludingVirtual ? m_uReferenceCount - m_uVirtualReferenceCount : m_uReferenceCount;
    }

    // match: 0x014085F0
    void IncReferenceCount(bool bVirtual)
    {
        m_uReferenceCount++;
        if (bVirtual) {
            m_uVirtualReferenceCount++;
        }
    }

    // match: 0x01408950
    void DecReferenceCount(bool bVirtual)
    {
















        ASURA_ASSERT(m_uReferenceCount != 0, "Reference counter being decremented from zero");
        m_uReferenceCount--;
        if (bVirtual) {

            ASURA_ASSERT(m_uVirtualReferenceCount != 0, "Virtual reference counter being decremented from zero");
            m_uVirtualReferenceCount--;
        }
    }

    // match: 0x01408190
    CSteamID GetSteamID() const { return m_xSteamID; }
    // match: 0x01404590
    STATE GetState() const { return m_eState; }

    // match: 0x01405090
    void FlagForVoice(bool bFlaggedForVoice)
    {
        if (m_bFlaggedForVoice != bFlaggedForVoice && m_eState != STATE_FATAL_ERROR) {
            m_bFlaggedForVoice = bFlaggedForVoice;
            if (m_bFlaggedForVoice) {
                s_uFlaggedForVoice++;
            } else {
                s_uFlaggedForVoice--;
            }
        }
    }

    // match: 0x014045D0
    bool IsFlaggedForVoice() const { return m_bFlaggedForVoice; }
    // match: 0x01404610
    static unsigned int GetFlaggedForVoiceCount() { return s_uFlaggedForVoice; }

private:
    CSteamID m_xSteamID;
    STATE m_eState;
    bool m_bFlaggedForVoice;
    unsigned int m_uReferenceCount;
    unsigned int m_uVirtualReferenceCount;
    unsigned int m_uKeepAliveTime;
    static unsigned int s_uFlaggedForVoice;
};

// data: 0x01E61668
unsigned int Asura_SC_PeerConnection::s_uFlaggedForVoice = 0;

class Asura_SC_PeerVoice {
public:
    int m_xVoiceHandle;
    CSteamID m_xSteamID;

    Asura_SC_PeerVoice() : m_xVoiceHandle(-1) {}

    // match: 0x01404F40
    void DestroyAudioVoice()
    {
        m_xVoiceHandle = -1;
    }

    // match: 0x01404EF0
    ~Asura_SC_PeerVoice()
    {
        DestroyAudioVoice();
    }
};

class Asura_PC_Steamworks_AuthTicket {
public:
    // match: 0x01407530
    Asura_PC_Steamworks_AuthTicket()
    {
        m_xTicket = 0u;
        m_pcAuthData = NULL;
        m_uAuthDataSize = 0u;
    }

    // match: 0x014051A0
    ~Asura_PC_Steamworks_AuthTicket()
    {
        ClearAuthData();
    }

    // match: 0x014051F0
    void ClearAuthData()
    {
        if (m_pcAuthData != NULL) {












            Asura_Deallocate(m_pcAuthData, __FILE__, __LINE__);
            m_pcAuthData = NULL;
        }
        m_uAuthDataSize = 0u;
    }

    CSteamID m_xSteamID;
    unsigned int m_xTicket;
    char *m_pcAuthData;
    unsigned int m_uAuthDataSize;
};
























// data: 0x01E616C8
Asura_List<Asura_SC_PeerConnection> Asura_PC_SteamworksClient::s_xPeerConnectionList; // dynamic initializer 0x018DA6F0
// data: 0x01E616D4
Asura_List<Asura_SC_PeerVoice> Asura_PC_SteamworksClient::s_xPeerVoices; // dynamic initializer 0x018DA750
// data: 0x01E616E0
Asura_List<Asura_PC_Steamworks_AuthTicket> Asura_PC_SteamworksClient::s_xPeerAuthTicketList; // dynamic initializer 0x018DA7B0
// data: 0x01E616F0
Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t> Asura_PC_SteamworksClient::s_xCallback_TicketResponse(Asura_PC_SteamworksClient::Callback_TicketResponse); // dynamic initializer 0x018DA810
// data: 0x01E61710
Asura_PC_Steam_Callback<P2PSessionRequest_t> Asura_PC_SteamworksClient::s_xCallback_PeerConnectionRequest(Asura_PC_SteamworksClient::Callback_PeerConnectionRequest); // dynamic initializer 0x018DA880
// data: 0x01E61730
Asura_PC_Steam_Callback<P2PSessionConnectFail_t> Asura_PC_SteamworksClient::s_xCallback_PeerConnectionFail(Asura_PC_SteamworksClient::Callback_PeerConnectionFail); // dynamic initializer 0x018DA8F0
// data: 0x01E61750
Asura_PC_Steam_Callback<PersonaStateChange_t> Asura_PC_SteamworksClient::s_xCallback_PersonaStateChanged(Asura_PC_SteamworksClient::Callback_PersonaStateChanged); // dynamic initializer 0x018DA960
// match: 0x01403440
// Asura_PC_SteamworksClient::Asura_PC_SteamworksClient
Asura_PC_SteamworksClient::Asura_PC_SteamworksClient()
{
}
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::~Asura_PC_SteamworksClient is line 366, but line 363 is the first free one
// match: 0x01403480
// Asura_PC_SteamworksClient::~Asura_PC_SteamworksClient
Asura_PC_SteamworksClient::~Asura_PC_SteamworksClient()
{
} // pdbx: the closing brace's line entry is line 367
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::Initialise is line 371, but line 369 is the first free one



// match: 0x014034C0
// Asura_PC_SteamworksClient::Initialise
void Asura_PC_SteamworksClient::Initialise()
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }
    const char *szPersona;
    if (SteamFriends()) {
        szPersona = SteamFriends()->GetPersonaName();
        MultiByteToWideChar(65001, 0, szPersona, -1, Asura_PC_SteamworksClient::s_awcSteamIDText, 128);
    }
    Asura_PC_SteamworksClient::s_xCallback_TicketResponse.Register(false);





    Asura_PC_SteamworksClient::s_pcVoiceRecData = static_cast<char *>(Asura_Allocate(1024u, __FILE__, __LINE__, 0u));
    Asura_PC_SteamworksClient::s_pcVoicePlaybackMemory = static_cast<char *>(Asura_Allocate(0x40000, __FILE__, __LINE__, 0u));
    Asura_PC_SteamworksClient::s_pxVoicePlaybackMemHeap = new Asura_MemHeap(Asura_PC_SteamworksClient::s_pcVoicePlaybackMemory, 0x40000);
    Asura_PC_SteamworksClient::s_pxVoicePlaybackMemHeap->EnableThreadSafety();
    Asura_PC_SteamworksClient::s_xCallback_PeerConnectionRequest.Register(false);
    Asura_PC_SteamworksClient::s_xCallback_PeerConnectionFail.Register(false);
    Asura_PC_SteamworksClient::s_xCallback_PersonaStateChanged.Register(false);
} // pdbx: the closing brace's line entry is line 393
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::Update is line 397, but line 396 is the first free one

// match: 0x01403720
// stop: bytes and referents identical; relocation CRC differs (0xC31CF159 vs 0x337ED1AF) on switch jump-table / RTC $LN and ucIgnore scope labels
void Asura_PC_SteamworksClient::Update()
{
    unsigned int auBuffer[512];
    void *const pBuffer = &auBuffer;
    unsigned int uMsgSize;
    unsigned int uRecvSize;
    if (Asura_PC_SteamworksClient::s_xPeerConnectionList.GetNumEntries() > 0) {
        Asura_List_It<Asura_SC_PeerConnection> xIt(Asura_PC_SteamworksClient::s_xPeerConnectionList);
        for (; !xIt.Done(); xIt.Next()) {
            xIt.GetCurrent()->UpdateKeepAlive();
        }
        while (SteamNetworking()->IsP2PPacketAvailable(&uMsgSize)) {









            ASURA_ASSERT(uMsgSize < uASURA_PC_CLIENT_PEER_MSG_BUFFER_SIZE, "Message is too big and will be truncated");
            CSteamID xRemoteSteamID;
            if (SteamNetworking()->ReadP2PPacket(pBuffer, uASURA_PC_CLIENT_PEER_MSG_BUFFER_SIZE, &uRecvSize, &xRemoteSteamID)) {



                ASURA_ASSERT(uMsgSize == uRecvSize, "Not all of the message was read");
                Asura_Steam_Msg_Header *pxHdr = static_cast<Asura_Steam_Msg_Header *>(pBuffer);
                if (pxHdr->IsValid()) {
                    switch (pxHdr->GetType()) {
                    case 2:
                        break;
                    case 0:
                        Asura_PC_SteamworksClient::HandleMessage_VoiceData(pxHdr, uRecvSize, xRemoteSteamID);
                        break;
                    case 1:
                        // RULE-EXCEPTION: R4, text chat payload immediately follows Asura_Steam_Msg_Header
                        Asura_Chat_System::HandleTextData(reinterpret_cast<const Asura_Chat_Text_Data *>(pxHdr->GetMessageBody()));
                        break;
                    case 3:
                        {
                            unsigned int uDataSize = uRecvSize - 8;
                            Asura_PC_NetSocketSteamworksP2P::BufferMessage(pxHdr->GetMessageBody(), uDataSize, xRemoteSteamID.ConvertToUint64());
                            break;
                        }
                    case 4:
                        {
                            unsigned int uDataSize = uRecvSize - 8;
                            Asura_SteamReliableSocket_Listener::BufferMessage(pxHdr->GetMessageBody(), uDataSize, xRemoteSteamID.ConvertToUint64(), pxHdr->m_usVPort);
                            break;
                        }
                    case 10:
                        {
                            unsigned int uDataSize = uRecvSize - 8;
                            Asura_SteamReliableSocket_Client::BufferMessage(pxHdr->GetMessageBody(), uDataSize, xRemoteSteamID.ConvertToUint64(), pxHdr->m_usVPort);
                            break;
                        }
                    default:






















                        ASURA_ASSERTF(false, "Received unknown message with header type %d", pxHdr->GetType());
                        break;
                    }
                }
            } else {


                ASURA_ASSERT(false, "No data to read, aborting read for this update.");
                break;
            }
        }
    }
    if (SteamUser()) {
        if (Asura_Timers::GetMSecsSinceStart() - Asura_PC_SteamworksClient::s_uLastVoiceRecUpdate > 250u) {

            Asura_PC_SteamworksClient::s_uLastVoiceRecUpdate = Asura_Timers::GetMSecsSinceStart();

            unsigned int uIgnore;
            EVoiceResult xResult = SteamUser()->GetVoice(true, s_pcVoiceRecData, 1024, &s_uVoiceRecDataSize, false, NULL, 0, &uIgnore);
            switch (xResult) {






            case k_EVoiceResultNotInitialized: ASURA_ASSERT(false, "Steam: Voice not initialised"); break;
            case k_EVoiceResultBufferTooSmall: ASURA_ASSERT(false, "Steam: voice data buffer too small"); break;
            case k_EVoiceResultDataCorrupted: ASURA_ASSERT(false, "Steam: Voice data corrupt"); break;
            default:
                break;
            }
            if (Asura_PC_SteamworksClient::s_uVoiceRecDataSize > 0u) {
                Asura_PC_SteamworksClient::s_bMicrophoneAttached = true;
                Asura_PC_SteamworksClient::s_bLocalPlayerTalking = true;
            } else {
                Asura_PC_SteamworksClient::s_bLocalPlayerTalking = false;
            }

            if (Asura_PC_SteamworksClient::s_uVoiceRecDataSize > 0u &&
                !Asura_PC_SteamworksClient::s_xPeerConnectionList.IsEmpty() &&
                Asura_SC_PeerConnection::GetFlaggedForVoiceCount() > 0) {
                static const unsigned int uTotalHeaderSize = sizeof(Asura_Steam_Msg_Header) + sizeof(ASC_Msg_Voice);
                Asura_Steam_Msg_Header *pxMsgHdr = static_cast<Asura_Steam_Msg_Header *>(pBuffer);

                pxMsgHdr->SetType(0, 0);

                // RULE-EXCEPTION: R4, voice header immediately follows Asura_Steam_Msg_Header
                ASC_Msg_Voice *pxMsgBody = reinterpret_cast<ASC_Msg_Voice *>(pxMsgHdr->GetMessageBody());

                unsigned int uBytesToCopy = Asura_Maths::Min<unsigned int>(Asura_PC_SteamworksClient::s_uVoiceRecDataSize, uASURA_PC_CLIENT_PEER_MSG_BUFFER_SIZE - uTotalHeaderSize);





                ASURA_ASSERT(uBytesToCopy == s_uVoiceRecDataSize, "Steam peer data buffer too small, outgoing voice data will be truncated");

                Asura_Mem::Copy(pxMsgBody->GetDataAddress(), Asura_PC_SteamworksClient::s_pcVoiceRecData, uBytesToCopy);
                pxMsgBody->usDataSize = static_cast<unsigned short>(uBytesToCopy);
                pxMsgBody->usChecksum = static_cast<unsigned short>(Asura_NetTransport_System::ComputeChecksum(pxMsgBody->GetDataAddress(), pxMsgBody->usDataSize));


                Asura_List_It<Asura_SC_PeerConnection> xIter(Asura_PC_SteamworksClient::s_xPeerConnectionList);

                for (; !xIter.Done(); xIter.Next()) {

                    Asura_SC_PeerConnection *pxPeer = xIter.GetCurrent();


                    if (pxPeer->IsFlaggedForVoice() && pxPeer->GetState() != Asura_SC_PeerConnection::STATE_FATAL_ERROR) {




                        pxPeer->SendPacket(pxMsgHdr, uBytesToCopy + uTotalHeaderSize, k_EP2PSendUnreliableNoDelay);
                    }
                }
            }































        }
    }
    Asura_PC_SteamworksClient::UpdateDebugOutput();
} // pdbx: the closing brace's line entry is line 589
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::UpdateDebugOutput is line 592, but line 593 is the first free one
// match: 0x01404650
// Asura_PC_SteamworksClient::UpdateDebugOutput
void Asura_PC_SteamworksClient::UpdateDebugOutput()
{
    if (Asura_PC_SteamworksClient::s_bUpdateDebugOutput) {
        unsigned int uX = 5u;
        unsigned int uY = 6u;
        Asura_List_It<Asura_SC_PeerConnection> xDebugIter(Asura_PC_SteamworksClient::s_xPeerConnectionList);
        for (; !xDebugIter.Done(); xDebugIter.Next()) {
            Asura_SC_PeerConnection *pxPeer = xDebugIter.GetCurrent();
            pxPeer->UpdateDebugOutput(uX, uY);
        }
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFF, 0, "Connections flagged for Voice: %d", Asura_SC_PeerConnection::GetFlaggedForVoiceCount());
    }
} // pdbx: the closing brace's line entry is line 608
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::Shutdown is line 611, but line 613 is the first free one
// match: 0x01404C10
// Asura_PC_SteamworksClient::Shutdown
void Asura_PC_SteamworksClient::Shutdown()
{
    Asura_PC_SteamworksClient::ReleaseAuthBlob();
    Asura_PC_SteamworksClient::s_bLocalPlayerTalking = false;
    while (Asura_PC_SteamworksClient::s_xPeerVoices.GetNumEntries() > 0) {
        delete Asura_PC_SteamworksClient::s_xPeerVoices.PopHeadObject();
    }
    while (Asura_PC_SteamworksClient::s_xPeerConnectionList.GetNumEntries() > 0) {
        delete Asura_PC_SteamworksClient::s_xPeerConnectionList.PopHeadObject();
    }
    while (Asura_PC_SteamworksClient::s_xPeerAuthTicketList.GetNumEntries() > 0) {
        delete Asura_PC_SteamworksClient::s_xPeerAuthTicketList.PopHeadObject();
    }








    Asura_Deallocate(Asura_PC_SteamworksClient::s_pcVoiceRecData, __FILE__, __LINE__);
    Asura_PC_SteamworksClient::s_pcVoiceRecData = NULL;
    Asura_PC_SteamworksClient::s_uVoiceRecDataSize = 0u;
    delete Asura_PC_SteamworksClient::s_pxVoicePlaybackMemHeap;
    Asura_PC_SteamworksClient::s_pxVoicePlaybackMemHeap = NULL;


    Asura_Deallocate(Asura_PC_SteamworksClient::s_pcVoicePlaybackMemory, __FILE__, __LINE__);
    Asura_PC_SteamworksClient::s_pcVoicePlaybackMemory = NULL;
    Asura_PC_SteamworksClient::s_xCallback_PeerConnectionRequest.Unregister();
    Asura_PC_SteamworksClient::s_xCallback_PeerConnectionFail.Unregister();
} // pdbx: the closing brace's line entry is line 643
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::PreAudioReset is line 646, but line 647 is the first free one
// match: 0x01405280
// Asura_PC_SteamworksClient::PreAudioReset
void Asura_PC_SteamworksClient::PreAudioReset()
{
    while (Asura_PC_SteamworksClient::s_xPeerVoices.GetNumEntries()) {
        delete Asura_PC_SteamworksClient::s_xPeerVoices.PopHeadObject();
    }
} // pdbx: the closing brace's line entry is line 654
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RegisterConsoleCmds is line 657, but line 658 is the first free one
// match: 0x01405330
// Asura_PC_SteamworksClient::RegisterConsoleCmds
void Asura_PC_SteamworksClient::RegisterConsoleCmds()
{
    Asura_CommandConsole::AddVar(L"Network.Steam.ShowClientDebug", &Asura_PC_SteamworksClient::s_bUpdateDebugOutput);
} // pdbx: the closing brace's line entry is line 663
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::GetSteamID is line 666, but line 665 is the first free one
// match: 0x01405390
// Asura_PC_SteamworksClient::GetSteamID
CSteamID Asura_PC_SteamworksClient::GetSteamID()
{
    if (SteamUser()) {
        return SteamUser()->GetSteamID();
    }
    return CSteamID();
} // pdbx: the closing brace's line entry is line 672
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::GetSteamID_Int64 is line 676, but line 679 is the first free one
// match: 0x01405440
// Asura_PC_SteamworksClient::GetSteamID_Int64
unsigned __int64 Asura_PC_SteamworksClient::GetSteamID_Int64()
{
    if (SteamUser()) {
        return SteamUser()->GetSteamID().ConvertToUint64();
    }
    return 0;
} // pdbx: the closing brace's line entry is line 682
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::GetSteamIDText is line 686, but line 695 is the first free one
// match: 0x014054F0
// Asura_PC_SteamworksClient::GetSteamIDText
const wchar_t *Asura_PC_SteamworksClient::GetSteamIDText()
{
    return Asura_PC_SteamworksClient::s_awcSteamIDText;
} // pdbx: the closing brace's line entry is line 688
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::IsLoggedOn is line 692, but line 702 is the first free one
// match: 0x01405530
// Asura_PC_SteamworksClient::IsLoggedOn
bool Asura_PC_SteamworksClient::IsLoggedOn()
{
    if (SteamUser()) {
        return SteamUser()->BLoggedOn();
    }
    return false;
} // pdbx: the closing brace's line entry is line 698
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::InitiateServerConnection is line 702, but line 716 is the first free one


// match: 0x014055D0
// Asura_PC_SteamworksClient::InitiateServerConnection
bool Asura_PC_SteamworksClient::InitiateServerConnection(ASURA_PC_STEAMWORKS_AUTH_LEVEL eAuthLevel, Asura_NetAddress xAddress, const unsigned short usPort)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }



    if (!SteamUser()) { ASURA_ASSERT(false, "No steam user in steamworks"); return false; }
    Asura_PC_SteamworksClient::ReleaseAuthBlob();




    ASURA_ASSERT(( xAddress.m_uSteamID != 0 ) && ( xAddress.m_uAddress != 0 ), "Must provide both steam ID and IP for server connection");
    if (eAuthLevel != ASURA_PC_STEAMWORKS_NO_AUTHENTICATE) {



        Asura_PC_SteamworksClient::s_pcAuthBlob = new char[2048];
        const bool bVACSecure = (eAuthLevel == ASURA_PC_STEAMWORKS_AUTHENTICATE_AND_VAC);
        Asura_PC_SteamworksClient::s_uAuthBlobSize = SteamUser()->InitiateGameConnection(s_pcAuthBlob, 2048, xAddress.GetAsCSteamID(), xAddress.m_uAddress, usPort, bVACSecure);
    } else {
        Asura_PC_SteamworksClient::s_uAuthBlobSize = SteamUser()->InitiateGameConnection(NULL, 0, CSteamID(2, 0, k_EUniverseInvalid, k_EAccountTypeInvalid), xAddress.m_uAddress, usPort, false);
    }
    Asura_PC_SteamworksClient::s_bConnectedToServer = true;
    Asura_PC_SteamworksClient::s_xServerAddress = xAddress;
    Asura_PC_SteamworksClient::s_usServerPort = usPort;
    return true;
} // pdbx: the closing brace's line entry is line 736
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::AcquireAuthBlob is line 740, but line 761 is the first free one
// match: 0x01405A30
// Asura_PC_SteamworksClient::AcquireAuthBlob
bool Asura_PC_SteamworksClient::AcquireAuthBlob(void *&pBlob, unsigned int &uBlobSize)
{
    if (Asura_PC_SteamworksClient::s_pcAuthBlob == NULL) {
        return false;
    }
    pBlob = Asura_PC_SteamworksClient::s_pcAuthBlob;
    uBlobSize = Asura_PC_SteamworksClient::s_uAuthBlobSize;
    return true;
} // pdbx: the closing brace's line entry is line 750
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::ReleaseAuthBlob is line 754, but line 773 is the first free one
// match: 0x01405A90
// Asura_PC_SteamworksClient::ReleaseAuthBlob
void Asura_PC_SteamworksClient::ReleaseAuthBlob()
{
    if (Asura_PC_SteamworksClient::s_pcAuthBlob != NULL) {
        delete[] Asura_PC_SteamworksClient::s_pcAuthBlob;
        Asura_PC_SteamworksClient::s_pcAuthBlob = NULL;
        Asura_PC_SteamworksClient::s_uAuthBlobSize = 0u;
    }
} // pdbx: the closing brace's line entry is line 761
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::TerminateServerConnection is line 765, but line 784 is the first free one
// match: 0x01405B20
// Asura_PC_SteamworksClient::TerminateServerConnection
void Asura_PC_SteamworksClient::TerminateServerConnection()
{
    if (!Asura_PC_SteamworksClient::IsConnectedToServer()) {
        return;
    }
    SteamUser()->TerminateGameConnection(Asura_PC_SteamworksClient::s_xServerAddress.m_uAddress, Asura_PC_SteamworksClient::s_usServerPort);
    Asura_PC_SteamworksClient::s_bConnectedToServer = false;
    Asura_PC_SteamworksClient::s_xServerAddress = Asura_NetAddress();
    Asura_PC_SteamworksClient::s_usServerPort = 0;
    while (Asura_PC_SteamworksClient::s_xPeerVoices.GetNumEntries()) {
        delete Asura_PC_SteamworksClient::s_xPeerVoices.PopHeadObject();
    }
    Asura_PC_SteamworksClient::ReleaseAuthBlob();
} // pdbx: the closing brace's line entry is line 784
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::StartVoiceRecording is line 788, but line 809 is the first free one















// match: 0x01405CB0
// Asura_PC_SteamworksClient::StartVoiceRecording
void Asura_PC_SteamworksClient::StartVoiceRecording()
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }
    if (SteamFriends()) {
        SteamFriends()->SetInGameVoiceSpeaking(GetSteamID(), true);
    }
    if (SteamUser()) {
        SteamUser()->StartVoiceRecording();
    }
    Asura_PC_SteamworksClient::s_bVoiceRecActive = true;
} // pdbx: the closing brace's line entry is line 802
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::StopVoiceRecording is line 806, but line 835 is the first free one




// match: 0x01405E40
// Asura_PC_SteamworksClient::StopVoiceRecording
void Asura_PC_SteamworksClient::StopVoiceRecording()
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }
    if (SteamFriends()) {
        SteamFriends()->SetInGameVoiceSpeaking(GetSteamID(), false);
    }
    if (SteamUser()) {
        SteamUser()->StopVoiceRecording();
    }
    Asura_PC_SteamworksClient::s_bVoiceRecActive = false;
} // pdbx: the closing brace's line entry is line 819
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::HandleMessage_VoiceData is line 823, but line 861 is the first free one
// match: 0x01405FD0
// Asura_PC_SteamworksClient::HandleMessage_VoiceData
void Asura_PC_SteamworksClient::HandleMessage_VoiceData(const void *pData, const unsigned int uDataSize, CSteamID xSender)
{

















































































}














































// match: 0x01406000
// Asura_PC_SteamworksClient::AudioVoiceBufferCallback
void Asura_PC_SteamworksClient::AudioVoiceBufferCallback(void *pContext)
{

    ASURA_ASSERT(s_pxVoicePlaybackMemHeap, "No voice heap");
    Asura_PC_SteamworksClient::s_pxVoicePlaybackMemHeap->Free(pContext);
}

// match: 0x014060C0
// Asura_PC_SteamworksClient::IsPeerVoicePlaying
bool Asura_PC_SteamworksClient::IsPeerVoicePlaying(CSteamID xSteamID)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }
    Asura_List_It<Asura_SC_PeerVoice> xIter(Asura_PC_SteamworksClient::s_xPeerVoices);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SC_PeerVoice *pxPeerVoice = xIter.GetCurrent();
        if (pxPeerVoice->m_xSteamID == xSteamID) {
            return true;
        }
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::IsMicrophoneAttached is line 979, but line 976 is the first free one
// match: 0x01406210
// Asura_PC_SteamworksClient::IsMicrophoneAttached
bool Asura_PC_SteamworksClient::IsMicrophoneAttached()
{
    return Asura_PC_SteamworksClient::s_bMicrophoneAttached;
} // pdbx: the closing brace's line entry is line 981
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::GetRemoteFileSize is line 984, but line 983 is the first free one

// match: 0x01406250
// Asura_PC_SteamworksClient::GetRemoteFileSize
unsigned int Asura_PC_SteamworksClient::GetRemoteFileSize(const char *szFilename)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return 0u; }
    unsigned int uToRead;


    if (!SteamRemoteStorage()) { ASURA_ASSERT(false, "No remote storage instance in steamworks"); return 0u; }
    uToRead = SteamRemoteStorage()->GetFileSize(szFilename);
    if ((uToRead % 8) != 0 || uToRead < 8u) {







        ASURA_ASSERT(false, "Steam remote storage file has bad size/alignment");
        return 0u;
    }
    return uToRead;
} // pdbx: the closing brace's line entry is line 1004
// match: 0x01406460
// Asura_PC_SteamworksClient::WriteToRemoteStorage
bool Asura_PC_SteamworksClient::WriteToRemoteStorage(const void *pData, const unsigned int uDataSize, const char *szFilename)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }



    if (!SteamRemoteStorage()) { ASURA_ASSERT(false, "No remote storage instance in steamworks"); return false; }
    const unsigned int uDataPlusCheckSize = uDataSize + 2;
    const unsigned int uReqDataSize = Asura_Maths::Max<unsigned int>(8 - uDataPlusCheckSize % 8 + uDataPlusCheckSize, 8);








    char *pcWriteBuffer = static_cast<char *>(Asura_Allocate(uReqDataSize, __FILE__, __LINE__, 0u));
    Asura_Mem::Set(pcWriteBuffer, 0, uReqDataSize);
    Asura_Mem::Copy(pcWriteBuffer + 2, pData, uDataSize);
    // RULE-EXCEPTION: R4, 16-bit checksum is stored at the start of the buffer
    *reinterpret_cast<unsigned short *>(pcWriteBuffer) = Asura_NetTransport_System::ComputeChecksum(pcWriteBuffer + 2, uReqDataSize - 2);
    Asura_Encrypt::TEA_ResetKey();
    Asura_Encrypt::TEA_Encrypt(pcWriteBuffer, uReqDataSize, false);
    bool bOK = SteamRemoteStorage()->FileWrite(szFilename, pcWriteBuffer, uReqDataSize);




    Asura_Deallocate(pcWriteBuffer, __FILE__, __LINE__);
    return bOK;
} // pdbx: the closing brace's line entry is line 1038
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::ReadFromRemoteStorage is line 1042, but line 1043 is the first free one
// match: 0x01406700
// Asura_PC_SteamworksClient::ReadFromRemoteStorage
bool Asura_PC_SteamworksClient::ReadFromRemoteStorage(void *pData, const unsigned int uDataSize, const char *szFilename)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }



    if (!SteamRemoteStorage()) { ASURA_ASSERT(false, "No remote storage instance in steamworks"); return false; }
    unsigned int uToRead = SteamRemoteStorage()->GetFileSize(szFilename);
    if (uToRead == 0u) {
        return false;
    }
    if ((uToRead % 8) != 0 || uToRead < 8u) {










        ASURA_ASSERT(false, "Steam remote storage file has bad size/alignment");
        return false;
    }
    if (uToRead < uDataSize) {


        ASURA_ASSERT(false, "Steam remote storage file is smaller than the data size required");
        return false;
    }

    char *pcReadBuffer = static_cast<char *>(Asura_Allocate(uToRead, __FILE__, __LINE__, 0u));
    if (static_cast<unsigned int>(SteamRemoteStorage()->FileRead(szFilename, pcReadBuffer, uToRead)) != uToRead) {
        return false;
    }
    Asura_Encrypt::TEA_ResetKey();
    Asura_Encrypt::TEA_Decrypt(pcReadBuffer, uToRead);
    // RULE-EXCEPTION: R4, 16-bit checksum is stored at the start of the buffer
    const unsigned short usChecksum = *reinterpret_cast<unsigned short *>(pcReadBuffer);
    if (usChecksum != Asura_NetTransport_System::ComputeChecksum(pcReadBuffer + 2, uToRead - 2)) {






        ASURA_ASSERT(false, "Steam remote storage file checksum is wrong");
        return false;
    }
    Asura_Mem::Copy(pData, pcReadBuffer + 2, uDataSize);


    Asura_Deallocate(pcReadBuffer, __FILE__, __LINE__);
    return true;
} // pdbx: the closing brace's line entry is line 1097
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RemoteStorageFileExists is line 1101, but line 1098 is the first free one
// match: 0x01406B00
// Asura_PC_SteamworksClient::RemoteStorageFileExists
bool Asura_PC_SteamworksClient::RemoteStorageFileExists(const char *szFilename)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }



    if (!SteamRemoteStorage()) { ASURA_ASSERT(false, "No remote storage instance in steamworks"); return false; }
    return SteamRemoteStorage()->FileExists(szFilename);
} // pdbx: the closing brace's line entry is line 1111
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::IsFriend is line 1115, but line 1116 is the first free one


// match: 0x01406C80
// Asura_PC_SteamworksClient::IsFriend
bool Asura_PC_SteamworksClient::IsFriend(CSteamID xSteamID)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }
    if (SteamFriends()) {
        return SteamFriends()->GetFriendRelationship(xSteamID) == k_EFriendRelationshipFriend;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1123

// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::IsBlocked is line 1127, but line 1137 is the first free one
// match: 0x01406DB0
// Asura_PC_SteamworksClient::IsBlocked
bool Asura_PC_SteamworksClient::IsBlocked(CSteamID xSteamID)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }
    if (SteamFriends()) {
        const int iStatus = SteamFriends()->GetFriendRelationship(xSteamID);
        return (iStatus == k_EFriendRelationshipIgnored || iStatus == k_EFriendRelationshipIgnoredFriend);
    }
    return false;
} // pdbx: the closing brace's line entry is line 1139
// match: 0x01406F00
// Asura_PC_SteamworksClient::IsMuted
bool Asura_PC_SteamworksClient::IsMuted(CSteamID xSteamID)
{
    if (Asura_PC_SteamworksClient::s_pfnAsuraCallback_IsPlayerMuted != NULL) {
        return Asura_PC_SteamworksClient::s_pfnAsuraCallback_IsPlayerMuted(xSteamID);
    }
    return false;
} // pdbx: the closing brace's line entry is line 1149
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RegisterCallback_IsPlayerMuted is line 1152, but line 1173 is the first free one
// match: 0x01406F70
// Asura_PC_SteamworksClient::RegisterCallback_IsPlayerMuted
void Asura_PC_SteamworksClient::RegisterCallback_IsPlayerMuted(bool (__cdecl *pfnCallback)(const CSteamID))
{
    Asura_PC_SteamworksClient::s_pfnAsuraCallback_IsPlayerMuted = pfnCallback;
} // pdbx: the closing brace's line entry is line 1154
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::UnregisterCallback_IsPlayerMuted is line 1157, but line 1180 is the first free one
// match: 0x01406FB0
// Asura_PC_SteamworksClient::UnregisterCallback_IsPlayerMuted
void Asura_PC_SteamworksClient::UnregisterCallback_IsPlayerMuted()
{
    Asura_PC_SteamworksClient::s_pfnAsuraCallback_IsPlayerMuted = NULL;
} // pdbx: the closing brace's line entry is line 1159
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::GetServerAddress is line 1162, but line 1187 is the first free one
// match: 0x01406FF0
// Asura_PC_SteamworksClient::GetServerAddress
Asura_NetAddress Asura_PC_SteamworksClient::GetServerAddress()
{
    if (Asura_PC_SteamworksClient::IsConnectedToServer()) {
        return Asura_PC_SteamworksClient::s_xServerAddress;
    }

    ASURA_ASSERT(false, "Steamworks client is not connected to a server, cannot return server address");
    return Asura_NetAddress();
} // pdbx: the closing brace's line entry is line 1170
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::GetServerPort is line 1174, but line 1208 is the first free one
// match: 0x01407130
// Asura_PC_SteamworksClient::GetServerPort
unsigned short Asura_PC_SteamworksClient::GetServerPort()
{
    if (Asura_PC_SteamworksClient::IsConnectedToServer()) {
        return Asura_PC_SteamworksClient::s_usServerPort;
    }

    ASURA_ASSERT(false, "Steamworks client is not connected to a server, cannot return server address");
    return 0;
} // pdbx: the closing brace's line entry is line 1182
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::InitiateP2PConnection is line 1186, but line 1219 is the first free one
// match: 0x014071F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_PC_SteamworksClient::InitiateP2PConnection
bool Asura_PC_SteamworksClient::InitiateP2PConnection(CSteamID xSteamID) {


    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }
    Asura_PC_Steamworks_AuthTicket *pxTicket;


    if (!SteamUser()) { ASURA_ASSERT(false, "No steam user in steamworks"); return false; }
    if (Asura_PC_SteamworksClient::FindAuthTicket(xSteamID)) {




        ASURA_ASSERT(false, "Trying to establish a connection to a client we already have a ticket for");
        return false;
    }

    pxTicket = new Asura_PC_Steamworks_AuthTicket;
    if (pxTicket != NULL) {
        pxTicket->m_xSteamID = xSteamID;


        pxTicket->m_pcAuthData = static_cast<char *>(Asura_Allocate(1024u, __FILE__, __LINE__, 0u));
        pxTicket->m_xTicket = SteamUser()->GetAuthSessionTicket(pxTicket->m_pcAuthData, 1024, &pxTicket->m_uAuthDataSize);
        if (pxTicket->m_xTicket != 0u) {
            Asura_PC_SteamworksClient::s_xPeerAuthTicketList.AddToList(pxTicket, true);
            return true;
        } else {
            delete pxTicket;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1224
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::TerminateP2PConnection is line 1228, but line 1258 is the first free one





// match: 0x014075B0
// Asura_PC_SteamworksClient::TerminateP2PConnection
void Asura_PC_SteamworksClient::TerminateP2PConnection(CSteamID xSteamID)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }
    Asura_PC_Steamworks_AuthTicket *pxTicket;
    pxTicket = Asura_PC_SteamworksClient::FindAuthTicket(xSteamID);
    if (pxTicket == NULL) {
        return;
    }
    SteamUser()->CancelAuthTicket(pxTicket->m_xTicket);
    Asura_PC_SteamworksClient::s_xPeerAuthTicketList.RemoveFromList(pxTicket);
    delete pxTicket;
} // pdbx: the closing brace's line entry is line 1244
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::HandleUserConnection is line 1248, but line 1281 is the first free one





// match: 0x01407730
// Asura_PC_SteamworksClient::HandleUserConnection
bool Asura_PC_SteamworksClient::HandleUserConnection(const void *pAuthData, const unsigned int uAuthDataSize, CSteamID xSteamID)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }
    int iAuthDataSize;
    EBeginAuthSessionResult xResult;

    if (!SteamUser()) { ASURA_ASSERT(false, "No steam user in steamworks"); return false; }
    iAuthDataSize = uAuthDataSize;
    xResult = SteamUser()->BeginAuthSession(pAuthData, iAuthDataSize, xSteamID);
    return xResult == k_EBeginAuthSessionResultOK;
} // pdbx: the closing brace's line entry is line 1264
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::HandleUserDisconnection is line 1268, but line 1304 is the first free one






// match: 0x014078D0
// Asura_PC_SteamworksClient::HandleUserDisconnection
void Asura_PC_SteamworksClient::HandleUserDisconnection(CSteamID xSteamID)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }



    if (!SteamUser()) { ASURA_ASSERT(false, "No steam user in steamworks"); return; }
    SteamUser()->EndAuthSession(xSteamID);
} // pdbx: the closing brace's line entry is line 1278
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::FindAuthTicket is line 1282, but line 1322 is the first free one


// match: 0x01407A50
// Asura_PC_SteamworksClient::FindAuthTicket
Asura_PC_Steamworks_AuthTicket *Asura_PC_SteamworksClient::FindAuthTicket(CSteamID xSteamID)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return NULL; }
    Asura_List_It<Asura_PC_Steamworks_AuthTicket> xIter(Asura_PC_SteamworksClient::s_xPeerAuthTicketList);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_PC_Steamworks_AuthTicket *pxTicket = xIter.GetCurrent();
        if (pxTicket != NULL && pxTicket->m_xSteamID == xSteamID) {
            return pxTicket;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1298
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::Callback_TicketResponse is line 1302, but line 1343 is the first free one
// match: 0x01407BB0
// Asura_PC_SteamworksClient::Callback_TicketResponse
void Asura_PC_SteamworksClient::Callback_TicketResponse(const ValidateAuthTicketResponse_t *const pxParam)
{
    if (pxParam->m_eAuthSessionResponse == k_EAuthSessionResponseOK) {
        Asura_PC_SteamworksClient::RunCallback_AcceptClient(pxParam->m_SteamID);
        return;
    }
    Asura_PC_SteamworksClient::RunCallback_RejectClient(pxParam->m_SteamID, pxParam->m_eAuthSessionResponse);
} // pdbx: the closing brace's line entry is line 1311
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RunCallback_AcceptClient is line 1315, but line 1354 is the first free one
// match: 0x01407C40
// Asura_PC_SteamworksClient::RunCallback_AcceptClient
void Asura_PC_SteamworksClient::RunCallback_AcceptClient(CSteamID xSteamID)
{
    if (Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientAccept != NULL) {
        Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientAccept(xSteamID, Asura_PC_SteamworksClient::s_pCallbackUserData_Accept);
    }
} // pdbx: the closing brace's line entry is line 1320
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RunCallback_RejectClient is line 1324, but line 1365 is the first free one
// match: 0x01407CC0
// Asura_PC_SteamworksClient::RunCallback_RejectClient
void Asura_PC_SteamworksClient::RunCallback_RejectClient(CSteamID xSteamID, EAuthSessionResponse eReason)
{
    if (Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientReject != NULL) {
        Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientReject(xSteamID, eReason, Asura_PC_SteamworksClient::s_pCallbackUserData_Reject);
    }
} // pdbx: the closing brace's line entry is line 1329
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RegisterCallback_ClientAccept is line 1333, but line 1376 is the first free one
// match: 0x01407D40
// Asura_PC_SteamworksClient::RegisterCallback_ClientAccept
void Asura_PC_SteamworksClient::RegisterCallback_ClientAccept(void (__cdecl *pfnCallback)(const CSteamID, void *), void *pUserData)
{
    Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientAccept = pfnCallback;
    Asura_PC_SteamworksClient::s_pCallbackUserData_Accept = pUserData;
} // pdbx: the closing brace's line entry is line 1336
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RegisterCallback_ClientReject is line 1340, but line 1384 is the first free one
// match: 0x01407D90
// Asura_PC_SteamworksClient::RegisterCallback_ClientReject
void Asura_PC_SteamworksClient::RegisterCallback_ClientReject(void (__cdecl *pfnCallback)(const CSteamID, EAuthSessionResponse, void *), void *pUserData)
{
    Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientReject = pfnCallback;
    Asura_PC_SteamworksClient::s_pCallbackUserData_Reject = pUserData;
} // pdbx: the closing brace's line entry is line 1343
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::UnregisterCallback_ClientAccept is line 1347, but line 1392 is the first free one
// match: 0x01407DE0
// Asura_PC_SteamworksClient::UnregisterCallback_ClientAccept
void Asura_PC_SteamworksClient::UnregisterCallback_ClientAccept(const bool bOnlyIfUserDataMatches, const void *pUserData)
{
    if (bOnlyIfUserDataMatches && pUserData != Asura_PC_SteamworksClient::s_pCallbackUserData_Accept) {
        return;
    }
    Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientAccept = NULL;
    Asura_PC_SteamworksClient::s_pCallbackUserData_Accept = NULL;
} // pdbx: the closing brace's line entry is line 1354
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::UnregisterCallback_ClientReject is line 1358, but line 1403 is the first free one
// match: 0x01407E50
// Asura_PC_SteamworksClient::UnregisterCallback_ClientReject
void Asura_PC_SteamworksClient::UnregisterCallback_ClientReject(const bool bOnlyIfUserDataMatches, const void *pUserData)
{
    if (bOnlyIfUserDataMatches && pUserData != Asura_PC_SteamworksClient::s_pCallbackUserData_Reject) {
        return;
    }
    Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientReject = NULL;
    Asura_PC_SteamworksClient::s_pCallbackUserData_Reject = NULL;
} // pdbx: the closing brace's line entry is line 1365
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::GetAuthTicketForClient is line 1369, but line 1414 is the first free one





// match: 0x01407EC0
// Asura_PC_SteamworksClient::GetAuthTicketForClient
bool Asura_PC_SteamworksClient::GetAuthTicketForClient(CSteamID xSteamID, char *&pcAuthData, unsigned int &uAuthDataSize)
{
    if (!Asura_PC_Steamworks::IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return false; }
    Asura_PC_Steamworks_AuthTicket *pxTicket;
    pxTicket = Asura_PC_SteamworksClient::FindAuthTicket(xSteamID);
    if (pxTicket != NULL) {
        pcAuthData = pxTicket->m_pcAuthData;
        uAuthDataSize = pxTicket->m_uAuthDataSize;
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1383
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::ClearAuthTicketForClient is line 1387, but line 1432 is the first free one
// match: 0x01407FC0
// Asura_PC_SteamworksClient::ClearAuthTicketForClient
void Asura_PC_SteamworksClient::ClearAuthTicketForClient(CSteamID xSteamID)
{
    Asura_PC_Steamworks_AuthTicket *pxTicket;
    pxTicket = Asura_PC_SteamworksClient::FindAuthTicket(xSteamID);
    if (pxTicket != NULL) {
        pxTicket->ClearAuthData();
    }
} // pdbx: the closing brace's line entry is line 1394
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::SetVoiceSendList is line 1398, but line 1443 is the first free one
// match: 0x01408030
// Asura_PC_SteamworksClient::SetVoiceSendList
void Asura_PC_SteamworksClient::SetVoiceSendList(const CSteamID *pxPeerList, const unsigned int uListSize)
{
    Asura_List_It<Asura_SC_PeerConnection> xIter(Asura_PC_SteamworksClient::s_xPeerConnectionList);
    for (; !xIter.Done(); xIter.Next()) {
        bool bFound = false;
        Asura_SC_PeerConnection *pxPeerSocket = xIter.GetCurrent();
        for (unsigned int uListItem = 0u; uListItem < uListSize; uListItem++) {
            if (pxPeerList[uListItem].IsValid() && pxPeerSocket->GetSteamID() == pxPeerList[uListItem]) {
                pxPeerSocket->FlagForVoice(true);
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            pxPeerSocket->FlagForVoice(false);
        }
    }
} // pdbx: the closing brace's line entry is line 1422
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::FindPeerConnection is line 1425, but line 1478 is the first free one
// match: 0x014081E0
// Asura_PC_SteamworksClient::FindPeerConnection
Asura_SC_PeerConnection *Asura_PC_SteamworksClient::FindPeerConnection(const CSteamID &xPeerID)
{
    Asura_List_It<Asura_SC_PeerConnection> xIter(Asura_PC_SteamworksClient::s_xPeerConnectionList);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SC_PeerConnection *pxPeerConnection = xIter.GetCurrent();
        if (pxPeerConnection != NULL && pxPeerConnection->GetSteamID() == xPeerID) {
            return pxPeerConnection;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1439
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::AddPeerConnection is line 1442, but line 1495 is the first free one












// match: 0x014082D0
// Asura_PC_SteamworksClient::AddPeerConnection
bool Asura_PC_SteamworksClient::AddPeerConnection(const CSteamID &xPeerID, bool bVirtual)
{
    Asura_SC_PeerConnection *pxExistingPeer = Asura_PC_SteamworksClient::FindPeerConnection(xPeerID);
    if (pxExistingPeer != NULL) {
        ASURA_OUTPUT_TO_DEBUGGER("AddPeerConnection() - already connected to %s (%d/%d)\n",
            SteamFriends()->GetFriendPersonaName(xPeerID), pxExistingPeer->GetReferenceCount(true), pxExistingPeer->GetReferenceCount(false));
        pxExistingPeer->IncReferenceCount(bVirtual);
        return true;
    }



    Asura_SC_PeerConnection *pxNewPeer = new Asura_SC_PeerConnection(xPeerID);
    if (pxNewPeer != NULL) {
        pxNewPeer->IncReferenceCount(bVirtual);
        ASURA_OUTPUT_TO_DEBUGGER("AddPeerConnection() - new connection to %s (ref count now (real/all) %d/%d)\n",
            SteamFriends()->GetFriendPersonaName(xPeerID), pxNewPeer->GetReferenceCount(true), pxNewPeer->GetReferenceCount(false));
        Asura_PC_SteamworksClient::s_xPeerConnectionList.AddToList(pxNewPeer, true);
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1466
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::RemovePeerConnection is line 1469, but line 1526 is the first free one
// match: 0x01408660
// Asura_PC_SteamworksClient::RemovePeerConnection
bool Asura_PC_SteamworksClient::RemovePeerConnection(const CSteamID &xPeerID, bool bVirtual)
{
    Asura_List_ReverseIt<Asura_SC_PeerConnection> xIter(Asura_PC_SteamworksClient::s_xPeerConnectionList);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_SC_PeerConnection *pxVoicePeer = xIter.GetCurrent();
        if (pxVoicePeer != NULL && pxVoicePeer->GetSteamID() == xPeerID) {
            const bool bExculdingVirtual = true;
            pxVoicePeer->DecReferenceCount(bVirtual);
            if (!pxVoicePeer->GetReferenceCount(bExculdingVirtual)) {
                Asura_SteamReliableSocket_Listener::PeerConnectionLost(xPeerID);
                Asura_SteamReliableSocket_Client::PeerConnectionLost(xPeerID);
                ASURA_OUTPUT_TO_DEBUGGER("PeerConnection to %s lost\n", SteamFriends()->GetFriendPersonaName(xPeerID));
            }
            if (!pxVoicePeer->GetReferenceCount(false)) {
                delete pxVoicePeer;
                xIter.DeleteCurrent();
                ASURA_OUTPUT_TO_DEBUGGER("RemovePeerConnection() to %s\n", SteamFriends()->GetFriendPersonaName(xPeerID));
                return true;
            } else {
                ASURA_OUTPUT_TO_DEBUGGER("RemovePeerConnection() - %s (ref count now (real/all) %d/%d)\n",
                    SteamFriends()->GetFriendPersonaName(xPeerID), pxVoicePeer->GetReferenceCount(true), pxVoicePeer->GetReferenceCount(false));
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1509
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::SendDataToPeer is line 1513, but line 1573 is the first free one

















// match: 0x01408A80
// Asura_PC_SteamworksClient::SendDataToPeer
bool Asura_PC_SteamworksClient::SendDataToPeer(const CSteamID &xPeerID, unsigned short usVPort, unsigned short usType, const void *pData, unsigned int uDataSize, bool bReliable)
{
    Asura_SC_PeerConnection *pxPeer = Asura_PC_SteamworksClient::FindPeerConnection(xPeerID);
    ASURA_ASSERTF(pxPeer, "Could not find peer 0x%016llx", xPeerID.ConvertToUint64());
    if (pxPeer != NULL) {
        unsigned int auBuffer[512];
        void *const pBuffer = &auBuffer;
        Asura_Steam_Msg_Header *pxMessage = static_cast<Asura_Steam_Msg_Header *>(pBuffer);
        pxMessage->SetType(usType, usVPort);
        unsigned int uBytesToCopy = Asura_Maths::Min<unsigned int>(uDataSize, 2040);
        Asura_Mem::Copy(pxMessage->GetMessageBody(), pData, uBytesToCopy);
        EP2PSend eSendType = bReliable ? k_EP2PSendReliable : k_EP2PSendUnreliable;
        return pxPeer->SendPacket(pxMessage, uBytesToCopy + 8, eSendType);
    }
    return false;
} // pdbx: the closing brace's line entry is line 1536
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::Callback_PeerConnectionRequest is line 1539, but line 1613 is the first free one
// match: 0x01408C70
// Asura_PC_SteamworksClient::Callback_PeerConnectionRequest
void Asura_PC_SteamworksClient::Callback_PeerConnectionRequest(const P2PSessionRequest_t *const pxCallbackData)
{
    Asura_SC_PeerConnection *pxConnection = Asura_PC_SteamworksClient::FindPeerConnection(pxCallbackData->m_steamIDRemote);
    if (pxConnection != NULL) {
        pxConnection->SetActive();
    }
} // pdbx: the closing brace's line entry is line 1546
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::Callback_PeerConnectionFail is line 1549, but line 1624 is the first free one







// match: 0x01408D90
// Asura_PC_SteamworksClient::Callback_PeerConnectionFail
void Asura_PC_SteamworksClient::Callback_PeerConnectionFail(const P2PSessionConnectFail_t *const pxCallbackData)
{
    Asura_SC_PeerConnection *pxConnection = Asura_PC_SteamworksClient::FindPeerConnection(pxCallbackData->m_steamIDRemote);
    ASURA_ASSERT(pxConnection, "Peer connection failure for unknown connection");
    if (pxConnection != NULL) {
        ASURA_OUTPUT_TO_DEBUGGER("Peer connection to %s failed, reason %d\n", SteamFriends()->GetFriendPersonaName(pxCallbackData->m_steamIDRemote), pxCallbackData->m_eP2PSessionError);
        switch (pxCallbackData->m_eP2PSessionError) {
        case k_EP2PSessionErrorNotRunningApp:
        case k_EP2PSessionErrorNoRightsToApp:
        case k_EP2PSessionErrorDestinationNotLoggedIn:
            { pxConnection->SetInError(true);
            break; }
        case k_EP2PSessionErrorTimeout:
            { pxConnection->SetInError(false);
            break; }
        default:
            { pxConnection->SetInError(true);








            ASURA_ASSERTF(false, "Unknown P2PSessionConnectFail_t error %d - treating as fatal", pxCallbackData->m_eP2PSessionError);
            break; }
        }
    }
} // pdbx: the closing brace's line entry is line 1578
// pdbx: overlap: the first line entry of Asura_PC_SteamworksClient::Callback_PersonaStateChanged is line 1582, but line 1663 is the first free one
// match: 0x01409010
// Asura_PC_SteamworksClient::Callback_PersonaStateChanged
void Asura_PC_SteamworksClient::Callback_PersonaStateChanged(const PersonaStateChange_t *const pxParam)
{
    if (pxParam != NULL && pxParam->m_nChangeFlags == 1) {
        if (pxParam->m_ulSteamID == SteamUser()->GetSteamID().ConvertToUint64()) {
            if (SteamFriends()) {
                const char *szPersona = SteamFriends()->GetPersonaName();
                MultiByteToWideChar(65001, 0, szPersona, -1, Asura_PC_SteamworksClient::s_awcSteamIDText, 128);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1593

// pdbx: globals the PDB places in Asura_PC_SteamworksClient.obj (their lines are not recorded):
//   0x01A311A0  bool Asura_PC_SteamworksClient::s_bAllowVoicePlayback;
//   0x01E6154A  bool Asura_PC_SteamworksClient::s_bUpdateDebugOutput;
//   0x01E6154C  char *Asura_PC_SteamworksClient::s_pcVoicePlaybackMemory;
//   0x01E61550  Asura_MemHeap *Asura_PC_SteamworksClient::s_pxVoicePlaybackMemHeap;
//   0x01E61558  Asura_NetAddress Asura_PC_SteamworksClient::s_xServerAddress;
//   0x01E61568  wchar_t Asura_PC_SteamworksClient::s_awcSteamIDText[128];
//   0x01E61668  unsigned int Asura_SC_PeerConnection::s_uFlaggedForVoice;
//   0x01E6166C  char *Asura_PC_SteamworksClient::s_pcAuthBlob;
//   0x01E61670  unsigned int Asura_PC_SteamworksClient::s_uAuthBlobSize;
//   0x01E61674  bool Asura_PC_SteamworksClient::s_bConnectedToServer;
//   0x01E61675  bool Asura_PC_SteamworksClient::s_bVoiceRecActive;
//   0x01E61676  bool Asura_PC_SteamworksClient::s_bMicrophoneAttached;
//   0x01E61677  bool Asura_PC_SteamworksClient::s_bLocalPlayerTalking;
//   0x01E61678  unsigned short Asura_PC_SteamworksClient::s_usServerPort;
//   0x01E6167C  char *Asura_PC_SteamworksClient::s_pcVoiceRecData;
//   0x01E61680  unsigned int Asura_PC_SteamworksClient::s_uVoiceRecDataSize;
//   0x01E61684  unsigned int Asura_PC_SteamworksClient::s_uLastVoiceRecUpdate;
//   0x01E61688  void *Asura_PC_SteamworksClient::s_pCallbackUserData_Accept;
//   0x01E6168C  void *Asura_PC_SteamworksClient::s_pCallbackUserData_Reject;
//   0x01E61690  void (__cdecl *Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientAccept)(const CSteamID, void *);
//   0x01E61694  void (__cdecl *Asura_PC_SteamworksClient::s_pfnAsuraCallback_ClientReject)(const CSteamID, EAuthSessionResponse, void *);
//   0x01E61698  bool (__cdecl *Asura_PC_SteamworksClient::s_pfnAsuraCallback_IsPlayerMuted)(const CSteamID);
//   0x01E617F8  void *(__cdecl *Asura_List<Asura_SC_PeerConnection>::s_pMemSupplyFuncPtr)();
//   0x01E617FC  void (__cdecl *Asura_List<Asura_SC_PeerConnection>::s_pMemReturnFuncPtr)(void *);
//   0x01E61800  void (__cdecl *Asura_List<Asura_SC_PeerVoice>::s_pMemReturnFuncPtr)(void *);
//   0x01E61804  void *(__cdecl *Asura_List<Asura_PC_Steamworks_AuthTicket>::s_pMemSupplyFuncPtr)();
//   0x01E6180C  void (__cdecl *Asura_List<Asura_PC_Steamworks_AuthTicket>::s_pMemReturnFuncPtr)(void *);

// pdbx: functions the PDB places in Asura_PC_SteamworksClient.obj whose lines are in other files (or that have none):
//   0x0140AB60  Asura_List<Asura_SC_PeerConnection>::Asura_List<Asura_SC_PeerConnection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:73
//   0x0140ABC0  Asura_List<Asura_SC_PeerVoice>::Asura_List<Asura_SC_PeerVoice>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:73
//   0x0140AC20  Asura_List<Asura_PC_Steamworks_AuthTicket>::Asura_List<Asura_PC_Steamworks_AuthTicket>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:73
//   0x0140C000  Asura_List<Asura_SC_PeerConnection>::~Asura_List<Asura_SC_PeerConnection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:77
//   0x0140C130  Asura_List<Asura_SC_PeerVoice>::~Asura_List<Asura_SC_PeerVoice>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:77
//   0x0140C260  Asura_List<Asura_PC_Steamworks_AuthTicket>::~Asura_List<Asura_PC_Steamworks_AuthTicket>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:77
//   0x01409670  Asura_List<Asura_SC_PeerConnection>::AddToList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:91
//   0x01409AD0  Asura_List<Asura_PC_Steamworks_AuthTicket>::AddToList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:91
//   0x0140A660  Asura_List<Asura_PC_Steamworks_AuthTicket>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:229
//   0x01409C40  Asura_List<Asura_PC_Steamworks_AuthTicket>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:247
//   0x014097E0  Asura_List<Asura_SC_PeerConnection>::PopHeadObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:280
//   0x01409980  Asura_List<Asura_SC_PeerVoice>::PopHeadObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:280
//   0x01409D00  Asura_List<Asura_PC_Steamworks_AuthTicket>::PopHeadObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:280
//   0x0140C050  Asura_List<Asura_SC_PeerConnection>::ClearList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:350
//   0x0140C180  Asura_List<Asura_SC_PeerVoice>::ClearList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:350
//   0x0140C2B0  Asura_List<Asura_PC_Steamworks_AuthTicket>::ClearList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:350
//   0x014098F0  Asura_List<Asura_SC_PeerConnection>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:376
//   0x01409940  Asura_List<Asura_SC_PeerConnection>::GetNumEntries  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:380
//   0x01409A90  Asura_List<Asura_SC_PeerVoice>::GetNumEntries  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:380
//   0x01409E10  Asura_List<Asura_PC_Steamworks_AuthTicket>::GetNumEntries  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:380
//   0x0140A550  Asura_List<Asura_SC_PeerConnection>::RemoveNodeFromList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:410
//   0x0140A840  Asura_List<Asura_PC_Steamworks_AuthTicket>::RemoveNodeFromList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:410
//   0x01409F70  Asura_List_It<Asura_SC_PeerConnection>::Asura_List_It<Asura_SC_PeerConnection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:466
//   0x0140A0C0  Asura_List_It<Asura_SC_PeerVoice>::Asura_List_It<Asura_SC_PeerVoice>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:466
//   0x0140A210  Asura_List_It<Asura_PC_Steamworks_AuthTicket>::Asura_List_It<Asura_PC_Steamworks_AuthTicket>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:466
//   0x01409FD0  Asura_List_It<Asura_SC_PeerConnection>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:481
//   0x0140A120  Asura_List_It<Asura_SC_PeerVoice>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:481
//   0x0140A270  Asura_List_It<Asura_PC_Steamworks_AuthTicket>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:481
//   0x0140A010  Asura_List_It<Asura_SC_PeerConnection>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:500
//   0x0140A160  Asura_List_It<Asura_SC_PeerVoice>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:500
//   0x0140A2B0  Asura_List_It<Asura_PC_Steamworks_AuthTicket>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:500
//   0x0140A070  Asura_List_It<Asura_SC_PeerConnection>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:509
//   0x0140A1C0  Asura_List_It<Asura_SC_PeerVoice>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:509
//   0x0140A310  Asura_List_It<Asura_PC_Steamworks_AuthTicket>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:509
//   0x0140A6F0  Asura_List_It<Asura_SC_PeerConnection>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:515
//   0x0140A740  Asura_List_It<Asura_SC_PeerVoice>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:515
//   0x0140A790  Asura_List_It<Asura_PC_Steamworks_AuthTicket>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:515
//   0x0140A360  Asura_List_ReverseIt<Asura_SC_PeerConnection>::Asura_List_ReverseIt<Asura_SC_PeerConnection>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:592
//   0x0140A3C0  Asura_List_ReverseIt<Asura_SC_PeerConnection>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:607
//   0x0140A400  Asura_List_ReverseIt<Asura_SC_PeerConnection>::DeleteCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:613
//   0x0140A480  Asura_List_ReverseIt<Asura_SC_PeerConnection>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:626
//   0x0140A500  Asura_List_ReverseIt<Asura_SC_PeerConnection>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:647
//   0x0140A7E0  Asura_List_ReverseIt<Asura_SC_PeerConnection>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:653
//   0x0140AAE0  Asura_StringBuffer<256>::VPrint  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:839
//   0x0140A9C0  Asura_StringBuffer<256>::Print  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:851
//   0x0140A950  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x0140AA70  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0140AC80  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:297
//   0x0140B1C0  Asura_PC_Steam_Callback<P2PSessionRequest_t>::Asura_PC_Steam_Callback<P2PSessionRequest_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:297
//   0x0140B640  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::Asura_PC_Steam_Callback<P2PSessionConnectFail_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:297
//   0x0140BAC0  Asura_PC_Steam_Callback<PersonaStateChange_t>::Asura_PC_Steam_Callback<PersonaStateChange_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:297
//   0x0140C390  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::~Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:305
//   0x0140C3D0  Asura_PC_Steam_Callback<P2PSessionRequest_t>::~Asura_PC_Steam_Callback<P2PSessionRequest_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:305
//   0x0140C410  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::~Asura_PC_Steam_Callback<P2PSessionConnectFail_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:305
//   0x0140C450  Asura_PC_Steam_Callback<PersonaStateChange_t>::~Asura_PC_Steam_Callback<PersonaStateChange_t>  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:305
//   0x0140AD10  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:308
//   0x0140B250  Asura_PC_Steam_Callback<P2PSessionRequest_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:308
//   0x0140B6D0  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:308
//   0x0140BB50  Asura_PC_Steam_Callback<PersonaStateChange_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:308
//   0x0140AD80  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:316
//   0x0140B2C0  Asura_PC_Steam_Callback<P2PSessionRequest_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:316
//   0x0140B740  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:316
//   0x0140BBC0  Asura_PC_Steam_Callback<PersonaStateChange_t>::Run  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:316
//   0x01409190  Asura_PC_Steam_Callback<P2PSessionRequest_t>::Register  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:329
//   0x01409370  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::Register  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:329
//   0x01409550  Asura_PC_Steam_Callback<PersonaStateChange_t>::Register  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:329
//   0x01409E50  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::Register  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:329
//   0x014092B0  Asura_PC_Steam_Callback<P2PSessionRequest_t>::Unregister  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:348
//   0x01409490  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::Unregister  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:348
//   0x0140AEE0  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::Unregister  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:348
//   0x0140BD20  Asura_PC_Steam_Callback<PersonaStateChange_t>::Unregister  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:348
//   0x0140AFA0  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::Set  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:355
//   0x0140B420  Asura_PC_Steam_Callback<P2PSessionRequest_t>::Set  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:355
//   0x0140B8A0  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::Set  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:355
//   0x0140BDE0  Asura_PC_Steam_Callback<PersonaStateChange_t>::Set  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:355
//   0x0140B090  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::UnSet  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:373
//   0x0140B510  Asura_PC_Steam_Callback<P2PSessionRequest_t>::UnSet  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:373
//   0x0140B990  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::UnSet  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:373
//   0x0140BED0  Asura_PC_Steam_Callback<PersonaStateChange_t>::UnSet  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:373
//   0x0140B180  Asura_PC_Steam_Callback<ValidateAuthTicketResponse_t>::GetCallbackSizeBytes  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:383
//   0x0140B600  Asura_PC_Steam_Callback<P2PSessionRequest_t>::GetCallbackSizeBytes  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:383
//   0x0140BA80  Asura_PC_Steam_Callback<P2PSessionConnectFail_t>::GetCallbackSizeBytes  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:383
//   0x0140BFC0  Asura_PC_Steam_Callback<PersonaStateChange_t>::GetCallbackSizeBytes  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworks.h:383
//   0x01404520  Asura_Steam_Msg_Header::Asura_Steam_Msg_Header  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:41
//   0x014041A0  Asura_Steam_Msg_Header::IsValid  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:47
//   0x014041F0  Asura_Steam_Msg_Header::SetType  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:52
//   0x01404250  Asura_Steam_Msg_Header::GetType  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:60
//   0x01404290  Asura_Steam_Msg_Header::GetMessageBody  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:65
//   0x014042D0  ASC_Msg_Voice::GetDataAddress  c:\sourcecode\asura_root\asura\pc\network\steamworks\asura_pc_steamworksmessages.h:170
//   0x01405900  CSteamID::CSteamID  c:\sourcecode\asura_root\middleware\steam\steamclientpublic.h:358
//   0x01405970  CSteamID::InstancedSet  c:\sourcecode\asura_root\middleware\steam\steamclientpublic.h:410
//   0x01404E80  Asura_SC_PeerVoice::`scalar deleting destructor'  (no line entries)
//   0x01404F80  Asura_SC_PeerConnection::`scalar deleting destructor'  (no line entries)
//   0x01405130  Asura_PC_Steamworks_AuthTicket::`scalar deleting destructor'  (no line entries)
//   0x0190B160  `dynamic atexit destructor for 'Asura_PC_SteamworksClient::s_xPeerConnectionList''  (no line entries)
//   0x0190B1B0  `dynamic atexit destructor for 'Asura_PC_SteamworksClient::s_xPeerVoices''  (no line entries)
//   0x0190B200  `dynamic atexit destructor for 'Asura_PC_SteamworksClient::s_xPeerAuthTicketList''  (no line entries)
//   0x0190B250  `dynamic atexit destructor for 'Asura_PC_SteamworksClient::s_xCallback_TicketResponse''  (no line entries)
//   0x0190B2A0  `dynamic atexit destructor for 'Asura_PC_SteamworksClient::s_xCallback_PeerConnectionRequest''  (no line entries)
//   0x0190B2F0  `dynamic atexit destructor for 'Asura_PC_SteamworksClient::s_xCallback_PeerConnectionFail''  (no line entries)
//   0x0190B340  `dynamic atexit destructor for 'Asura_PC_SteamworksClient::s_xCallback_PersonaStateChanged''  (no line entries)
