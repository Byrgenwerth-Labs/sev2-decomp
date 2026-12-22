#pragma once

#include "Core/Asura_ClassFactory.h"

struct Asura_NetAddress;
class Asura_NetPlayerID;
class Asura_NetSocket;
class Asura_ReliableSocket_Client;
class Asura_ReliableSocket_Listener;

// vtable: 0x019864B4
class Asura_NetworkUtilities {
    friend class Asura_NetPlayerID;
public:
    typedef Asura_AbstractClassFactory<Asura_NetworkUtilities> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x0107E9A0
    // Asura_NetworkUtilities::Duplicate
    virtual Asura_NetworkUtilities *Duplicate() const
    {
        Asura_NetworkUtilities *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass, true))
        {
            return pxNewClass;
        }
        else
        {
            return NULL;
        }
    }
    // match: 0x0107EA60
    // Asura_NetworkUtilities::GetClassFactory
    static Asura_AbstractClassFactory<Asura_NetworkUtilities> &GetClassFactory()
    {
        static Asura_AbstractClassFactory<Asura_NetworkUtilities> xClassFactory;
        return xClassFactory;
    }
    virtual ~Asura_NetworkUtilities(); // vtable +0x08
    static const Asura_NetAddress &GetLoopbackAddress();
    static const Asura_NetPlayerID *GetLocalPlayerID();
    static bool IsLocalPlayerID(const Asura_NetPlayerID &xPlayerID);
    static Asura_ReliableSocket_Listener *CreateReliableListenerSocket(bool bEnableAuthentication);
    static Asura_ReliableSocket_Client *CreateReliableClientSocket(bool bForceTCP);
    static Asura_NetSocket *CreateNetSocket();
    static unsigned short GetNetSocketDefaultPort();
    static int GetNetSocketProtocolHeaderSize();
    static const char *GetStringFromAddress(Asura_NetAddress xAddress, unsigned short usPort);
    static void GetAddressFromString(const char *szAddress, Asura_NetAddress *pxAddress, unsigned short *pusPort);
protected:
    Asura_NetworkUtilities();
    virtual const Asura_NetAddress &API_GetLoopbackAddress() const = 0; // vtable +0x0C
    virtual void API_ClearID(Asura_NetPlayerID &) const = 0; // vtable +0x10
    virtual bool API_FillIDWithLocalPlayer(Asura_NetPlayerID &) const = 0; // vtable +0x14
    virtual bool API_Compare(const Asura_NetPlayerID &, const Asura_NetPlayerID &) const = 0; // vtable +0x18
    virtual Asura_ReliableSocket_Listener *API_CreateReliableListenerSocket(bool) const = 0; // vtable +0x1C
    virtual Asura_ReliableSocket_Client *API_CreateReliableClientSocket(bool) const = 0; // vtable +0x20
    virtual Asura_NetSocket *API_CreateNetSocket() const = 0; // vtable +0x24
    virtual unsigned short API_GetNetSocketDefaultPort() const = 0; // vtable +0x28
    virtual int API_GetNetSocketProtocolHeaderSize() const = 0; // vtable +0x2C
    virtual const char *API_GetStringFromAddress(Asura_NetAddress, unsigned short) const = 0; // vtable +0x30
    virtual void API_GetAddressFromString(const char *, Asura_NetAddress *, unsigned short *) const = 0; // vtable +0x34
private:
    static Asura_NetworkUtilities *GetInstance();
    static Asura_NetPlayerID s_xPlayerID;
    static Asura_NetworkUtilities *s_pxInstance;
};

// guess: Asura_LAN_NetPlayerID: read by 214 modules; narrowest common header (214 readers)
// pdbx: 0x9B10, 8 bytes
class Asura_LAN_NetPlayerID {
public:
    /* 0x0000 */ unsigned int m_dwProcessID;
    /* 0x0004 */ unsigned int m_uComputerName;
};

// guess: Asura_Steam_NetPlayerID: read by 214 modules; narrowest common header (214 readers)
// pdbx: 0x9B0E, 8 bytes
class Asura_Steam_NetPlayerID {
public:
    /* 0x0000 */ unsigned __int64 m_uSteamID;
};

// guess: Asura_Platform_NetPlayerID: read by 214 modules; narrowest common header (214 readers)
// pdbx: 0x9B0C, 8 bytes
class Asura_Platform_NetPlayerID {
public:
    union {
        /* 0x0000 */ Asura_Steam_NetPlayerID m_xSteamID;
        /* 0x0000 */ Asura_LAN_NetPlayerID m_xLANID;
    };
};















// pdbx: 0x9AD3, 8 bytes
class Asura_NetPlayerID : public Asura_Platform_NetPlayerID {
public:

    // match: 0x010C8820
    void Clear()
    {
        Asura_NetworkUtilities::GetInstance()->API_ClearID(*this);
    }

    // match: 0x0106E820
    bool FillWithLocalPlayer() {
        return Asura_NetworkUtilities::GetInstance()->API_FillIDWithLocalPlayer(*this);
    }
    // match: 0x0103ABD0
    void ChangeByteOrder()
    {

    }
    // match: 0x0107EE00
    bool operator==(const Asura_NetPlayerID &xOther) const
    {
        return Asura_NetworkUtilities::GetInstance()->API_Compare(*this, xOther) == true;
    }
    bool operator!=(const Asura_NetPlayerID &) const;
};
