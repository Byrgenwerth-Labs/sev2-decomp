#pragma once
#include "Network/Asura_Platform_NetSocket.h"
#include "Collections/Asura_Collection_Map.h"
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T1, typename T2> class Asura_IteratorAdapter_KeyDataPair;
struct Asura_NetAddress;
class Asura_NetPort;
template <typename T1, typename T2> class Asura_Pair;
class Asura_ReliableConnectionID;

// guess: ASURA_RELIABLE_SOCKET_CLIENT_STATE: read by 80 modules; narrowest common header (80 readers)
// pdbx: 0x9CD6, 4 bytes
enum ASURA_RELIABLE_SOCKET_CLIENT_STATE {
    ASURA_RS_CLIENT_STATE_INACTIVE = 0,
    ASURA_RS_CLIENT_STATE_CONNECTING = 1,
    ASURA_RS_CLIENT_STATE_CONNECTED = 2,
};

// guess: ASURA_RELIABLE_SOCKET_DISCONNECT_REASON: read by 80 modules; narrowest common header (80 readers)
// pdbx: 0x9D42, 4 bytes
enum ASURA_RELIABLE_SOCKET_DISCONNECT_REASON {
    ASURA_RS_DISCONNECT_NOT_DISCONNECTED = 0,
    ASURA_RS_DISCONNECT_UNKNOWN = 1,
    ASURA_RS_DISCONNECT_SHUTDOWN = 2,
    ASURA_RS_DISCONNECT_REJECTED = 3,
    ASURA_RS_DISCONNECT_TIMEOUT = 4,
    ASURA_RS_DISCONNECT_SOCKET_ERROR = 5,
    ASURA_RS_DISCONNECT_SERVER_FULL = 6,
    ASURA_RS_DISCONNECT_WRONG_VERSION = 7,
    ASURA_RS_DISCONNECT_MATCHMAKING_SERVERQUIT = 8,
    ASURA_RS_DISCONNECT_GAME_IN_PROGRESS = 9,
    ASURA_RS_DISCONNECT_MISSING_CONTENT = 10,
    ASURA_RS_DISCONNECT_PASSWORD = 11,
    ASURA_RS_DISCONNECT_USER_BLOCKED = 12,
};

// guess: ASURA_RELIABLE_SOCKET_LISTENER_STATE: read by 80 modules; narrowest common header (80 readers)
// pdbx: 0x9CD8, 4 bytes
enum ASURA_RELIABLE_SOCKET_LISTENER_STATE {
    ASURA_RS_LISTENER_STATE_INACTIVE = 0,
    ASURA_RS_LISTENER_STATE_LISTENING = 1,
};

