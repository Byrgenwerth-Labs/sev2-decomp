#pragma once

#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Platform_NetSocket.h"

class Asura_NetConnection;
struct Asura_NetSocket_MessageInfo;

// vtable: 0x0197F244
class Asura_NetSocket {
public:
    Asura_NetSocket(int iType, int iProtocol);
private:
    Asura_NetSocket(const Asura_NetSocket &);
public:
    static void Destroy(Asura_NetSocket *pxSocket);
protected:
    virtual ~Asura_NetSocket(); // vtable +0x00
public:
    bool Bind(Asura_NetAddress xAddress, unsigned short &usPort) { return API_Bind(xAddress, usPort); } // match: 0x0106BCD0
    void Close();
    void Update();
    bool Send(Asura_NetAddress xAddress, unsigned short usPort, const char *pcMessage, int iLength, bool bEncrypted);
    void FatalError();
    void CloseAllConnections(bool bForce, Asura_Close_Reason eReason);
    bool HandleMessage(const char *pcMessage, int iLength, Asura_NetAddress xAddress, unsigned short usPort);
    bool ResetConnection(Asura_NetAddress xAddress, unsigned short usPort);
    Asura_NetConnection *FindConnection(Asura_NetAddress xAddress, unsigned short usPort) const;
    Asura_NetConnection *CreateConnection(Asura_NetAddress xRemoteAddress, unsigned short uRemotePort, int iTimeOut, bool bBlocking, bool bInitiate);
    virtual void AllocateConnectionsArray(unsigned int uMaxNumConnections); // vtable +0x04
    virtual void DeallocateConnectionsArray(); // vtable +0x08
    unsigned int GetSOCKET();
    void SetListening(bool bListening) { m_bListening = bListening; } // match: 0x0106C950
    bool IsConnected() { return m_bConnected; } // match: 0x0106BD60
    void SetBroadcastEnabled(bool bEnabled);
    bool SendClosed(Asura_NetAddress xAddress, unsigned short usPort, Asura_Close_Reason eReason);
    void UseAlternativeProtocol();
    unsigned short GetPort() const { return m_usPort; } // match: 0x0106BDA0
    Asura_NetAddress GetAddress() const;
    virtual int API_GetLastError() = 0; // vtable +0x0C
protected:
    virtual bool API_Bind(Asura_NetAddress, unsigned short &) = 0; // vtable +0x10
    virtual void API_Close() = 0; // vtable +0x14
    virtual bool API_ReceiveMessages() = 0; // vtable +0x18
    virtual bool API_SendTo(const Asura_NetSocket_MessageInfo *) = 0; // vtable +0x1C
    virtual void API_SetBroadcastEnabled(bool) = 0; // vtable +0x20
    void UpdateConnections();
    void FreeClosedConnections();
    bool Platform_SendTo(const Asura_NetSocket_MessageInfo *pxMessageInfo);
    bool Platform_GetData(const char *&pcMessage, int &iLength);
    bool Platform_SetToNonBlocking();
    void Platform_Update();
    void RejectConnection(Asura_NetAddress xAddress, unsigned short &usPort, int iRejectReason);
    // match: 0x01068BE0
    static bool HandleMessage_Callback(void *pInstance, const char *pcMessage, int iLength, Asura_NetAddress xAddress, unsigned short usPort)
    {
        return static_cast<Asura_NetSocket *>(pInstance)->HandleMessage(pcMessage, iLength, xAddress, usPort);
    }
    /* 0x0008 */ unsigned int m_xSocket;
    /* 0x0010 */ Asura_NetAddress m_xAddress;
    /* 0x0020 */ unsigned short m_usPort;
    /* 0x0022 */ bool m_bCloseRequested;
    /* 0x0023 */ bool m_bError;
    /* 0x0024 */ bool m_bConnected;
    /* 0x0025 */ bool m_bListening;
    /* 0x0026 */ bool m_bUseAlternativeProtocol;
    /* 0x0028 */ unsigned int m_uMaxNumConnections;
    /* 0x002C */ unsigned int m_uNumConnections;
    /* 0x0030 */ Asura_NetConnection **m_ppxConnections;
    /* 0x0034 */ int m_iType;
    /* 0x0038 */ int m_iProtocol;
private:
    Asura_NetSocket &operator=(const Asura_NetSocket &);
};

// guess: Asura_NetSocket_MessageInfo: read by 4 modules; narrowest common header (173 readers)
// pdbx: 0x9BB1, 32 bytes
struct Asura_NetSocket_MessageInfo {
    /* 0x0000 */ Asura_NetAddress m_xAddress;
    /* 0x0010 */ unsigned short m_usPort;
    /* 0x0014 */ const char *m_pcMessage;
    /* 0x0018 */ int m_iLength;
    /* 0x001C */ bool m_bEncrypted;
};
