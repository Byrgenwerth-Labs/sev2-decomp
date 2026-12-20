#include "Network/Steamworks/Asura_PC_NetSocketSteamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksClient.h"
#include "Network/Steamworks/Asura_PC_SteamworksMessages.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_InternetSimulation.h"

static const unsigned int uASURA_PC_NETSOCKET_STEAMWORKS_MAX_MSG_SIZE = 1192u;
static const unsigned int uASURA_PC_NETSOCKET_STEAMWORKS_BUFFER_SIZE = 0x40000u;






















// data: 0x01E611CC
Asura_PC_NetSocketSteamworksP2P *Asura_PC_NetSocketSteamworksP2P::s_pxThis = NULL;

// match: 0x013FA550
Asura_PC_NetSocketSteamworksP2P::Asura_PC_NetSocketSteamworksP2P() : Asura_NetSocket(0, 0)
    , m_iLastError(0), m_uNumPackets(0u)
{
    m_pcBuffer = new char[uASURA_PC_NETSOCKET_STEAMWORKS_BUFFER_SIZE];
    m_pcBufferPos = m_pcBuffer;

    ASURA_ASSERT(!s_pxThis, "only one instance supported");
    s_pxThis = this;
}
// match: 0x013FA6F0
Asura_PC_NetSocketSteamworksP2P::~Asura_PC_NetSocketSteamworksP2P()
{
    delete[] m_pcBuffer;

    ASURA_ASSERT(s_pxThis == this, "wrong instance");
    s_pxThis = NULL;
}
// match: 0x013FA7E0
int Asura_PC_NetSocketSteamworksP2P::API_GetLastError()
{
    return m_iLastError;
}
// match: 0x013FA820
bool Asura_PC_NetSocketSteamworksP2P::BufferMessage(const void *pData, unsigned int uSize, unsigned __int64 ulFromSteamID)
{
    ASURA_ASSERT(uSize <= uASURA_PC_NETSOCKET_STEAMWORKS_MAX_MSG_SIZE, "message too big");
    if (uSize > uASURA_PC_NETSOCKET_STEAMWORKS_MAX_MSG_SIZE) {
        return false;
    }

    if (s_pxThis != NULL) {
        return s_pxThis->BufferMessageInternal(pData, uSize, ulFromSteamID);
    }

    return false;
}


// match: 0x013FA910
bool Asura_PC_NetSocketSteamworksP2P::BufferMessageInternal(const void *pData, unsigned int uSize, unsigned __int64 ulFromSteamID)
{
    const unsigned int uRequiredBuffer = uSize + sizeof(uSize) + sizeof(ulFromSteamID);
    if (m_pcBufferPos + uRequiredBuffer > m_pcBuffer + uASURA_PC_NETSOCKET_STEAMWORKS_BUFFER_SIZE) {
        return false;
    }

    Asura_Mem::Copy(m_pcBufferPos, &uSize, sizeof(uSize));
    m_pcBufferPos += sizeof(uSize);
    Asura_Mem::Copy(m_pcBufferPos, &ulFromSteamID, sizeof(ulFromSteamID));
    m_pcBufferPos += sizeof(ulFromSteamID);
    Asura_Mem::Copy(m_pcBufferPos, pData, uSize);
    m_pcBufferPos += uSize;
    ++m_uNumPackets;
    return true;
}
// match: 0x013FAA30
bool Asura_PC_NetSocketSteamworksP2P::API_Bind(Asura_NetAddress xAddress, unsigned short &usPort)
{
    usPort = static_cast<unsigned short>(Asura_NetworkUtilities::GetNetSocketDefaultPort());
    m_usPort = static_cast<unsigned short>(Asura_NetworkUtilities::GetNetSocketDefaultPort());
    m_bConnected = true;
    return true;
}

// match: 0x013FAAA0
void Asura_PC_NetSocketSteamworksP2P::API_Close()
{
}


// match: 0x013FAAE0
bool Asura_PC_NetSocketSteamworksP2P::API_ReceiveMessages()
{
    Asura_InternetSimulation::Update(this, Asura_NetSocket::HandleMessage_Callback);

    const char *pcBuffer = m_pcBuffer;
    while (m_uNumPackets != 0u) {
        --m_uNumPackets;

        unsigned int uSize = 0u;
        unsigned __int64 ulFromSteamID = 0;

        Asura_Mem::Copy(&uSize, pcBuffer, sizeof(uSize));
        pcBuffer += sizeof(uSize);

        Asura_Mem::Copy(&ulFromSteamID, pcBuffer, sizeof(ulFromSteamID));
        pcBuffer += sizeof(ulFromSteamID);

        const int iBytesReceived = uSize;

        Asura_NetAddress xAddress;
        xAddress.SetFromCSteamID(ulFromSteamID);

        if (!Asura_InternetSimulation::AddToBuffer(pcBuffer, iBytesReceived, xAddress, static_cast<unsigned short>(Asura_NetworkUtilities::GetNetSocketDefaultPort()))) {
            HandleMessage(pcBuffer, iBytesReceived, xAddress, static_cast<unsigned short>(Asura_NetworkUtilities::GetNetSocketDefaultPort()));
        }

        pcBuffer += uSize;
    }





    ASURA_ASSERT(pcBuffer == m_pcBufferPos, "didn't empty buffer");
    m_pcBufferPos = m_pcBuffer;
    return true;
}


// match: 0x013FAE30
bool Asura_PC_NetSocketSteamworksP2P::API_SendTo(const Asura_NetSocket_MessageInfo *pxMessageInfo)
{
    if (!pxMessageInfo->m_xAddress.GetAsCSteamID().IsValid())
    {

        ASURA_ASSERT(pxMessageInfo->m_xAddress.m_uAddress == 0xffffffff, "invalid steam ID");
        return false;
    }

    const unsigned int uLength = pxMessageInfo->m_iLength;
    if (uLength > uASURA_PC_NETSOCKET_STEAMWORKS_MAX_MSG_SIZE) {
        m_iLastError = WSAEMSGSIZE;
        return false;
    }

    const bool bReliable = false;
    if (Asura_PC_SteamworksClient::SendDataToPeer(pxMessageInfo->m_xAddress.GetAsCSteamID(), 0, 3, pxMessageInfo->m_pcMessage, uLength, bReliable)) {
        m_iLastError = 0;
        return true;
    }

    m_iLastError = WSAEOPNOTSUPP;
    return false;
}

// match: 0x013FAF80
void Asura_PC_NetSocketSteamworksP2P::API_SetBroadcastEnabled(bool bEnabled)
{
}