// vtable: 0x01986C50
class Asura_ReliableSocket_Client {
public:
    // match: 0x010854C0
    virtual ~Asura_ReliableSocket_Client() {} // vtable +0x00
    virtual bool Connect(const Asura_NetAddress &, Asura_NetPort &, const void *, const unsigned short) = 0; // vtable +0x04
    virtual void Disconnect(const bool, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON) = 0; // vtable +0x08
    virtual void Update() = 0; // vtable +0x0C
    virtual bool SendMessageA(const unsigned short, const unsigned short, const void *) = 0; // vtable +0x10
    virtual ASURA_RELIABLE_SOCKET_CLIENT_STATE GetState() = 0; // vtable +0x14
    // match: 0x01085410
    virtual bool GetConnectionAddress(Asura_NetAddress &xAddress, Asura_NetPort &xPort) const { return false; } // vtable +0x18
    // match: 0x01081B80
    bool IsActive() { return GetState() != ASURA_RS_CLIENT_STATE_INACTIVE; }
    // match: 0x01081BF0
    bool IsConnected() { return GetState() == ASURA_RS_CLIENT_STATE_CONNECTED; }
    // match: 0x0109F1A0
    void SetCallback_Disconnection(void (__cdecl *pfnCallback)(ASURA_RELIABLE_SOCKET_DISCONNECT_REASON)) { m_pfnCallback_Disconnection = pfnCallback; }
    // match: 0x01081C60
    void SetCallback_Message(void (__cdecl *pfnCallback)(unsigned short, unsigned short, const char *)) { m_pfnCallback_Message = pfnCallback; }
    static Asura_ReliableSocket_Client *Create(bool bForceTCP);
protected:
    // match: 0x010853B0
    Asura_ReliableSocket_Client() : m_pfnCallback_Disconnection(NULL), m_pfnCallback_Message(NULL) {}
    /* 0x0004 */ void (__cdecl *m_pfnCallback_Disconnection)(ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    /* 0x0008 */ void (__cdecl *m_pfnCallback_Message)(unsigned short, unsigned short, const char *);
};
#include "Debugging/Asura_Assert.h"
// match: 0x014199E0
template<typename T>
const T *Asura_ReliableSocket_CheckAndExtractData(const void *pData, const unsigned int uDataSize)
{
    bool bSizeOK = (uDataSize == sizeof(T));
    ASURA_ASSERTF(bSizeOK, "Invalid message payload. Size of data (%d) does not match type (%d)", uDataSize, sizeof(T));
    return bSizeOK ? static_cast<const T *>(pData) : NULL;
}

// vtable: 0x01986D3C
class Asura_ReliableSocket_Listener {
public:
    // match: 0x01086130
    virtual ~Asura_ReliableSocket_Listener() {} // vtable +0x00
    virtual bool Listen(const Asura_NetPort &) = 0; // vtable +0x08
    virtual bool Listen(const Asura_NetAddress &, const Asura_NetPort &) = 0; // vtable +0x04
    virtual void Close() = 0; // vtable +0x0C
    virtual void Disconnect(const Asura_ReliableConnectionID &, const ASURA_RELIABLE_SOCKET_DISCONNECT_REASON) = 0; // vtable +0x10
    virtual void Update() = 0; // vtable +0x14
    virtual bool SendMessageA(const Asura_ReliableConnectionID &, const unsigned short, const unsigned short, const void *) = 0; // vtable +0x18
    virtual bool SendMessageToAll(const unsigned short, const unsigned short, const void *) = 0; // vtable +0x1C
    virtual bool SendMessageToAllExcept(const unsigned short, const unsigned short, const void *, const Asura_ReliableConnectionID &) = 0; // vtable +0x20
    virtual unsigned short GetListenPort() const = 0; // vtable +0x24
    virtual unsigned int GetNumConnections() const = 0; // vtable +0x28
    virtual ASURA_RELIABLE_SOCKET_LISTENER_STATE GetState() = 0; // vtable +0x2C
    // match: 0x01081CB0
    bool IsActive() { return GetState() != ASURA_RS_LISTENER_STATE_INACTIVE; }
    // match: 0x01081D20
    void SetCallback_Connection(int (__cdecl *pfnCallback)(const Asura_ReliableConnectionID &, unsigned short, const char *)) { m_pfnCallback_Connection = pfnCallback; }
    // match: 0x0109EBC0
    void SetCallback_InitialData(void (__cdecl *pfnCallback)(const Asura_ReliableConnectionID &)) { m_pfnCallback_InitialData = pfnCallback; }
    // match: 0x01081D70
    void SetCallback_Disconnection(void (__cdecl *pfnCallback)(const Asura_ReliableConnectionID &, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON)) { m_pfnCallback_Disconnection = pfnCallback; }
    // match: 0x01081DC0
    void SetCallback_Message(void (__cdecl *pfnCallback)(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *)) { m_pfnCallback_Message = pfnCallback; }
    virtual bool PrintConnectionDetails(Asura_ReliableConnectionID xConnectionID, wchar_t *wszBuffer, const unsigned int uBufferSize) const; // vtable +0x30
    static Asura_ReliableSocket_Listener *Create(bool bEnableAuthentication);
protected:
    // match: 0x01086040
    Asura_ReliableSocket_Listener()
        : m_pfnCallback_Connection(NULL),
          m_pfnCallback_InitialData(NULL),
          m_pfnCallback_Disconnection(NULL),
          m_pfnCallback_Message(NULL)
    {
    }
    /* 0x0004 */ int (__cdecl *m_pfnCallback_Connection)(const Asura_ReliableConnectionID &, unsigned short, const char *);
    /* 0x0008 */ void (__cdecl *m_pfnCallback_InitialData)(const Asura_ReliableConnectionID &);
    /* 0x000C */ void (__cdecl *m_pfnCallback_Disconnection)(const Asura_ReliableConnectionID &, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON);
    /* 0x0010 */ void (__cdecl *m_pfnCallback_Message)(const Asura_ReliableConnectionID &, unsigned short, unsigned short, const char *);
};
// pdbx: 0x9DCB, 1 bytes
class Asura_ReliableSocket_Info {
public:
    enum DIRECTION {
        DIRECTION_SEND = 0,
        DIRECTION_RECV = 1,
        NUM_DIRECTIONS = 2,
    };
    class Data;
    class Machine;
    class Data {
    public:
        // match: 0x01080EB0
        Data() : m_uData(0), m_uDataRate(0), m_uPeakDataRate(0) {}
        // match: 0x01080B00
        void Update(float fTimePeriod)
        {
            m_uDataRate = Asura_Maths::FloatToInt(static_cast<float>(m_uData) / fTimePeriod);
            m_uPeakDataRate = Asura_Maths::Max(m_uPeakDataRate, m_uDataRate);
            m_uData = 0;
        }
        // match: 0x01080870
        void RecordData(unsigned int uSize) { m_uData += uSize; }
        unsigned int GetDataRate() const { return m_uDataRate; } // match: 0x01045160
        unsigned int GetPeakDataRate() const { return m_uPeakDataRate; } // match: 0x010451A0
    private:
        /* 0x0000 */ unsigned int m_uData;
        /* 0x0004 */ unsigned int m_uDataRate;
        /* 0x0008 */ unsigned int m_uPeakDataRate;
    };





































































