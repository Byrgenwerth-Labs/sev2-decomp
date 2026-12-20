#pragma once

#include "Network/Asura_NetSocket.h"

// vtable: 0x01991B6C
class Asura_NetSocket_BSD : public Asura_NetSocket {
public:
    // match: 0x010CAC50
    Asura_NetSocket_BSD(int iType, int iProtocol)
        : Asura_NetSocket(iType, iProtocol)
    {
    }
    virtual int API_GetLastError();
    static void GetAddressFromString(const char *szAddress, unsigned int *puAddress, unsigned short *pusPort);
    static const char *GetStringFromAddress(unsigned int uAddress, unsigned short usPort);
protected:
    virtual bool API_Bind(Asura_NetAddress xAddress, unsigned short &usPort);
    virtual void API_Close();
    virtual bool API_ReceiveMessages();
    virtual bool API_SendTo(const Asura_NetSocket_MessageInfo *pxInfo);
    virtual void API_SetBroadcastEnabled(bool bEnable);
};
