#pragma once

#include "Network/Asura_NetSocket.h"

// vtable: 0x019BE6C0
class Asura_PC_NetSocketSteamworksP2P : public Asura_NetSocket {
public:
    Asura_PC_NetSocketSteamworksP2P();
    virtual ~Asura_PC_NetSocketSteamworksP2P();
    virtual int API_GetLastError();
    static bool BufferMessage(const void *, unsigned int, unsigned __int64);
protected:
    virtual bool API_Bind(Asura_NetAddress, unsigned short &);
    virtual void API_Close();
    virtual bool API_ReceiveMessages();
    virtual bool API_SendTo(const Asura_NetSocket_MessageInfo *);
    virtual void API_SetBroadcastEnabled(bool);
private:
    bool BufferMessageInternal(const void *, unsigned int, unsigned __int64);
    int m_iLastError;
    char *m_pcBuffer;
    char *m_pcBufferPos;
    unsigned int m_uNumPackets;
    static Asura_PC_NetSocketSteamworksP2P *s_pxThis;
};