    class Machine {
    public:
        // match: 0x01080E40
        Machine() : m_cReferenceCount(1) {}
        // match: 0x01080BC0
        void Update(float fTimePeriod)
        {
            for (int i = 0; i < NUM_DIRECTIONS; ++i) {
                m_axData[i].Update(fTimePeriod);
            }
        }
        // match: 0x010808C0
        void RecordData(unsigned int uSize, Asura_ReliableSocket_Info::DIRECTION eDirection)
        {
            ASURA_ASSERT(eDirection < NUM_DIRECTIONS, "Invalid direction");
            if (eDirection < NUM_DIRECTIONS) {
                m_axData[eDirection].RecordData(uSize);
            }
        }
        const Asura_ReliableSocket_Info::Data *GetData() const { return m_axData; } // match: 0x010451E0
        /* 0x0000 */ char m_cReferenceCount;
    private:
        /* 0x0004 */ Asura_ReliableSocket_Info::Data m_axData[2];
    };
    typedef Asura_Collection_Map<Asura_NetAddress,Asura_ReliableSocket_Info::Machine> Collection_Map_Machine;
    static void RecordMessageDetails(unsigned int usMsgID, unsigned short usSize, Asura_ReliableSocket_Info::DIRECTION eDirection);
    static void RecordData(const Asura_NetAddress &xDestination, unsigned int uSize, Asura_ReliableSocket_Info::DIRECTION eDirection);
    static void RegisterMachine(const Asura_NetAddress &xDestination);
    static void UnregisterMachine(const Asura_NetAddress &xDestination);
    static void Update();
    static Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<Asura_NetAddress,Asura_ReliableSocket_Info::Machine> > >,Asura_ReliableSocket_Info::Machine const > GetMachineIterator() { return s_xMachines.BeginIteration(); } // match: 0x01045220
    static const Asura_ReliableSocket_Info::Data *GetTotals() { return s_axTotalData; } // match: 0x010452A0
    static void SetTimeBetweenUpdates(unsigned int uTime);
    static unsigned int GetTimeBetweenUpdates() { return s_uTimeBetweenUpdates; } // match: 0x0103D1E0
private:
    static bool CheckDirection(Asura_ReliableSocket_Info::DIRECTION eDirection);
    static const int iMAX_MACHINES_TO_LOG = 32;
    static unsigned int s_uTimeBetweenUpdates;
    static unsigned int s_uLastUpdateTimestamp;
    static Asura_Collection_Map<Asura_NetAddress,Asura_ReliableSocket_Info::Machine> s_xMachines;
    static Asura_ReliableSocket_Info::Data s_axTotalData[2];
};

// pdbx: 0x9D7B, 4 bytes
class Asura_NetPort {
public:
    // match: 0x01085500
    Asura_NetPort() : m_usPort(0), m_usVPort(0) {}
    // match: 0x01082680
    Asura_NetPort(unsigned short usPort) { Platform_Set(usPort); }
    // match: 0x010C72F0
    void Set(unsigned short usPort) { Platform_Set(usPort); }
    void Set(unsigned short, unsigned short);
    // match: 0x010887F0
    unsigned short GetPort() const { return m_usPort; }
    // match: 0x014137F0
    unsigned short GetVPort() const { return m_usVPort; }
private:
    void Platform_Set(unsigned short usPort);
    /* 0x0000 */ unsigned short m_usPort;
    /* 0x0002 */ unsigned short m_usVPort;
};
// pdbx: 0x9DB5, 4 bytes
class Asura_ReliableConnectionID {
public:
    // match: 0x01085030
    Asura_ReliableConnectionID() : m_uValue(0) {}
    // match: 0x0108DC80
    explicit Asura_ReliableConnectionID(unsigned int uInitialValue) : m_uValue(uInitialValue) {}
    // match: 0x01088A60
    int AsInt() const { return m_uValue; }
    // match: 0x01081E10
    bool IsValid() const { return m_uValue != 0; }
    // match: 0x01082510
    void Invalidate() { m_uValue = 0; }
    // match: 0x01082450
    Asura_ReliableConnectionID &operator=(const Asura_ReliableConnectionID &xOther) { m_uValue = xOther.m_uValue; return *this; }
    bool operator<=(const Asura_ReliableConnectionID &) const;
    bool operator>=(const Asura_ReliableConnectionID &) const;
    // match: 0x010B2440
    bool operator<(const Asura_ReliableConnectionID &xOther) const { return m_uValue < xOther.m_uValue; }
    bool operator>(const Asura_ReliableConnectionID &) const;
    // match: 0x01082550
    bool operator==(const Asura_ReliableConnectionID &xOther) const { return m_uValue == xOther.m_uValue; }
    // match: 0x01088CA0
    bool operator!=(const Asura_ReliableConnectionID &xOther) const { return m_uValue != xOther.m_uValue; }
    // match: 0x01089AB0
    Asura_ReliableConnectionID &operator++() { ++m_uValue; return *this; }
    // match: 0x01089A00
    Asura_ReliableConnectionID operator++(int) { Asura_ReliableConnectionID xReturn = *this; ++(*this); return xReturn; }
    void Generate();
private:
    /* 0x0000 */ unsigned int m_uValue;
    static unsigned int s_uGenerator;
};
void Asura_ReliableSocket_UnitTest();
