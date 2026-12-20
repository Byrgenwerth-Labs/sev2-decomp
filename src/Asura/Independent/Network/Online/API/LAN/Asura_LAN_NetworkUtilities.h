#pragma once
#include "Network/Asura_NetworkUtilities.h"

// vtable: 0x01991BA8
class Asura_LAN_NetworkUtilities : public Asura_NetworkUtilities {
public:
    // match: 0x010CB050
    static unsigned int GetStaticClassHash() { return 0xA842B699; }
    // match: 0x010CB190
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x010CB130
    Asura_LAN_NetworkUtilities() {}
    // match: 0x010CB250
    virtual ~Asura_LAN_NetworkUtilities() {}
protected:
    virtual const Asura_NetAddress &API_GetLoopbackAddress() const;
    virtual void API_ClearID(Asura_NetPlayerID &) const;
    virtual bool API_FillIDWithLocalPlayer(Asura_NetPlayerID &) const;
    virtual bool API_Compare(const Asura_NetPlayerID &, const Asura_NetPlayerID &) const;
    virtual Asura_ReliableSocket_Listener *API_CreateReliableListenerSocket(bool) const;
    virtual Asura_ReliableSocket_Client *API_CreateReliableClientSocket(bool) const;
    virtual Asura_NetSocket *API_CreateNetSocket() const;
    virtual unsigned short API_GetNetSocketDefaultPort() const;
    virtual int API_GetNetSocketProtocolHeaderSize() const;
    virtual const char *API_GetStringFromAddress(Asura_NetAddress, unsigned short) const;
    virtual void API_GetAddressFromString(const char *, Asura_NetAddress *, unsigned short *) const;
private:
    static bool Platform_FillIDWithLocalPlayer(Asura_NetPlayerID &);
};
